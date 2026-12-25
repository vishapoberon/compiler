MODULE QRCodeFixture;

IMPORT Args, Out, Platform, QRCode;

VAR
  level, min, max, mask, length, x, y, i: LONGINT;
  mode: ARRAY 16 OF CHAR;
  data: ARRAY 4096 OF CHAR;
  code: QRCode.Code;

BEGIN
  IF Args.argc # 7 THEN Platform.Exit(2) END;
  Args.GetInt(1, level); Args.GetInt(2, min); Args.GetInt(3, max); Args.GetInt(4, mask);
  Args.Get(5, mode);
  IF mode = "bytes" THEN
    Args.GetInt(6, length);
    IF (length < 0) OR (length > LEN(data)) THEN Platform.Exit(2) END;
    FOR i := 0 TO length - 1 DO data[i] := CHR((i * 37 + 11) MOD 256) END;
    IF length > 0 THEN data[0] := 0X END
  ELSIF mode = "text" THEN
    Args.Get(6, data); length := 0;
    WHILE (length < LEN(data)) & (data[length] # 0X) DO INC(length) END
  ELSE Platform.Exit(2)
  END;
  code := QRCode.EncodeAdvanced(data, length, level, min, max, mask);
  IF code = NIL THEN Platform.Exit(1) END;
  Out.String("P1"); Out.Ln; Out.Int(code.size + 8, 0); Out.Char(" ");
  Out.Int(code.size + 8, 0); Out.Ln;
  FOR y := -4 TO code.size + 3 DO
    FOR x := -4 TO code.size + 3 DO
      IF QRCode.IsDark(code, x, y) THEN Out.String("1 ") ELSE Out.String("0 ") END
    END;
    Out.Ln
  END
END QRCodeFixture.
