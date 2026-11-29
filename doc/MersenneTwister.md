# MersenneTwister

`MersenneTwister` implements MT19937 using a global 624-word state. It is a
deterministic pseudorandom generator for simulation and games. Security-sensitive
keys, tokens and nonces require a cryptographic random source.

- `SetSeed(seed)` initializes the state from the low 32 bits of `seed`, using
  the original 1999 MT19937 initializer. The default seed is 4357. Sequences
  differ from implementations using the 2002 seed initializer.
- `State` is an array of 624 sets representing 32-bit words. `SetSeeds(state)`
  imports this raw state and resets the output position. It rejects states whose
  effective 19937 bits are all zero. It does not expand a short array of seeds.
- `Int()` returns a signed 32-bit result. Wider `LONGINT` types receive the
  sign-extended value.
- `IntRange(range)` returns an unbiased integer in `[0, range)`, including when
  `LONGINT` is 64 bits. `range` must be positive.
- `Real()` returns a `LONGREAL` in `[0, 1)`, using the unsigned 32-bit word.
- `Gauss(mean, std)` generates a normal variate with nonnegative standard
  deviation. It caches the second polar Box-Muller variate; both seed procedures
  clear the cache.
- `Randomize` mixes the platform time into a seed. It does not provide
  cryptographic entropy.

The implementation uses Oberon set operations for fixed-width arithmetic and
logical shifts, without relying on integer overflow, byte order or native
integer widths. The original licensing and port attribution remain in the
source.

Run `make -C src/test/random test`, selecting `VOC`, `VOCROOT`, `MODEL` and
`BUILD` as needed. The regression suite compares at least 10400 words against the
[1999 reference algorithm](https://www.math.sci.hiroshima-u.ac.jp/m-mat/MT/VERSIONS/C-LANG/991029/mt19937int.c),
crosses multiple twist boundaries, and checks ranges, real values, Gaussian
cache reset and invalid inputs. Both type models are included in the confidence
suite.
