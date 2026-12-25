MODULE TestQRCode;

IMPORT QRCode, Out;

VAR
  checks, failed: LONGINT;
  expected: ARRAY 4, 41 OF LONGINT;
  data: ARRAY 3000 OF CHAR;
  text: ARRAY 16 OF CHAR;
  unterminated: ARRAY 3 OF CHAR;
  code, other: QRCode.Code;
  version, level, mask, length, i, limit: LONGINT;

PROCEDURE Check(ok: BOOLEAN);
BEGIN
  INC(checks);
  IF ~ok THEN INC(failed); Out.String("Failed check "); Out.Int(checks, 0); Out.Ln END
END Check;

PROCEDURE Hash(code: QRCode.Code): LONGINT;
  VAR value, x, y: LONGINT;
BEGIN
  IF code = NIL THEN RETURN -1 END;
  value := 0;
  FOR y := 0 TO code.size - 1 DO
    FOR x := 0 TO code.size - 1 DO
      value := value * 257;
      IF QRCode.IsDark(code, x, y) THEN INC(value) END;
      value := value MOD 1000003
    END
  END;
  RETURN value
END Hash;

PROCEDURE Hashes(level, column: LONGINT; text: ARRAY OF CHAR);
  VAR i, value: LONGINT;
BEGIN
  i := 0;
  WHILE text[i] # 0X DO
    value := 0;
    WHILE (text[i] >= "0") & (text[i] <= "9") DO value := value * 10 + ORD(text[i]) - ORD("0"); INC(i) END;
    expected[level, column] := value; INC(column);
    IF text[i] = " " THEN INC(i) END
  END
END Hashes;

BEGIN
  (* Byte-mode matrix hashes from Python qrcode, with a fixed version and mask. *)
  Hashes(0, 1, "57155 109571 419526 528142 257719 179185 81372 143511 845288 843460");
  Hashes(0, 11, "480325 63954 535317 705870 293145 814505 274138 46432 750786 192518");
  Hashes(0, 21, "30905 725847 693249 856289 854081 837930 762227 408721 664657 806510");
  Hashes(0, 31, "257023 602203 358541 14070 81353 809657 831287 858454 998281 817075");
  Hashes(1, 1, "579606 551067 911199 920345 310101 843992 466589 631967 671240 758766");
  Hashes(1, 11, "135424 436157 250422 345654 634375 945668 590844 450928 947482 703571");
  Hashes(1, 21, "392366 6970 125424 578463 269947 362767 719070 581372 878 25344");
  Hashes(1, 31, "660514 217268 268345 482266 740938 885336 549488 511093 641536 136690");
  Hashes(2, 1, "301375 530248 370660 859982 306470 836932 562649 924188 809959 877737");
  Hashes(2, 11, "580342 892903 10459 169959 365866 352264 585161 689475 291727 118784");
  Hashes(2, 21, "164054 574784 94627 112582 373643 362238 458072 774843 194271 826737");
  Hashes(2, 31, "452849 129669 76442 947766 538451 813941 259446 671731 529366 748576");
  Hashes(3, 1, "460919 309997 495933 501940 530804 849557 610943 332675 761621 927644");
  Hashes(3, 11, "631336 290119 658669 636111 583097 679591 436784 991365 209902 499516");
  Hashes(3, 21, "922486 373559 365627 85925 326382 953804 660717 374042 257728 868334");
  Hashes(3, 31, "806427 2657 709941 926656 112356 936658 136388 828882 908688 95771");
  FOR i := 0 TO LEN(data) - 1 DO data[i] := CHR((i * 37 + 11) MOD 256) END;
  data[0] := 0X;
  FOR version := 1 TO 40 DO
    FOR level := QRCode.low TO QRCode.high DO
      mask := (version + level) MOD 8; length := version * 2;
      code := QRCode.EncodeAdvanced(data, length, level, version, version, mask);
      Check(code # NIL);
      IF code # NIL THEN
        Check((code.version = version) & (code.size = version * 4 + 17));
        Check((code.level = level) & (code.mask = mask));
        Check(Hash(code) = expected[level, version]);
        Check(QRCode.IsDark(code, 0, 0) & QRCode.IsDark(code, 6, 6));
        Check(~QRCode.IsDark(code, -1, 0) & ~QRCode.IsDark(code, 0, -1) &
          ~QRCode.IsDark(code, code.size, 0) & ~QRCode.IsDark(code, 0, code.size))
      END
    END
  END;
  FOR level := QRCode.low TO QRCode.high DO
    CASE level OF
    | QRCode.low: limit := 17
    | QRCode.medium: limit := 14
    | QRCode.quartile: limit := 11
    | QRCode.high: limit := 7
    ELSE limit := 0
    END;
    code := QRCode.EncodeBytes(data, limit, level);
    Check((code # NIL) & (code.version = 1) & (code.level = level));
    Check(QRCode.EncodeAdvanced(data, limit + 1, level, 1, 1, 0) = NIL);
    IF code # NIL THEN
      other := QRCode.EncodeAdvanced(data, limit, level, 1, 1, code.mask);
      Check((other # NIL) & (Hash(code) = Hash(other)))
    END;
    CASE level OF
    | QRCode.low: limit := 2953
    | QRCode.medium: limit := 2331
    | QRCode.quartile: limit := 1663
    | QRCode.high: limit := 1273
    ELSE limit := 0
    END;
    code := QRCode.EncodeBytes(data, limit, level);
    Check((code # NIL) & (code.version = 40));
    Check(QRCode.EncodeBytes(data, limit + 1, level) = NIL)
  END;
  code := QRCode.EncodeBytes(data, 0, QRCode.medium);
  Check((code # NIL) & (code.version = 1));
  COPY("hello", text); code := QRCode.EncodeText(text, QRCode.medium);
  other := QRCode.EncodeBytes(text, 5, QRCode.medium);
  Check((code # NIL) & (other # NIL) & (Hash(code) = Hash(other)));
  text[0] := 0X; code := QRCode.EncodeText(text, QRCode.medium);
  Check((code # NIL) & (code.version = 1));
  FOR i := 0 TO LEN(unterminated) - 1 DO unterminated[i] := "a" END;
  Check(QRCode.EncodeText(unterminated, QRCode.medium) = NIL);
  Check(QRCode.EncodeBytes(data, -1, QRCode.medium) = NIL);
  Check(QRCode.EncodeBytes(data, LEN(data) + 1, QRCode.medium) = NIL);
  Check(QRCode.EncodeBytes(data, 1, -1) = NIL);
  Check(QRCode.EncodeBytes(data, 1, 4) = NIL);
  Check(QRCode.EncodeAdvanced(data, 1, QRCode.medium, 0, 40, 0) = NIL);
  Check(QRCode.EncodeAdvanced(data, 1, QRCode.medium, 1, 41, 0) = NIL);
  Check(QRCode.EncodeAdvanced(data, 1, QRCode.medium, 2, 1, 0) = NIL);
  Check(QRCode.EncodeAdvanced(data, 1, QRCode.medium, 1, 40, -2) = NIL);
  Check(QRCode.EncodeAdvanced(data, 1, QRCode.medium, 1, 40, 8) = NIL);
  Check(~QRCode.IsDark(NIL, 0, 0));
  Check(data[0] = 0X);
  FOR i := 1 TO LEN(data) - 1 DO Check(data[i] = CHR((i * 37 + 11) MOD 256)) END;
  Out.String("TestQRCode: "); Out.Int(checks, 0); Out.String(" checks, ");
  Out.Int(failed, 0); Out.String(" failed"); Out.Ln;
  IF failed # 0 THEN HALT(100) END
END TestQRCode.
