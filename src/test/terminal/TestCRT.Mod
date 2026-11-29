MODULE TestCRT;
IMPORT crt, VT100, Out, Modules, Platform;
VAR mode: ARRAY 32 OF CHAR; n, i: LONGINT;
    tiny: ARRAY 1 OF CHAR;
BEGIN
   Modules.GetArg(1, mode);
   ASSERT(crt.ReadKey() = crt.KeyNone, 100);
   ASSERT(~crt.KeyPressed(), 100);
   crt.Close;
   IF mode = "clear" THEN
      crt.ClrScr; Platform.Delay(10)
   ELSIF mode = "output" THEN
      VT100.CUU(12345); VT100.CUP(12345, 23456);
      VT100.IL(12); VT100.DL(34);
      VT100.SetAttr("1;3;4;38;2;255;128;64m");
      crt.GotoXY(12, 34); crt.ClrScr; crt.DelLine; crt.InsLine;
      crt.LowVideo; crt.TextColor(crt.LightGreen + crt.Blink);
      ASSERT(crt.TextAttr = crt.LightGreen + crt.Blink, 100);
      crt.TextColor(crt.White); ASSERT(crt.TextAttr = crt.White, 100);
      crt.TextBackground(crt.LightGreen); crt.NormVideo;
      ASSERT(crt.TextAttr = crt.LightGray, 100);
      VT100.IntToStr(MIN(LONGINT), tiny); ASSERT(tiny[0] = 0X, 100);
      Out.Ln
   ELSIF mode = "pipe" THEN
      ASSERT(~crt.Open(), 100);
      ASSERT(crt.ScreenWidth() = 80, 100);
      ASSERT(crt.ScreenHeight() = 24, 100);
      Out.String("pipe checks passed"); Out.Ln
   ELSE
      ASSERT(crt.Open(), 100); ASSERT(crt.Open(), 100);
      ASSERT(crt.ScreenWidth() = 123, 100);
      ASSERT(crt.ScreenHeight() = 45, 100);
      ASSERT(~crt.KeyPressed(), 100);
      Out.String("ready"); Out.Ln;
      IF mode = "keys" THEN
         n := 1; Modules.GetIntArg(2, n); i := 0;
         WHILE i < n DO
            Out.String("key:"); Out.Int(crt.ReadKey(), 0); Out.Ln; INC(i)
         END
      ELSIF mode = "poll" THEN
         WHILE ~crt.KeyPressed() DO Platform.Delay(1) END;
         ASSERT(crt.KeyPressed(), 100);
         ASSERT(crt.ReadKey() = ORD("x"), 100)
      ELSIF mode = "halt" THEN HALT(100)
      ELSIF mode = "reopen" THEN crt.Close; ASSERT(crt.Open(), 100)
      END;
      IF mode # "cleanup" THEN
         crt.Close; crt.Close;
         ASSERT(~crt.KeyPressed(), 100);
         ASSERT(crt.ReadKey() = crt.KeyNone, 100);
         Out.String("done"); Out.Ln
      END
   END
END TestCRT.
