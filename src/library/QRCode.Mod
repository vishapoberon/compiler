MODULE QRCode;

(* SPDX-License-Identifier: MIT *)

(* QR Code Model 2 byte-mode encoder.
   Adapted from Project Nayuki's QR Code generator.
   Copyright (c) Project Nayuki. MIT License.
   https://www.nayuki.io/page/qr-code-generator-library

   Permission is hereby granted, free of charge, to any person obtaining a copy
   of this software and associated documentation files (the "Software"), to deal
   in the Software without restriction, including without limitation the rights
   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
   copies of the Software, and to permit persons to whom the Software is
   furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
   THE SOFTWARE.
*)

CONST
  low* = 0; medium* = 1; quartile* = 2; high* = 3;
  autoMask* = -1; maxVersion* = 40; maxBytes* = 2953;
  maxSize = 177; maxModules = 31329; maxWords = 3706;

TYPE
  Code* = POINTER TO RECORD
    size-, version-, level-, mask-: LONGINT;
    modules: ARRAY maxModules OF BOOLEAN
  END;
  Table = ARRAY 4, 41 OF INTEGER;
  History = ARRAY 7 OF LONGINT;
  Work = POINTER TO RECORD
    code: Code;
    function: ARRAY maxModules OF BOOLEAN;
    data, words: ARRAY maxWords OF CHAR;
    divisor, remainder: ARRAY 30 OF CHAR
  END;

VAR
  eccWords, blockCount: Table;

PROCEDURE Xor(a, b: LONGINT): LONGINT;
  VAR result, bit: LONGINT;
BEGIN
  result := 0; bit := 1;
  WHILE (a # 0) OR (b # 0) DO
    IF a MOD 2 # b MOD 2 THEN INC(result, bit) END;
    a := a DIV 2; b := b DIV 2; bit := bit * 2
  END;
  RETURN result
END Xor;

PROCEDURE Power(n: LONGINT): LONGINT;
  VAR result: LONGINT;
BEGIN
  result := 1;
  WHILE n > 0 DO result := result * 2; DEC(n) END;
  RETURN result
END Power;

PROCEDURE Bit(value, position: LONGINT): BOOLEAN;
BEGIN RETURN ODD(value DIV Power(position)) END Bit;

PROCEDURE RawModules(version: LONGINT): LONGINT;
  VAR result, align: LONGINT;
BEGIN
  result := (16 * version + 128) * version + 64;
  IF version >= 2 THEN
    align := version DIV 7 + 2;
    DEC(result, (25 * align - 10) * align - 55);
    IF version >= 7 THEN DEC(result, 36) END
  END;
  RETURN result
END RawModules;

PROCEDURE DataWords(version, level: LONGINT): LONGINT;
BEGIN
  RETURN RawModules(version) DIV 8 -
    LONG(eccWords[level, version]) * LONG(blockCount[level, version])
END DataWords;

PROCEDURE Append(w: Work; value, count: LONGINT; VAR length: LONGINT);
  VAR i, at, byte: LONGINT;
BEGIN
  FOR i := count - 1 TO 0 BY -1 DO
    IF Bit(value, i) THEN
      at := length DIV 8; byte := ORD(w.data[at]);
      w.data[at] := CHR(byte + Power(7 - length MOD 8))
    END;
    INC(length)
  END
END Append;

PROCEDURE Multiply(x, y: LONGINT): LONGINT;
  VAR z, i: LONGINT;
BEGIN
  z := 0;
  FOR i := 7 TO 0 BY -1 DO
    z := z * 2;
    IF z >= 256 THEN z := Xor(z, 285) END;
    IF Bit(y, i) THEN z := Xor(z, x) END
  END;
  RETURN z
END Multiply;

PROCEDURE Interleave(w: Work; version, level: LONGINT);
  VAR blocks, degree, raw, count, shortBlocks, shortData: LONGINT;
    root, i, j, k, start, length, factor, value: LONGINT;
BEGIN
  blocks := blockCount[level, version]; degree := eccWords[level, version];
  raw := RawModules(version) DIV 8; count := DataWords(version, level);
  shortBlocks := blocks - raw MOD blocks; shortData := raw DIV blocks - degree;
  FOR i := 0 TO degree - 1 DO w.divisor[i] := 0X END;
  w.divisor[degree - 1] := 1X; root := 1;
  FOR i := 0 TO degree - 1 DO
    FOR j := 0 TO degree - 1 DO
      value := Multiply(ORD(w.divisor[j]), root);
      IF j + 1 < degree THEN value := Xor(value, ORD(w.divisor[j + 1])) END;
      w.divisor[j] := CHR(value)
    END;
    root := Multiply(root, 2)
  END;
  start := 0;
  FOR i := 0 TO blocks - 1 DO
    length := shortData; IF i >= shortBlocks THEN INC(length) END;
    FOR j := 0 TO degree - 1 DO w.remainder[j] := 0X END;
    FOR j := 0 TO length - 1 DO
      factor := Xor(ORD(w.data[start + j]), ORD(w.remainder[0]));
      FOR k := 0 TO degree - 1 DO
        value := Multiply(ORD(w.divisor[k]), factor);
        IF k + 1 < degree THEN value := Xor(value, ORD(w.remainder[k + 1])) END;
        w.remainder[k] := CHR(value)
      END
    END;
    k := i;
    FOR j := 0 TO length - 1 DO
      IF j = shortData THEN DEC(k, shortBlocks) END;
      w.words[k] := w.data[start + j]; INC(k, blocks)
    END;
    k := count + i;
    FOR j := 0 TO degree - 1 DO w.words[k] := w.remainder[j]; INC(k, blocks) END;
    INC(start, length)
  END
END Interleave;

PROCEDURE Function(w: Work; x, y: LONGINT; dark: BOOLEAN);
  VAR at: LONGINT;
BEGIN
  at := y * w.code.size + x;
  w.code.modules[at] := dark; w.function[at] := TRUE
END Function;

PROCEDURE Finder(w: Work; cx, cy: LONGINT);
  VAR dx, dy, x, y, distance: LONGINT;
BEGIN
  FOR dy := -4 TO 4 DO
    FOR dx := -4 TO 4 DO
      x := cx + dx; y := cy + dy; distance := ABS(dx);
      IF ABS(dy) > distance THEN distance := ABS(dy) END;
      IF (x >= 0) & (y >= 0) & (x < w.code.size) & (y < w.code.size) THEN
        Function(w, x, y, (distance # 2) & (distance # 4))
      END
    END
  END
END Finder;

PROCEDURE Format(w: Work; level, mask: LONGINT);
  VAR data, rem, bits, i, size: LONGINT;
BEGIN
  size := w.code.size; data := Xor(level, 1) * 8 + mask; rem := data;
  FOR i := 0 TO 9 DO rem := Xor(rem * 2, rem DIV 512 * 1335) END;
  bits := Xor(data * 1024 + rem, 21522);
  FOR i := 0 TO 5 DO Function(w, 8, i, Bit(bits, i)) END;
  Function(w, 8, 7, Bit(bits, 6)); Function(w, 8, 8, Bit(bits, 7));
  Function(w, 7, 8, Bit(bits, 8));
  FOR i := 9 TO 14 DO Function(w, 14 - i, 8, Bit(bits, i)) END;
  FOR i := 0 TO 7 DO Function(w, size - 1 - i, 8, Bit(bits, i)) END;
  FOR i := 8 TO 14 DO Function(w, 8, size - 15 + i, Bit(bits, i)) END;
  Function(w, 8, size - 8, TRUE)
END Format;

PROCEDURE Functions(w: Work; version, level: LONGINT);
  VAR size, i, j, dx, dy, count, step, position, x, y, rem, bits, a, b: LONGINT;
    align: ARRAY 7 OF LONGINT;
BEGIN
  size := w.code.size;
  FOR i := 0 TO size * size - 1 DO w.function[i] := FALSE; w.code.modules[i] := FALSE END;
  FOR i := 0 TO size - 1 DO
    Function(w, 6, i, ~ODD(i)); Function(w, i, 6, ~ODD(i))
  END;
  Finder(w, 3, 3); Finder(w, size - 4, 3); Finder(w, 3, size - 4);
  IF version > 1 THEN
    count := version DIV 7 + 2;
    step := (version * 8 + count * 3 + 5) DIV (count * 4 - 4) * 2;
    align[0] := 6; position := size - 7;
    FOR i := count - 1 TO 1 BY -1 DO align[i] := position; DEC(position, step) END;
    FOR i := 0 TO count - 1 DO
      FOR j := 0 TO count - 1 DO
        IF ~(((i = 0) & (j = 0)) OR ((i = 0) & (j = count - 1)) OR
             ((i = count - 1) & (j = 0))) THEN
          FOR dy := -2 TO 2 DO
            FOR dx := -2 TO 2 DO
              x := align[i] + dx; y := align[j] + dy;
              Function(w, x, y, (ABS(dx) = 2) OR (ABS(dy) = 2) OR ((dx = 0) & (dy = 0)))
            END
          END
        END
      END
    END
  END;
  Format(w, level, 0);
  IF version >= 7 THEN
    rem := version;
    FOR i := 0 TO 11 DO rem := Xor(rem * 2, rem DIV 2048 * 7973) END;
    bits := version * 4096 + rem;
    FOR i := 0 TO 17 DO
      a := size - 11 + i MOD 3; b := i DIV 3;
      Function(w, a, b, Bit(bits, i)); Function(w, b, a, Bit(bits, i))
    END
  END
END Functions;

PROCEDURE Draw(w: Work; count: LONGINT);
  VAR size, right, vertical, j, x, y, index, at: LONGINT;
BEGIN
  size := w.code.size; right := size - 1; index := 0;
  WHILE right >= 1 DO
    IF right = 6 THEN right := 5 END;
    FOR vertical := 0 TO size - 1 DO
      IF (right + 1) DIV 2 MOD 2 = 0 THEN y := size - 1 - vertical ELSE y := vertical END;
      FOR j := 0 TO 1 DO
        x := right - j; at := y * size + x;
        IF ~w.function[at] & (index < count * 8) THEN
          w.code.modules[at] := Bit(ORD(w.words[index DIV 8]), 7 - index MOD 8); INC(index)
        END
      END
    END;
    DEC(right, 2)
  END
END Draw;

PROCEDURE Mask(w: Work; mask: LONGINT);
  VAR size, x, y, at: LONGINT; invert: BOOLEAN;
BEGIN
  size := w.code.size;
  FOR y := 0 TO size - 1 DO
    FOR x := 0 TO size - 1 DO
      at := y * size + x;
      IF ~w.function[at] THEN
        CASE mask OF
        | 0: invert := (x + y) MOD 2 = 0
        | 1: invert := y MOD 2 = 0
        | 2: invert := x MOD 3 = 0
        | 3: invert := (x + y) MOD 3 = 0
        | 4: invert := (x DIV 3 + y DIV 2) MOD 2 = 0
        | 5: invert := x * y MOD 2 + x * y MOD 3 = 0
        | 6: invert := (x * y MOD 2 + x * y MOD 3) MOD 2 = 0
        | 7: invert := ((x + y) MOD 2 + x * y MOD 3) MOD 2 = 0
        ELSE invert := FALSE
        END;
        IF invert THEN w.code.modules[at] := ~w.code.modules[at] END
      END
    END
  END
END Mask;

PROCEDURE AddRun(VAR history: History; length, size: LONGINT);
  VAR i: LONGINT;
BEGIN
  IF history[0] = 0 THEN INC(length, size) END;
  FOR i := 6 TO 1 BY -1 DO history[i] := history[i - 1] END;
  history[0] := length
END AddRun;

PROCEDURE Patterns(VAR history: History): LONGINT;
  VAR n, count: LONGINT;
BEGIN
  n := history[1]; count := 0;
  IF (n > 0) & (history[2] = n) & (history[3] = 3 * n) &
      (history[4] = n) & (history[5] = n) THEN
    IF (history[0] >= 4 * n) & (history[6] >= n) THEN INC(count) END;
    IF (history[6] >= 4 * n) & (history[0] >= n) THEN INC(count) END
  END;
  RETURN count
END Patterns;

PROCEDURE Penalty(code: Code): LONGINT;
  VAR score, size, axis, line, position, at, run, i, dark, total, k: LONGINT;
    history: History; color, value: BOOLEAN;
BEGIN
  score := 0; size := code.size;
  FOR axis := 0 TO 1 DO
    FOR line := 0 TO size - 1 DO
      color := FALSE; run := 0;
      FOR i := 0 TO 6 DO history[i] := 0 END;
      FOR position := 0 TO size - 1 DO
        IF axis = 0 THEN at := line * size + position ELSE at := position * size + line END;
        value := code.modules[at];
        IF value = color THEN
          INC(run);
          IF run = 5 THEN INC(score, 3) ELSIF run > 5 THEN INC(score) END
        ELSE
          AddRun(history, run, size);
          IF ~color THEN INC(score, Patterns(history) * 40) END;
          color := value; run := 1
        END
      END;
      IF color THEN AddRun(history, run, size); run := 0 END;
      AddRun(history, run + size, size); INC(score, Patterns(history) * 40)
    END
  END;
  FOR line := 0 TO size - 2 DO
    FOR position := 0 TO size - 2 DO
      at := line * size + position; value := code.modules[at];
      IF (value = code.modules[at + 1]) & (value = code.modules[at + size]) &
          (value = code.modules[at + size + 1]) THEN INC(score, 3) END
    END
  END;
  dark := 0; total := size * size;
  FOR i := 0 TO total - 1 DO IF code.modules[i] THEN INC(dark) END END;
  k := (ABS(dark * 20 - total * 10) + total - 1) DIV total - 1;
  RETURN score + k * 10
END Penalty;

PROCEDURE EncodeAdvanced*(VAR data: ARRAY OF CHAR; length, level, min, max, mask: LONGINT): Code;
  VAR w: Work; version, countBits, capacity, used, i, pad, n, best, score: LONGINT;
BEGIN
  IF (length < 0) OR (length > LEN(data)) OR (length > maxBytes) OR
      (level < low) OR (level > high) OR (min < 1) OR (max > maxVersion) OR
      (min > max) OR (mask < autoMask) OR (mask > 7) THEN RETURN NIL END;
  version := min;
  LOOP
    IF version < 10 THEN countBits := 8 ELSE countBits := 16 END;
    capacity := DataWords(version, level) * 8; used := 4 + countBits + length * 8;
    IF (length < Power(countBits)) & (used <= capacity) THEN EXIT END;
    IF version = max THEN RETURN NIL END;
    INC(version)
  END;
  NEW(w); NEW(w.code);
  w.code.version := version; w.code.size := version * 4 + 17; w.code.level := level;
  FOR i := 0 TO capacity DIV 8 - 1 DO w.data[i] := 0X END;
  used := 0; Append(w, 4, 4, used); Append(w, length, countBits, used);
  FOR i := 0 TO length - 1 DO Append(w, ORD(data[i]), 8, used) END;
  n := capacity - used; IF n > 4 THEN n := 4 END;
  Append(w, 0, n, used); Append(w, 0, (8 - used MOD 8) MOD 8, used);
  pad := 236;
  WHILE used < capacity DO Append(w, pad, 8, used); pad := Xor(pad, 253) END;
  Interleave(w, version, level); Functions(w, version, level);
  Draw(w, RawModules(version) DIV 8);
  IF mask = autoMask THEN
    best := MAX(LONGINT);
    FOR i := 0 TO 7 DO
      Mask(w, i); Format(w, level, i); score := Penalty(w.code);
      IF score < best THEN best := score; mask := i END;
      Mask(w, i)
    END
  END;
  Mask(w, mask); Format(w, level, mask); w.code.mask := mask;
  RETURN w.code
END EncodeAdvanced;

PROCEDURE EncodeBytes*(VAR data: ARRAY OF CHAR; length, level: LONGINT): Code;
BEGIN RETURN EncodeAdvanced(data, length, level, 1, maxVersion, autoMask) END EncodeBytes;

PROCEDURE EncodeText*(VAR text: ARRAY OF CHAR; level: LONGINT): Code;
  VAR length: LONGINT;
BEGIN
  length := 0;
  WHILE (length < LEN(text)) & (length <= maxBytes) & (text[length] # 0X) DO INC(length) END;
  IF (length = LEN(text)) OR (length > maxBytes) THEN RETURN NIL END;
  RETURN EncodeBytes(text, length, level)
END EncodeText;

PROCEDURE IsDark*(code: Code; x, y: LONGINT): BOOLEAN;
BEGIN
  IF (code = NIL) OR (x < 0) OR (y < 0) OR (x >= code.size) OR (y >= code.size) THEN RETURN FALSE END;
  RETURN code.modules[y * code.size + x]
END IsDark;

PROCEDURE Row(VAR table: Table; level: LONGINT; text: ARRAY OF CHAR);
  VAR i, column, value: LONGINT;
BEGIN
  i := 0; column := 1;
  WHILE text[i] # 0X DO
    value := 0;
    WHILE (text[i] >= "0") & (text[i] <= "9") DO value := value * 10 + ORD(text[i]) - ORD("0"); INC(i) END;
    table[level, column] := SHORT(value); INC(column);
    IF text[i] = " " THEN INC(i) END
  END
END Row;

BEGIN
  Row(eccWords, low, "7 10 15 20 26 18 20 24 30 18 20 24 26 30 22 24 28 30 28 28 28 28 30 30 26 28 30 30 30 30 30 30 30 30 30 30 30 30 30 30");
  Row(eccWords, medium, "10 16 26 18 24 16 18 22 22 26 30 22 22 24 24 28 28 26 26 26 26 28 28 28 28 28 28 28 28 28 28 28 28 28 28 28 28 28 28 28");
  Row(eccWords, quartile, "13 22 18 26 18 24 18 22 20 24 28 26 24 20 30 24 28 28 26 30 28 30 30 30 30 28 30 30 30 30 30 30 30 30 30 30 30 30 30 30");
  Row(eccWords, high, "17 28 22 16 22 28 26 26 24 28 24 28 22 24 24 30 28 28 26 28 30 24 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30");
  Row(blockCount, low, "1 1 1 1 1 2 2 2 2 4 4 4 4 4 6 6 6 6 7 8 8 9 9 10 12 12 12 13 14 15 16 17 18 19 19 20 21 22 24 25");
  Row(blockCount, medium, "1 1 1 2 2 4 4 4 5 5 5 8 9 9 10 10 11 13 14 16 17 17 18 20 21 23 25 26 28 29 31 33 35 37 38 40 43 45 47 49");
  Row(blockCount, quartile, "1 1 2 2 4 4 6 6 8 8 8 10 12 16 12 17 16 18 21 20 23 23 25 27 29 34 34 35 38 40 43 45 48 51 53 56 59 62 65 68");
  Row(blockCount, high, "1 1 2 4 4 4 5 6 8 8 11 11 16 16 18 16 19 21 25 25 25 34 30 32 35 37 40 42 45 48 51 54 57 60 63 66 70 74 77 81")
END QRCode.
