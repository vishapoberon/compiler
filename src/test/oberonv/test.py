import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

parser = argparse.ArgumentParser()
parser.add_argument("--voc", required=True)
parser.add_argument("--vocroot", required=True)
parser.add_argument("--work", required=True)
parser.add_argument("--model", choices=("2", "C"), default="2")
parser.add_argument("--cpu", action="store_true")
parser.add_argument("--cc", nargs="+")
args = parser.parse_args()
voc = str(Path(args.voc).resolve())
image = Path(args.vocroot).resolve()
work = Path(args.work).resolve()
work.mkdir(parents=True, exist_ok=True)
sources = Path(__file__).resolve().parent
headers = image / args.model / "include"
library = image / "lib" / ("libvoc-O" + args.model + ".a")
env = dict(os.environ, VOCROOT=str(image), VOCLIBDIR=str(image / "lib"),
           OBERON=str(image / args.model / "sym"))


def include(cc):
    return ("-I" if Path(cc).name == "tcc" else "-iquote") + str(headers)


def run(command, success=True, extra_env=None):
    if command[0] == voc:
        command = [voc, "-O" + args.model, *command[1:]]
    result = subprocess.run(list(map(str, command)), cwd=work, env=dict(env, **(extra_env or {})), text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30)
    assert (result.returncode == 0) == success, (command, result.stdout)
    return result.stdout


def source(name, declarations, body):
    path = work / (name + ".Mod")
    path.write_text("MODULE " + name + ";\n" + declarations + "\nBEGIN\n" + body +
                    "\nEND " + name + ".\n")
    return path


language = "-sSjm" + ("P" if args.cpu else "")
run([voc, language, sources / "TestAll.Mod"])
generated = (work / "TestAll.c").read_text()
assert ("#pragma omp" in generated) == args.cpu
assert "__all" in generated and "__X_AT(" in generated

compilers = args.cc or [cc for cc in ("gcc", "clang", "tcc") if shutil.which(cc)]
if args.cpu:
    compilers = [cc for cc in compilers if cc != "tcc"]
assert compilers, "no C compiler found"
for cc in compilers:
    executable = work / ("TestAll-" + cc)
    run([cc, "-O2", *(["-fopenmp"] if args.cpu else []), "-fno-strict-aliasing", "-DVOC_MAIN_PROGRAM=1",
         include(cc), work / "TestAll.c",
         library, *(["-ldl"] if sys.platform.startswith("linux") else []),
         "-lm", "-o", executable])
    for threads in ((1, 2, 4) if args.cpu else (1,)):
        assert "ALL tests passed" in run([executable], extra_env={
            "OMP_NUM_THREADS": str(threads), "OMP_DYNAMIC": "FALSE", "OMP_THREAD_LIMIT": str(threads)})
    print(cc + (": OpenMP ALL passed with 1, 2 and 4 threads" if args.cpu else ": sequential ALL passed"))

declarations = "TYPE P = POINTER TO RECORD END; VAR a, b: ARRAY 16 OF INTEGER; i, s, n: INTEGER;"
invalid = [
    ("RealBound", "ALL r = 0.0 .. 3 DO a[r] := r END", 164),
    ("BooleanBound", "ALL r = FALSE .. TRUE DO a[r] := r END", 164),
    ("TypeBound", "ALL r = INTEGER .. 3 DO a[r] := r END", 164),
    ("CharacterBound", 'ALL r = "A" .. "Z" DO a[r] := 0 END', 164),
    ("ReadOnly", "ALL r = 0 .. 3 DO r := 1 END", 76),
    ("Escaping", "ALL r = 0 .. 3 DO a[r] := r END; s := r", 0),
    ("Scalar", "ALL r = 0 .. 3 DO s := s+r END", 163),
    ("SharedElement", "ALL r = 0 .. 3 DO a[0] := r END", 163),
    ("ForwardDependence", "ALL r = 1 .. 3 DO a[r] := a[r-1] END", 166),
    ("BackwardDependence", "ALL r = 0 .. 3 DO a[r] := a[r+1] END", 166),
    ("CrossStatement", "ALL r = 0 .. 3 DO a[r] := b[r]; b[r+1] := a[r] END", 166),
    ("DynamicDependence", "ALL r = 1 .. n DO a[r] := a[r-1] END", 166),
    ("OverlappingWrites", "ALL r = 0 .. 3 DO a[r] := 1; a[r+1] := 2 END", 166),
    ("BroadcastDependence", "ALL r = 0 .. 3 DO a[r] := a[0] END", 166),
    ("WrongType", "ALL r = 0 .. 3 DO a[r] := TRUE END", 113),
    ("Procedure", "ALL r = 0 .. 3 DO INC(a[r]) END", 161),
    ("ControlFlow", "ALL r = 0 .. 3 DO IF r = 0 THEN a[r] := 1 END END", 161),
    ("Nested", "ALL r = 0 .. 3 DO ALL t = 0 .. 3 DO a[r] := t END END", 161),
    ("MissingDimension", "ALL r, t = 0 .. 3 DO a[r] := t END", 163),
    ("MissingSecondDimension", "ALL r = 0 .. 3, t = 1 .. 4 DO a[r] := t END", 163),
    ("PrivateUnassigned", "ALL r = 0 .. 3 WITH t: INTEGER DO a[r] := t END", 167),
    ("PrivateSelfRead", "ALL r = 0 .. 3 WITH t: INTEGER DO t := t+1; a[r] := t END", 167),
    ("PrivateArray", "ALL r = 0 .. 3 WITH t: ARRAY 2 OF INTEGER DO a[r] := 0 END", 165),
    ("PrivateEscaping", "ALL r = 0 .. 3 WITH t: INTEGER DO t := r; a[r] := t END; s := t", 0),
    ("PrivateDuplicate", "ALL r = 0 .. 3 WITH t, t: INTEGER DO t := r; a[r] := t END", 1),
    ("PrivateRange", "ALL r = 0 .. 3 WITH r: INTEGER DO r := 1; a[r] := 0 END", 1),
    ("PrivateIndex", "ALL r = 0 .. 3 WITH t: INTEGER DO a[r+t] := r END", 167),
    ("PrivatePointer", "ALL r = 0 .. 3 WITH t: P DO a[r] := 0 END", 165),
    ("MissingRange", "ALL r = 0 DO a[r] := r END", 21),
    ("TrailingSemicolon", "ALL r = 0 .. 3 DO a[r] := r; END", 161),
    ("MissingSeparator", "ALL r = 0 .. 3 DO a[r] := r END ALL r = 0 .. 3 DO b[r] := r END", 39),
]
for name, body, error in invalid:
    path = source("Bad" + name, declarations, body)
    output = run([voc, language, path], success=False)
    assert "err " + str(error) + " " in output, (name, output)

path = source("BadCall", declarations +
              "\nPROCEDURE F(x: INTEGER): INTEGER; BEGIN RETURN x END F;",
              "ALL r = 0 .. 3 DO a[r] := F(r) END")
assert "err 162 " in run([voc, language, path], success=False)
path = source("BadRangeAddress", "IMPORT SYSTEM; VAR addresses: ARRAY 4 OF SYSTEM.ADDRESS;",
              "ALL r = 0 .. 3 DO addresses[r] := SYSTEM.ADR(r) END")
assert "err 127 " in run([voc, language, path], success=False)
path = source("BadLocalAddress", "IMPORT SYSTEM; VAR addresses: ARRAY 4 OF SYSTEM.ADDRESS;",
              "ALL r = 0 .. 3 WITH t: INTEGER DO t := r; addresses[r] := SYSTEM.ADR(t) END")
assert "err 127 " in run([voc, language, path], success=False)
path = source("Disjoint", declarations, "ALL r = 0 .. 3 DO a[r] := a[r+8] END")
run([voc, language, path])

compat = source("Compatibility", "VAR ALL: INTEGER;", "ALL := 4; ASSERT(ALL = 4)")
run([voc, "-sSm", compat])
run([voc, "-sSmjj", compat])
run([voc, "-sSm", compat, "-j"], success=False)
run([voc, "-sSmj", compat, "-j"])
all_source = source("PerFile", declarations, "ALL r = 0 .. 3 DO a[r] := r END")
run([voc, "-sSm", all_source, "-j", compat])
run([voc, "-sSmj", all_source, compat, "-j"])
for flags, message in (("P", "require -j"), ("G", "require -j"),
                       ("jPG", "mutually exclusive")):
    assert message in run([voc, "-sSm" + flags, compat], success=False)
run([voc, "-sSmPPGGjj", compat])
run([voc, "-sSmjP", all_source])
assert "#pragma omp parallel for" in (work / "PerFile.c").read_text()
run([voc, "-sSmjPP", all_source])
assert "#pragma omp" not in (work / "PerFile.c").read_text()
run([voc, "-sSmjG", all_source])
assert "#pragma omp target teams distribute parallel for" in (work / "PerFile.c").read_text()
run([voc, "-sSmjGG", all_source])
assert "#pragma omp" not in (work / "PerFile.c").read_text()
ordinary_for = source("OrdinaryFor", declarations, "FOR i := 0 TO 3 DO a[i] := i END")
run([voc, "-sSm", ordinary_for])
ordinary_c = (work / "OrdinaryFor.c").read_text().splitlines()[1:]
run([voc, "-sSmj", ordinary_for])
assert ordinary_c == (work / "OrdinaryFor.c").read_text().splitlines()[1:]
run([voc, "-sSmjP", ordinary_for])
assert "#pragma omp" not in (work / "OrdinaryFor.c").read_text()

for name, bounds in (("Below", "-1 .. 0"), ("Above", "15 .. 16")):
    path = source("Bounds" + name, declarations, "ALL r = " + bounds + " DO a[r] := r END")
    run([voc, language, path])
    for cc in compilers:
        executable = work / ("Bounds" + name + "-" + cc)
        run([cc, *(["-fopenmp"] if args.cpu else []), "-DVOC_MAIN_PROGRAM=1", include(cc),
             work / ("Bounds" + name + ".c"), library,
             *(["-ldl"] if sys.platform.startswith("linux") else []), "-lm", "-o", executable])
        assert "Halt(-2)" in run([executable], success=False,
                                  extra_env={"OMP_NUM_THREADS": "4", "OMP_DYNAMIC": "FALSE"})

if args.cpu:
    output = run([compilers[0], include(compilers[0]), "-c", work / "TestAll.c"], success=False)
    assert "OpenMP CPU output requires" in output
    if shutil.which("tcc"):
        output = run(["tcc", include("tcc"), "-c", work / "TestAll.c"], success=False)
        assert "OpenMP CPU output requires" in output

print(str(len(invalid) + 3) + " invalid ALL cases rejected")
print("scope, bounds checks, option toggling and Oberon-2 compatibility passed")

run([voc, language, sources / "TestMultiAll.Mod"])
generated = (work / "TestMultiAll.c").read_text()
assert ("#pragma omp parallel for" in generated) == args.cpu
for cc in compilers:
    executable = work / ("TestMultiAll-" + cc)
    run([cc, "-O2", *(["-fopenmp"] if args.cpu else []), "-fno-strict-aliasing", "-DVOC_MAIN_PROGRAM=1",
         include(cc), work / "TestMultiAll.c", library,
         *(["-ldl"] if sys.platform.startswith("linux") else []), "-lm", "-o", executable])
    for threads in ((1, 2, 4) if args.cpu else (1,)):
        assert "multidimensional ALL tests passed" in run([executable], extra_env={
            "OMP_NUM_THREADS": str(threads), "OMP_DYNAMIC": "FALSE", "OMP_THREAD_LIMIT": str(threads)})
    print(cc + ": multidimensional ALL passed")

matrix_declarations = "VAR m: ARRAY 8, 8 OF LONGINT; s: LONGINT;"
for name, body, error in (
    ("RowDependence", "ALL i, j = 1 .. 3 DO m[i, j] := m[i-1, j] END", 166),
    ("ColumnDependence", "ALL i, j = 1 .. 3 DO m[i, j] := m[i, j-1] END", 166),
    ("Transposed", "ALL i, j = 0 .. 3 DO m[i, j] := m[j, i] END", 181),
    ("OverlappingWrites", "ALL i, j = 0 .. 3 DO m[i, j] := 1; m[i, j+1] := 2 END", 166),
    ("Duplicate", "ALL i, i = 0 .. 3 DO m[i, i] := 0 END", 1),
    ("ReadOnly", "ALL i, j = 0 .. 3 DO j := 0 END", 76),
    ("Escaping", "ALL i, j = 0 .. 3 DO m[i, j] := i+j END; s := j", 0),
    ("BoundScope", "ALL i = 0 .. 3, j = i .. 3 DO m[i, j] := 0 END", 0),
    ("PrivateUnassigned", "ALL i, j = 0 .. 3 WITH t: LONGINT DO m[i, j] := t END", 167),
    ("RealBound", "ALL i = 0 .. 3, j = 0.0 .. 3 DO m[i, j] := 0 END", 164),
):
    path = source("BadMulti" + name, matrix_declarations, body)
    output = run([voc, language, path], success=False)
    assert "err " + str(error) + " " in output, (name, output)

for name, ranges in (
    ("RowBelow", "i = -1 .. 0, j = 0 .. 1"),
    ("RowAbove", "i = 7 .. 8, j = 0 .. 1"),
    ("ColumnBelow", "i = 0 .. 1, j = -1 .. 0"),
    ("ColumnAbove", "i = 0 .. 1, j = 7 .. 8"),
):
    path = source("MultiBounds" + name, matrix_declarations, "ALL " + ranges + " DO m[i, j] := i+j END")
    run([voc, language, path])
    for cc in compilers:
        executable = work / ("MultiBounds" + name + "-" + cc)
        run([cc, *(["-fopenmp"] if args.cpu else []), "-DVOC_MAIN_PROGRAM=1", include(cc),
             work / ("MultiBounds" + name + ".c"), library,
             *(["-ldl"] if sys.platform.startswith("linux") else []), "-lm", "-o", executable])
        assert "Halt(-2)" in run([executable], success=False,
                                  extra_env={"OMP_NUM_THREADS": "1", "OMP_DYNAMIC": "FALSE"})
        if args.cpu:
            run([executable], success=False,
                extra_env={"OMP_NUM_THREADS": "4", "OMP_THREAD_LIMIT": "4", "OMP_DYNAMIC": "FALSE"})
print("multidimensional ranges, private scalars, scope, dependence checks and bounds passed")

for number, body in enumerate((
    "ALL DO END", "ALL , = 0 .. 1 DO END", "ALL i, = 0 .. 1 DO END",
    "ALL i = 0 .. 1, DO END", "ALL i = 0 .. 1, j = DO END",
    "ALL i = 0 .. 1, j = 0 .. DO END", "ALL i = 0 .. 1 j = 0 .. 1 DO END",
    "ALL i, j 0 .. 1 DO END", "ALL i = 0 .. 1, j = 0 .. 1 WITH DO END",
)):
    path = source("MalformedMulti" + str(number), "", body)
    output = run([voc, language, path], success=False)
    assert "err " in output and "Terminated by Halt" not in output, (body, output)
print("malformed multidimensional ALL forms produce compiler diagnostics")
