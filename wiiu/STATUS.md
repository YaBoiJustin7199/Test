# Wii U port status

**State:** bootstrap plus compile-time/platform and guest-memory probes; not playable.

## Verified in repository inspection

- The project already contains the static recompilation project and generated C++ under `simpsons/generated/default/`.
- `simpsons/simpsons_manifest.toml` identifies the Xbox 360 executable as `../extracted/default.xex` (not an XBE) and generated output as `generated/default`.
- `simpsons/CMakeLists.txt` sets up a ReXGlue runtime target and currently has Android, Windows, and other-host build paths; it has no Wii U target.
- Before this branch, `tools/rexglue-sdk/include/rex/platform.h` rejected unknown target OSes. This branch adds Wii U macro recognition for WUT's `__wiiu__`/`__WIIU__` defines and a WUT-side compile probe; the actual toolchain compile is still pending.
- `tools/rexglue-sdk/include/rex/platform/fpscr.h` only implements x86-64 and AArch64 floating-point control, then emits `#error` for other architectures.
- `tools/rexglue-sdk/include/rex/ppc/intrinsics.h` contains architecture-specific SIMD branches and explicit `#error` paths for vector shifts on targets other than x86-64 and ARM64. It is not Wii U/PPC-ready as-is.
- `tools/rexglue-sdk/include/rex/ppc/function.h` has raw `__builtin_bswap32` operations for PPC stack arguments; these need an endian-aware audit before a big-endian host port.

## Implemented in this branch

- WUT process lifecycle shell, Wii U Makefile, and visible OSScreen log console.
- ReXGlue now recognizes WUT Wii U platform macros. A compile probe requires both `REX_PLATFORM_WIIU` and `REX_ARCH_PPC`, plus 32-bit pointers.
- Shared, bytewise `simpsons::guest_memory::{Load,Store}BE{16,32}` primitives, independent of host byte order.
- The existing handwritten guest-memory adapter now uses those primitives instead of unconditional `std::byteswap` calls.
- A target-side probe checks known big-endian loads/stores and an unaligned 32-bit address, then reports PASS/FAIL in the console. This does not execute generated game functions.
- No XEX, XISO, game data, keys, or firmware are present in this scaffold.

## Not yet verified

- The WUT target and probes have not been built here or run on Wii U hardware/emulator.
- No `PPCContext`, translated game function, or ReXGlue runtime is linked into the RPX.
- ReXGlue's FPSCR handling, vector intrinsics, stack argument conversions, and Wii U OS services are not ported.
- No Xbox kernel/XAM shim, GPU command processor, GX2 renderer, audio, input, storage, save, or title boot path exists for Wii U.
- Host and target test results for the new endian helper are still needed; source review is not a substitute for running the test.

## Next slices

1. Build the shell with devkitPro/WUT, confirm the platform/memory probes pass, and record the toolchain version.
2. Implement Wii U PPC FPSCR behavior and replace unsupported x86/ARM-only vector helper paths with tested semantics.
3. Make stack/guest memory loads and stores host-endian-aware throughout ReXGlue, then audit 32-bit pointer/address assumptions.
4. Compile a tiny synthetic PPC context/function fixture with devkitPPC; do not pull in the 90 generated game translation units until this passes.
5. Scope Wii U OS/HLE, filesystem, GX2, AX, and VPAD/KPAD adapters independently.
6. Use privately held game content only for later local integration tests; never commit or upload it.
