MODULE crt;

IMPORT SYSTEM, Platform, Heap, Out, VT100;

CONST
   Black* = 0; Blue* = 1; Green* = 2; Cyan* = 3;
   Red* = 4; Magenta* = 5; Brown* = 6; LightGray* = 7;
   DarkGray* = 8; LightBlue* = 9; LightGreen* = 10; LightCyan* = 11;
   LightRed* = 12; LightMagenta* = 13; Yellow* = 14; White* = 15;
   Blink* = 128;

   KeyNone* = -1; KeyEsc* = 27;
   KeyUp* = 256; KeyDown* = 257; KeyLeft* = 258; KeyRight* = 259;
   KeyHome* = 260; KeyEnd* = 261; KeyPgUp* = 262; KeyPgDn* = 263;
   KeyIns* = 264; KeyDel* = 265;
   KeyF1* = 266; KeyF2* = 267; KeyF3* = 268; KeyF4* = 269;
   KeyF5* = 270; KeyF6* = 271; KeyF7* = 272; KeyF8* = 273;
   KeyF9* = 274; KeyF10* = 275; KeyF11* = 276; KeyF12* = 277;

TYPE Bytes = ARRAY 32 OF CHAR;

VAR
   TextAttr*: INTEGER;
   saved, raw, rawPoll, rawWait: Platform.TerminalState;
   isOpen: BOOLEAN;
   pending: Bytes;
   head, count: INTEGER;

PROCEDURE FlushOutput;
BEGIN Out.Flush END FlushOutput;

PROCEDURE SetMode(mode: Platform.TerminalState): BOOLEAN;
   VAR error: Platform.ErrorCode;
BEGIN
   REPEAT error := Platform.RestoreTerminalState(Platform.StdIn, mode)
   UNTIL ~Platform.Interrupted(error);
   RETURN error = 0
END SetMode;

PROCEDURE ReleaseStates;
BEGIN
   Platform.ReleaseTerminalState(rawWait); Platform.ReleaseTerminalState(rawPoll);
   Platform.ReleaseTerminalState(raw); Platform.ReleaseTerminalState(saved)
END ReleaseStates;

PROCEDURE Close*;
BEGIN
   IF isOpen & SetMode(saved) THEN
      isOpen := FALSE;
      ReleaseStates;
      head := 0; count := 0
   END
END Close;

PROCEDURE Open*(): BOOLEAN;
BEGIN
   IF isOpen THEN RETURN TRUE END;
   IF Platform.CaptureTerminalState(Platform.StdIn, saved) # 0 THEN RETURN FALSE END;
   IF Platform.CopyTerminalState(saved, raw) # 0 THEN ReleaseStates; RETURN FALSE END;
   Platform.MakeTerminalRaw(raw);
   IF (Platform.CopyTerminalState(raw, rawPoll) # 0) OR
      (Platform.CopyTerminalState(raw, rawWait) # 0) THEN ReleaseStates; RETURN FALSE END;
   Platform.SetTerminalTimeout(rawPoll, 0); Platform.SetTerminalTimeout(rawWait, 1);
   IF ~Heap.InstallTermHandler(Close) OR ~SetMode(raw) THEN
      ReleaseStates;
      RETURN FALSE
   END;
   head := 0; count := 0; isOpen := TRUE;
   RETURN TRUE
END Open;

PROCEDURE Queue(ch: CHAR);
BEGIN
   ASSERT(count < LEN(pending));
   pending[(head + count) MOD LEN(pending)] := ch; INC(count)
END Queue;

PROCEDURE ReadByte(VAR ch: CHAR): BOOLEAN;
   VAR n: LONGINT; error: Platform.ErrorCode;
BEGIN
   IF count > 0 THEN
      ch := pending[head]; head := (head + 1) MOD LEN(pending); DEC(count);
      RETURN TRUE
   END;
   REPEAT error := Platform.Read(Platform.StdIn, SYSTEM.ADR(ch), 1, n)
   UNTIL ~Platform.Interrupted(error);
   RETURN (error = 0) & (n = 1)
END ReadByte;

PROCEDURE ReadWithMode(mode: Platform.TerminalState; VAR ch: CHAR): BOOLEAN;
   VAR read, restored: BOOLEAN;
BEGIN
   IF count > 0 THEN RETURN ReadByte(ch) END;
   IF ~SetMode(mode) THEN RETURN FALSE END;
   read := ReadByte(ch);
   restored := SetMode(raw);
   RETURN read & restored
END ReadWithMode;

PROCEDURE LetterKey(ch: CHAR): INTEGER;
BEGIN
   CASE ch OF
      "A": RETURN KeyUp | "B": RETURN KeyDown
    | "C": RETURN KeyRight | "D": RETURN KeyLeft
    | "H": RETURN KeyHome | "F": RETURN KeyEnd
    | "P": RETURN KeyF1 | "Q": RETURN KeyF2
    | "R": RETURN KeyF3 | "S": RETURN KeyF4
   ELSE RETURN KeyNone
   END
END LetterKey;

PROCEDURE NumberKey(n: INTEGER): INTEGER;
BEGIN
   CASE n OF
      1, 7: RETURN KeyHome | 2: RETURN KeyIns | 3: RETURN KeyDel
    | 4, 8: RETURN KeyEnd | 5: RETURN KeyPgUp | 6: RETURN KeyPgDn
    | 11: RETURN KeyF1 | 12: RETURN KeyF2 | 13: RETURN KeyF3
    | 14: RETURN KeyF4 | 15: RETURN KeyF5 | 17: RETURN KeyF6
    | 18: RETURN KeyF7 | 19: RETURN KeyF8 | 20: RETURN KeyF9
    | 21: RETURN KeyF10 | 23: RETURN KeyF11 | 24: RETURN KeyF12
   ELSE RETURN KeyNone
   END
END NumberKey;

PROCEDURE ParseEscape(): INTEGER;
   VAR sequence: Bytes; size, i, number, key: INTEGER;
      ch: CHAR; first, valid: BOOLEAN;
BEGIN
   size := 0; key := KeyNone;
   IF ~ReadWithMode(rawWait, ch) THEN RETURN KeyEsc END;
   sequence[size] := ch; INC(size);
   IF ch = "O" THEN
      IF ReadWithMode(rawWait, ch) THEN
         sequence[size] := ch; INC(size); key := LetterKey(ch)
      END
   ELSIF ch = "[" THEN
      number := 0; first := TRUE; valid := TRUE;
      LOOP
         IF (size = LEN(sequence)) OR ~ReadWithMode(rawWait, ch) THEN EXIT END;
         sequence[size] := ch; INC(size);
         IF (ch >= "0") & (ch <= "9") THEN
            IF first THEN
               IF number > 99 THEN valid := FALSE
               ELSE number := number * 10 + ORD(ch) - ORD("0") END
            END
         ELSIF ch = ";" THEN first := FALSE
         ELSE
            IF valid THEN
               IF ch = "~" THEN key := NumberKey(number)
               ELSE key := LetterKey(ch) END
            END;
            EXIT
         END
      END
   END;
   IF key # KeyNone THEN RETURN key END;
   (* Unknown or incomplete sequences remain available as ordinary bytes. *)
   i := 0;
   WHILE i < size DO Queue(sequence[i]); INC(i) END;
   RETURN KeyEsc
END ParseEscape;

PROCEDURE KeyPressed*(): BOOLEAN;
   VAR ch: CHAR;
BEGIN
   IF ~isOpen THEN RETURN FALSE END;
   FlushOutput;
   IF count > 0 THEN RETURN TRUE END;
   IF ReadWithMode(rawPoll, ch) THEN Queue(ch); RETURN TRUE END;
   RETURN FALSE
END KeyPressed;

PROCEDURE ReadKey*(): INTEGER;
   VAR ch: CHAR;
BEGIN
   IF ~isOpen THEN RETURN KeyNone END;
   FlushOutput;
   IF ~ReadByte(ch) THEN RETURN KeyNone END;
   IF ch = 1BX THEN RETURN ParseEscape() END;
   RETURN ORD(ch)
END ReadKey;

PROCEDURE ClrScr*;
BEGIN VT100.ED(2); VT100.CUP(1, 1); FlushOutput END ClrScr;

PROCEDURE EraseDisplay*;
BEGIN VT100.ED(2); FlushOutput END EraseDisplay;

PROCEDURE ClrEol*;
BEGIN VT100.EL(0); FlushOutput END ClrEol;

PROCEDURE DelLine*;
BEGIN VT100.DL(1); FlushOutput END DelLine;

PROCEDURE InsLine*;
BEGIN VT100.IL(1); FlushOutput END InsLine;

PROCEDURE cursoroff*;
BEGIN VT100.DECTCEMl; FlushOutput END cursoroff;

PROCEDURE cursoron*;
BEGIN VT100.DECTCEMh; FlushOutput END cursoron;

PROCEDURE GotoXY*(x, y: INTEGER);
BEGIN VT100.CUP(y, x); FlushOutput END GotoXY;

PROCEDURE Delay*(ms: INTEGER);
BEGIN FlushOutput; Platform.Delay(ms) END Delay;

PROCEDURE ScreenWidth*(): INTEGER;
   VAR rows, columns: INTEGER;
BEGIN
   IF (Platform.GetTerminalSize(Platform.StdOut, rows, columns) = 0) & (columns > 0) THEN
      RETURN columns
   END;
   RETURN 80
END ScreenWidth;

PROCEDURE ScreenHeight*(): INTEGER;
   VAR rows, columns: INTEGER;
BEGIN
   IF (Platform.GetTerminalSize(Platform.StdOut, rows, columns) = 0) & (rows > 0) THEN
      RETURN rows
   END;
   RETURN 24
END ScreenHeight;

PROCEDURE HighVideo*;
BEGIN VT100.SetAttr(VT100.Bold); FlushOutput END HighVideo;

PROCEDURE LowVideo*;
BEGIN VT100.SetAttr(VT100.ResetBold); FlushOutput END LowVideo;

PROCEDURE NormVideo*;
BEGIN VT100.SetAttr(VT100.ResetAll); TextAttr := LightGray; FlushOutput END NormVideo;

PROCEDURE TextColor*(color: INTEGER);
   VAR c: INTEGER;
BEGIN
   c := color;
   IF c >= Blink THEN DEC(c, Blink) END;
   IF (c < Black) OR (c > White) THEN RETURN END;
   IF color >= Blink THEN VT100.SetAttr(VT100.Blink)
   ELSE VT100.SetAttr(VT100.ResetBlink) END;
   CASE c OF
      Black: VT100.SetAttr(VT100.Black)
    | Blue: VT100.SetAttr(VT100.Blue)
    | Green: VT100.SetAttr(VT100.Green)
    | Cyan: VT100.SetAttr(VT100.Cyan)
    | Red: VT100.SetAttr(VT100.Red)
    | Magenta: VT100.SetAttr(VT100.Magenta)
    | Brown: VT100.SetAttr(VT100.Yellow)
    | LightGray: VT100.SetAttr(VT100.LightGray)
    | DarkGray: VT100.SetAttr(VT100.DarkGray)
    | LightBlue: VT100.SetAttr(VT100.LightBlue)
    | LightGreen: VT100.SetAttr(VT100.LightGreen)
    | LightCyan: VT100.SetAttr(VT100.LightCyan)
    | LightRed: VT100.SetAttr(VT100.LightRed)
    | LightMagenta: VT100.SetAttr(VT100.LightMagenta)
    | Yellow: VT100.SetAttr(VT100.LightYellow)
    | White: VT100.SetAttr(VT100.White)
   ELSE RETURN
   END;
   TextAttr := color; FlushOutput
END TextColor;

PROCEDURE TextBackground*(color: INTEGER);
BEGIN
   CASE color OF
      Black: VT100.SetAttr(VT100.BBlack)
    | Blue: VT100.SetAttr(VT100.BBlue)
    | Green: VT100.SetAttr(VT100.BGreen)
    | Cyan: VT100.SetAttr(VT100.BCyan)
    | Red: VT100.SetAttr(VT100.BRed)
    | Magenta: VT100.SetAttr(VT100.BMagenta)
    | Brown: VT100.SetAttr(VT100.BYellow)
    | LightGray: VT100.SetAttr(VT100.BLightGray)
    | DarkGray: VT100.SetAttr(VT100.BDarkGray)
    | LightBlue: VT100.SetAttr(VT100.BLightBlue)
    | LightGreen: VT100.SetAttr(VT100.BLightGreen)
    | LightCyan: VT100.SetAttr(VT100.BLightCyan)
    | LightRed: VT100.SetAttr(VT100.BLightRed)
    | LightMagenta: VT100.SetAttr(VT100.BLightMagenta)
    | Yellow: VT100.SetAttr(VT100.BLightYellow)
    | White: VT100.SetAttr(VT100.BWhite)
   ELSE
   END;
   FlushOutput
END TextBackground;

BEGIN
   isOpen := FALSE; head := 0; count := 0; TextAttr := LightGray
END crt.
