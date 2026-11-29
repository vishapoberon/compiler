MODULE TestMersenneTwister;
IMPORT MersenneTwister, Out, Modules;
VAR mode: ARRAY 32 OF CHAR; seed, i, j, limit, value: LONGINT;
    bit: INTEGER; state: MersenneTwister.State;
    expected: ARRAY 1000 OF LONGREAL; r, first, cached: LONGREAL;
BEGIN
   Modules.GetArg(1, mode);
   IF (mode = "int") OR (mode = "default") OR (mode = "state") THEN
      IF mode = "int" THEN
         seed := 4357; Modules.GetIntArg(2, seed); MersenneTwister.SetSeed(seed)
      ELSIF mode = "state" THEN
         FOR i := 0 TO MersenneTwister.MT19937N - 1 DO
            state[i] := {}; j := i; bit := 0;
            WHILE j > 0 DO
               IF ODD(j) THEN INCL(state[i], bit) END;
               j := j DIV 2; INC(bit)
            END
         END;
         state[0] := {31}; MersenneTwister.SetSeeds(state)
      END;
      FOR i := 0 TO 1299 DO Out.Int(MersenneTwister.Int(), 0); Out.Ln END
   ELSIF mode = "zero" THEN
      FOR i := 0 TO MersenneTwister.MT19937N - 1 DO state[i] := {} END;
      MersenneTwister.SetSeeds(state)
   ELSIF mode = "invalid" THEN value := MersenneTwister.IntRange(0)
   ELSE
      MersenneTwister.SetSeed(123);
      FOR i := 0 TO 999 DO
         value := MersenneTwister.Int(); expected[i] := value;
         IF value < 0 THEN expected[i] := expected[i] + 4294967296.0 END;
         expected[i] := expected[i] / 4294967296.0
      END;
      MersenneTwister.SetSeed(123);
      FOR i := 0 TO 999 DO
         r := MersenneTwister.Real();
         ASSERT((r >= 0) & (r < 1) & (r = expected[i]), 100)
      END;
      limit := 1;
      FOR j := 0 TO 4 DO
         FOR i := 0 TO 999 DO
            value := MersenneTwister.IntRange(limit);
            ASSERT((value >= 0) & (value < limit), 100)
         END;
         IF j = 0 THEN limit := 2 ELSIF j = 1 THEN limit := 3
         ELSIF j = 2 THEN limit := 1000 ELSE limit := MAX(LONGINT) END
      END;
      MersenneTwister.SetSeed(456); first := MersenneTwister.Gauss(2, 3);
      cached := MersenneTwister.Gauss(2, 3);
      MersenneTwister.SetSeed(456);
      ASSERT(MersenneTwister.Gauss(2, 3) = first, 100);
      ASSERT(MersenneTwister.Gauss(2, 3) = cached, 100);
      MersenneTwister.SetSeed(456); r := MersenneTwister.Gauss(2, 3);
      MersenneTwister.SetSeed(456);
      ASSERT(MersenneTwister.Gauss(2, 3) = first, 100);
      ASSERT(MersenneTwister.Gauss(9, 0) = 9, 100);
      FOR i := 0 TO MersenneTwister.MT19937N - 1 DO state[i] := {0, 4, 13, 31} END;
      MersenneTwister.SetSeeds(state); first := MersenneTwister.Gauss(0, 1);
      MersenneTwister.SetSeeds(state);
      ASSERT(MersenneTwister.Gauss(0, 1) = first, 100);
      MersenneTwister.Randomize;
      ASSERT(MersenneTwister.IntRange(100) < 100, 100);
      Out.String("MersenneTwister numeric checks passed"); Out.Ln
   END
END TestMersenneTwister.
