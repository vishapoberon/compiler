"""Compare MT19937 with the 1999 reference initializer and word algorithm."""

import argparse
import os
from pathlib import Path
import subprocess


def reference(seed=None, state=None):
    mask = 0xffffffff
    if state is None:
        state = []
        seed &= mask
        for _ in range(624):
            word = seed & 0xffff0000
            seed = (69069 * seed + 1) & mask
            word |= (seed & 0xffff0000) >> 16
            seed = (69069 * seed + 1) & mask
            state.append(word)
    else:
        state = list(state)
    while True:
        for i in range(624):
            y = (state[i] & 0x80000000) | (state[(i + 1) % 624] & 0x7fffffff)
            state[i] = state[(i + 397) % 624] ^ (y >> 1) ^ (0x9908b0df if y & 1 else 0)
        for y in state:
            y ^= y >> 11
            y ^= (y << 7) & 0x9d2c5680
            y ^= (y << 15) & 0xefc60000
            y ^= y >> 18
            yield y - 0x100000000 if y & 0x80000000 else y


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--voc", type=Path, required=True)
    parser.add_argument("--vocroot", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--model", choices=("2", "C"), required=True)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    image = args.vocroot.resolve()
    source = Path(__file__).resolve()
    root = source.parents[3]
    env = dict(os.environ, VOCROOT=str(image), VOCLIBDIR=str(image / "lib"),
               OBERON="." + os.pathsep + str(image / args.model / "sym"))
    voc = str(args.voc.resolve())
    subprocess.run([voc, "-O" + args.model, "-sF", str(root / "src/library/misc/MersenneTwister.Mod")],
                   cwd=work, env=env, check=True)
    subprocess.run([voc, "-O" + args.model, "-sm", str(source.with_name("TestMersenneTwister.Mod"))],
                   cwd=work, env=env, check=True)
    executable = str(work / "TestMersenneTwister")

    def run(*arguments):
        return subprocess.run([executable, *arguments], cwd=work, env=env,
                              capture_output=True, text=True, timeout=20)

    seeds = [0, 1, 4357, -1, -2147483648, 2147483647]
    if args.model == "C":
        seeds.extend((4294971653, -4294967297, 9223372036854775807))
    for seed in seeds:
        result = run("int", str(seed))
        assert result.returncode == 0, result
        actual = list(map(int, result.stdout.split()))
        generator = reference(seed)
        expected = [next(generator) for _ in range(1300)]
        assert actual == expected, (seed, actual[:10], expected[:10])
    result = run("default")
    generator = reference(4357)
    assert result.returncode == 0 and list(map(int, result.stdout.split())) == [next(generator) for _ in range(1300)], result
    result = run("state")
    generator = reference(state=[0x80000000, *range(1, 624)])
    assert result.returncode == 0 and list(map(int, result.stdout.split())) == [next(generator) for _ in range(1300)], result
    result = run("numeric")
    assert result.returncode == 0 and result.stdout == "MersenneTwister numeric checks passed\n", result
    for case in ("zero", "invalid"):
        result = run(case)
        assert result.returncode == 100 and "ASSERT code 100" in result.stdout + result.stderr, result
    print("MersenneTwister: " + str((len(seeds) + 2) * 1300) +
          " reference words, real/range/Gaussian checks passed in model " + args.model)


if __name__ == "__main__":
    main()
