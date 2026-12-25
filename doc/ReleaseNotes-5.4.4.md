# Vishap Oberon 5.4.4

Vishap Oberon compiles Oberon-2 programs through a C backend and supplies
libraries and tools for conventional operating systems. Version 5.4.4 adds
native QR code encoding.

## QRCode

- The new `QRCode` library encodes text and binary payloads as QR Code Model 2
  symbols using Oberon implementations of framing, error correction, placement
  and masking.
- All 40 versions, four error-correction levels and eight masks are supported.
  The ordinary interface chooses the smallest fitting version and automatically
  selects a mask; the advanced interface also accepts fixed versions and masks.
- Explicit byte counts preserve embedded zeroes. Text inputs use zero
  termination. Invalid parameters and excessive payloads return `NIL`.
- Symbols expose read-only size, version, level and mask fields, with a
  format-independent module-color query for terminal, image and UI rendering.
- Both conventional type models include the encoder. The shared-module profile
  includes `libvoc-QRCode-O2.so`, and the Windows build manifest includes the
  encoder in both type models.

See the [QR code guide](QRCode.md) for the interface, rendering requirements,
tests and MIT-licensed Project Nayuki provenance.

## Build and portability fixes

- GCC and Clang use quote-only include paths; TCC retains its supported include
  flags. This keeps generated binding headers separate from system headers.
- File-set serialization uses explicit little-endian bytes.
- Darwin library rewriting reserves Mach-O header space. Unsupported ELF
  modular targets are rejected on Darwin, and terminal confidence tests account
  for its pending-input behavior.

## Validation

The standalone QR regression covers every version and correction level against
independently generated reference matrices, as well as binary payloads, capacity
boundaries and invalid parameters. The optional interoperability suite compares
complete matrices and scans nonempty symbols in two orientations.

On x86-64 Linux, a clean GCC compiler/library build and the full confidence
suite pass. QR tests pass 3994 checks in each type model with conventional and
shared libraries; Clang sanitizer builds also pass. Independent matrix and
scanner checks pass for text, contact URIs and maximum-size binary payloads.
Native Windows, BSD and polpo validation remain pending.
