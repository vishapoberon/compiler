MODULE MersenneTwister;

IMPORT SYSTEM, Platform, MathL;

CONST MT19937N* = 624; MT19937M = 397; Seed0 = 4357;

TYPE State* = ARRAY MT19937N OF SET;

VAR Seed-: LONGINT;
   mt: State; index: INTEGER;
   matrix, maskB, maskC, multiplier: SET;
   gaussValue: LONGREAL; gaussReady: BOOLEAN;

PROCEDURE Word(value: LONGINT): SET;
   VAR bits: SET; i: INTEGER;
BEGIN
   bits := {};
   FOR i := 0 TO 31 DO
      IF ODD(value) THEN INCL(bits, i) END;
      value := value DIV 2
   END;
   RETURN bits
END Word;

PROCEDURE Signed(bits: SET): LONGINT;
   VAR value: LONGINT; i: INTEGER;
BEGIN
   value := 0;
   FOR i := 30 TO 0 BY -1 DO
      value := value * 2;
      IF i IN bits THEN INC(value) END
   END;
   IF 31 IN bits THEN value := value - 2147483647 - 1 END;
   RETURN value
END Signed;

PROCEDURE Add(a, b: SET): SET;
   VAR carry: SET;
BEGIN
   WHILE b # {} DO
      carry := a * b; a := a / b; b := SYSTEM.LSH(carry, 1)
   END;
   RETURN a
END Add;

PROCEDURE NextSeed(value: SET): SET;
   VAR result, factor: SET;
BEGIN
   result := {0}; factor := multiplier;
   WHILE factor # {} DO
      IF 0 IN factor THEN result := Add(result, value) END;
      value := SYSTEM.LSH(value, 1); factor := SYSTEM.LSH(factor, -1)
   END;
   RETURN result
END NextSeed;

PROCEDURE SetSeed*(seed: LONGINT);
   VAR value: SET; i: INTEGER;
BEGIN
   Seed := seed; value := Word(seed);
   (* Preserve the 1999 MT19937 initializer, using arithmetic modulo 2^32. *)
   FOR i := 0 TO MT19937N - 1 DO
      mt[i] := value * {16..31};
      value := NextSeed(value);
      mt[i] := mt[i] + SYSTEM.LSH(value * {16..31}, -16);
      value := NextSeed(value)
   END;
   index := MT19937N; gaussReady := FALSE
END SetSeed;

PROCEDURE SetSeeds*(seedarray: State);
   VAR i: INTEGER; valid: BOOLEAN;
BEGIN
   valid := 31 IN seedarray[0];
   FOR i := 1 TO MT19937N - 1 DO valid := valid OR (seedarray[i] # {}) END;
   ASSERT(valid, 100);
   FOR i := 0 TO MT19937N - 1 DO mt[i] := seedarray[i] END;
   index := MT19937N; gaussReady := FALSE
END SetSeeds;

PROCEDURE NextWord(): SET;
   VAR i: INTEGER; y: SET;
BEGIN
   IF index >= MT19937N THEN
      IF index > MT19937N THEN SetSeed(Seed0) END;
      FOR i := 0 TO MT19937N - 1 DO
         y := mt[i] * {31} + mt[(i + 1) MOD MT19937N] * {0..30};
         mt[i] := mt[(i + MT19937M) MOD MT19937N] / SYSTEM.LSH(y, -1);
         IF 0 IN y THEN mt[i] := mt[i] / matrix END
      END;
      index := 0
   END;
   y := mt[index]; INC(index);
   y := y / SYSTEM.LSH(y, -11);
   y := y / (SYSTEM.LSH(y, 7) * maskB);
   y := y / (SYSTEM.LSH(y, 15) * maskC);
   RETURN y / SYSTEM.LSH(y, -18)
END NextWord;

(* Return a signed 32-bit word, sign-extended when LONGINT is wider. *)
PROCEDURE Int*(): LONGINT;
BEGIN RETURN Signed(NextWord()) END Int;

PROCEDURE Randomize*;
   VAR seconds, microseconds: LONGINT;
BEGIN
   Platform.GetTimeOfDay(seconds, microseconds);
   SetSeed(Signed(Word(seconds) / SYSTEM.LSH(Word(microseconds), 11)))
END Randomize;

PROCEDURE IntRange*(range: LONGINT): LONGINT;
   VAR value, limit: LONGINT; bits: SET; left: INTEGER;
BEGIN
   ASSERT(range > 0, 100);
   (* Rejection avoids modulo bias and supports either LONGINT width. *)
   REPEAT
      value := 0; limit := range - 1; left := 0;
      WHILE limit > 0 DO
         IF left = 0 THEN bits := NextWord(); left := 32 END;
         value := value * 2;
         IF 0 IN bits THEN INC(value) END;
         bits := SYSTEM.LSH(bits, -1); DEC(left); limit := limit DIV 2
      END
   UNTIL value < range;
   RETURN value
END IntRange;

PROCEDURE Real*(): LONGREAL;
   VAR bits: SET; value: LONGREAL; i: INTEGER;
BEGIN
   bits := NextWord(); value := 0;
   FOR i := 31 TO 0 BY -1 DO
      value := value * 2;
      IF i IN bits THEN value := value + 1 END
   END;
   RETURN value / 4294967296.0
END Real;

PROCEDURE Gauss*(mean, std: LONGREAL): LONGREAL;
   VAR r1, r2, s: LONGREAL;
BEGIN
   ASSERT(std >= 0, 100);
   IF gaussReady THEN
      gaussReady := FALSE; RETURN mean + std * gaussValue
   END;
   REPEAT
      r1 := 2 * Real() - 1; r2 := 2 * Real() - 1;
      s := r1 * r1 + r2 * r2
   UNTIL (s > 0) & (s < 1);
   s := MathL.sqrt((-2 * MathL.ln(s)) / s);
   gaussValue := r2 * s; gaussReady := TRUE;
   RETURN mean + std * r1 * s
END Gauss;

BEGIN
   matrix := Word(-1727483681); maskB := Word(-1658038656);
   maskC := Word(-272236544); multiplier := Word(69069);
   Seed := Seed0; index := MT19937N + 1; gaussReady := FALSE
END MersenneTwister.

(*----------------------------------------------------------------------
   Mersenne Twister: A 623-Dimensionally Equidistributed Uniform
   Pseudo-Random Number Generator.

   Original 1999 implementation:
   https://www.math.sci.hiroshima-u.ac.jp/m-mat/MT/VERSIONS/C-LANG/991029/mt19937int.c

   Coded by Takuji Nishimura, considering the suggestions by
   Topher Cooper and Marc Rieffel in July-Aug. 1997.

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later
   version.
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
   See the GNU Library General Public License for more details.
   You should have received a copy of the GNU Library General
   Public License along with this library; if not, write to the
   Free Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
   02111-1307  USA

   Copyright (C) 1997, 1999 Makoto Matsumoto and Takuji Nishimura.
   When you use this, send an email to: matumoto@math.keio.ac.jp
   with an appropriate reference to your work.

   REFERENCE
   M. Matsumoto and T. Nishimura,
   "Mersenne Twister: A 623-Dimensionally Equidistributed Uniform
   Pseudo-Random Number Generator",
   ACM Transactions on Modeling and Computer Simulation,
   Vol. 8, No. 1, January 1998, pp 3--30.

   Translated to OP and Delphi interface added by Roman Krejci (6.12.1999)
   http://www.rksolution.cz/delphi/tips.htm
   Revised 21.6.2000: Bug in the function RandInt_MT19937 fixed
----------------------------------------------------------------------*)
