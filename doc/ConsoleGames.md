# Console games with crt

The `crt` module supplies ANSI terminal output, immediate keyboard polling,
special-key decoding, screen dimensions and delays. It is included in the
conventional libraries in both type models and in the modular terminal profile.

```oberon
MODULE Keys;
IMPORT crt, Out;
VAR key: INTEGER;
BEGIN
   IF crt.Open() THEN
      crt.ClrScr;
      Out.String("Press keys; Escape or Ctrl+C exits."); Out.Ln;
      LOOP
         IF crt.KeyPressed() THEN
            key := crt.ReadKey();
            IF (key = crt.KeyEsc) OR (key = 3) THEN EXIT END;
            crt.GotoXY(1, 3); crt.ClrEol; Out.Int(key, 0)
         END;
         crt.Delay(10)
      END;
      crt.Close
   END
END Keys.
```

## Keyboard lifecycle

`Open()` returns `TRUE` when standard input can be switched into raw terminal
mode. Repeated calls preserve the original settings. Raw mode disables echo,
line buffering and terminal-generated signals; Ctrl+C is returned as byte 3.
Redirected input and unsupported platforms return `FALSE`.

`KeyPressed()` polls without consuming the next key. `ReadKey()` blocks for a
key after opening and returns a byte value or one of the exported `KeyUp`,
`KeyDown`, `KeyLeft`, `KeyRight`, navigation and `KeyF1` through `KeyF12`
constants. Closed input and read errors return `KeyNone`. UTF-8 text is returned
as individual bytes.

Escape sequences accept CSI and SS3 forms. Continuation reads wait up to one
tenth of a second per byte, bounded by a 32-byte sequence buffer. A standalone
Escape returns `KeyEsc`; unrecognized or incomplete sequences return `KeyEsc`
and preserve their remaining bytes for subsequent reads. Recognized modified
keys return the base key code.

`Close` restores the saved terminal settings and releases their storage.
Call it before `Platform.Exit` or handing terminal input to another component.
Normal program completion, checked halts and module termination also invoke
the registered cleanup handler. Emergency signal termination and forced
process termination cannot guarantee terminal restoration.

## Screen output

`GotoXY(x, y)` uses one-based column and row coordinates. `ClrScr` clears the
screen and homes the cursor; `EraseDisplay` clears without moving it.
`InsLine` and `DelLine` insert and delete a line. Cursor visibility, foreground
and background colors, blinking and video attributes use ANSI escape sequences;
these `crt` operations flush their output before returning. `KeyPressed()`,
`ReadKey()` and `Delay()` also flush buffered `Out` output, so a game's display
is sent before polling input, waiting for a key or pausing between frames.

`ScreenWidth()` and `ScreenHeight()` query standard output, with fallbacks of
80 columns and 24 rows. `TextAttr` records the last foreground color and blink
flag; assigning to it does not emit terminal output. `NormVideo` resets the
attributes and sets `TextAttr` to `LightGray`.

`VT100` also exposes `IL(n)` and `DL(n)` and supports multi-digit movement and
position parameters.

## Platforms

Keyboard input uses the existing Unix `Platform` terminal-state and read APIs.
The Windows build preserves screen output and timing, with `Open()` returning
`FALSE` and dimension queries using their fallbacks. Its terminal must interpret
ANSI sequences for screen operations. Native Windows keyboard input is not
implemented.
