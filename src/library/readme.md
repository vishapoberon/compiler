# Library modules

| Sources | Purpose |
| --- | --- |
| `Args.Mod`, `Console.Mod` | Command-line arguments and console output, from Josef Templ's Ofront |
| `Out.Mod`, `In.Mod`, `Files.Mod`, `Reals.Mod`, `Strings.Mod`, `Math.Mod`, `MathL.Mod`, `Oberon.Mod` | Standard I/O, utility, math, and system modules used by runtime components |
| `terminal/` | `crt` for console games; `LineEditor` for line editing; `termios` and `UnixTermios` for Unix terminal settings |
| `misc/` | Other libraries, including `Listen`, `MersenneTwister` and multidimensional arrays |
| `QRCode.Mod` | Native QR Code Model 2 byte-mode encoding |

`make` at the repository root builds these into `libvoc`. `Args`, `Console`
and `misc` are available in model 2. The Unix terminal modules are available
in both model 2 (`-O2`) and model C (`-OC`).
`QRCode` is also available in both models; see the [QR code guide](../../doc/QRCode.md).

See [console games with crt](../../doc/ConsoleGames.md) and
[MersenneTwister](../../doc/MersenneTwister.md) for usage and regression tests.

For individual shared modules, use `make modular-library`.
`make modular-runtime` builds just the runtime and terminal modules.

See the module headers for authorship and licence terms. The core runtime is
in [`src/runtime`](../runtime/), other library collections are in
[`src/ports`](../ports/readme.md), and programs using them are in
[`src/examples`](../examples/readme.md).
