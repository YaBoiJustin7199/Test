# The Simpsons Game — Wii U port assessment

**Scope:** the Xbox 360 game literally titled *The Simpsons Game* (2007), as represented by this repository's existing static recompilation project. This assessment uses repository source, project metadata, and public Wii U toolchain documentation only. No game dump or extracted content was inspected or added.

## Bottom line

This is a major runtime/platform port, not a drop-in build target. The repo already contains a substantial Xbox 360 static recompilation, generated guest C++, hand-written hooks, and a ReXGlue/Xenia-derived runtime for desktop and Android. A Wii U port still needs a devkitPPC/WUT build path, a Wii U-compatible runtime/HLE boundary, an Xenos-to-GX2 renderer, and Wii U audio/input/storage adapters. None of the game-running Wii U systems exist yet.

The Wii U and Xbox 360 both have PowerPC lineage, but that alone does **not** make the Xbox 360 executable run natively on Wii U. This project translates guest CPU code into C++ and emulates its expected guest environment; it is not simply relinking a PPC executable. Wii U homebrew is a 32-bit devkitPPC/WUT target, while the repo's existing targets are x86-64 and ARM64. The generated C++ and runtime still need to be proven on that toolchain and within the console's limits.

## What is already in the repo

- The root README describes a working desktop recompilation and an Android ARM64 preview; it states game content is not shipped.
- `simpsons/simpsons_manifest.toml` names `../extracted/default.xex` and `../extracted` as the XEX entrypoint/game root. Xbox 360 uses **XEX**, not the original Xbox's XBE format.
- `simpsons/generated/default/` contains 90 `simpsons_recomp.N.cpp` units (`.0`–`.89`) plus generated initialization/register sources. `simpsons/CMakeLists.txt` describes the project as about 82,000 recompiled functions.
- Handwritten patches/platform hooks are under `simpsons/src/`; the game target is wired through `rexglue_setup_target(simpsons)`.
- `tools/rexglue-sdk/` supplies the current runtime; it has no Wii U host target or GX2/AX/VPAD/KPAD backends.
- The vendored `tools/XenonRecomp/README.md` documents x86 intrinsic assumptions. ReXGlue has ARM64 builds, but neither establishes Wii U/PPC-EABI support.

## Work added in this branch

- `wiiu/` has a WUT process shell and OSScreen log console. It prints results for two content-free checks: ReXGlue target identification as Wii U/PPC plus 32-bit pointer width, and known big-endian 16/32-bit memory load/store patterns including an unaligned 32-bit address.
- ReXGlue's platform header now recognizes WUT's `__wiiu__`/`__WIIU__` target macros. This only identifies the platform; it does not implement OS services.
- `simpsons/src/guest_endian.h` adds bytewise big-endian 16/32-bit helpers. `simpsons/src/guest_memory.h` now uses them instead of unconditional `std::byteswap` for the handwritten guest-memory adapter.
- The shell/probes are not built or run in this environment. They do not include `PPCContext`, link translated game functions, load a title, or contain game content.

## Confirmed ReXGlue blockers still open

1. **Target services:** the platform identity macro is now present, but no Wii U implementation exists for ReXGlue's threading, memory, filesystem, synchronization, timers, notifications, audio, or graphics host services. Do not disguise Wii U as Linux.
2. **FPSCR:** `tools/rexglue-sdk/include/rex/platform/fpscr.h` implements only x86-64 and AArch64 and emits `#error "Missing implementation for FPSCR."` on other architectures. Wii U needs tested PPC floating-point control behavior.
3. **Vector helpers:** `tools/rexglue-sdk/include/rex/ppc/intrinsics.h` contains x86 SIMD interfaces and explicit `#error` paths for vector shift functions outside x86-64/ARM64. These need correct PPC or portable implementations verified against instruction tests; compiling them away is unsafe.
4. **Endianness:** `tools/rexglue-sdk/include/rex/ppc/function.h` uses unconditional `__builtin_bswap32` for guest stack arguments. The new helper fixes only the handwritten memory adapter, not every runtime/generated access. Audit all paths on a big-endian Wii U target.
5. **32-bit ABI:** audit function dispatch, 32-bit guest addresses, host pointers, alignments, generated-unit/link limits, toolchain C++ support, and memory usage. None has been validated with devkitPPC.
6. **Graphics:** current renderers are Vulkan/Direct3D; Wii U homebrew provides GX2. A backend must translate Xenos/D3D-style guest draw/state/resource/shader behavior, memory layout/cache rules, textures, render targets, resolves, sync, and presentation. A GX2 triangle test is not evidence that the game's command stream works.

The new endian code is one small boundary, not proof of full guest-memory correctness. The next gates are an actual WUT build/run, followed by a tiny synthetic PPC context/function fixture. Do not compile the 90 generated units until those pass.

## Remaining implementation order

1. Build the RPX with devkitPro/WUT; record compiler/tool versions and visible probe results.
2. Implement Wii U PPC FPSCR behavior and replace unsupported vector helpers with tested semantics.
3. Make guest memory/stack conversions host-endian-aware throughout ReXGlue and audit pointer/address assumptions.
4. Compile and run a synthetic PPC context/function fixture using the actual PPC-EABI compiler.
5. Port runtime host services; separately prototype GX2 rendering, AX/sndcore2 audio, VPAD/KPAD input, and Wii U filesystem/save integration.
6. Integrate privately held local game data only after no-content boot and subsystem tests; never commit or upload the content.

## Feasibility and risk

| Area | Current state | Main unknown / work |
|---|---|---|
| Translation output | 90 generated C++ units checked in | PPC-EABI compile, vector/intrinsic semantics, 32-bit assumptions, link/runtime size |
| CPU/runtime | Desktop/Android ReXGlue paths exist | Wii U OS/HLE and host services, FPSCR, vector functions, memory/thread limits |
| Graphics | Existing host backends use Vulkan/D3D | Full GX2 backend and Xenos shader/command translation |
| Audio | Host audio support exists | AX/sndcore2 adaptation and XMA integration |
| Input | Desktop/Android input paths exist | VPAD/KPAD mapping and controller lifecycle |
| Content | Repo says it ships no game data | User-local content root and filesystem integration; no content packaging |
| Performance | No Wii U measurements | CPU/GPU/VRAM budget and full-game streaming behavior |

A successful shell RPX proves only homebrew startup, target identification, and the small ABI/data probe. No playability or schedule estimate is justified until the PPC-EABI fixture and GX2 prototype are measured.

## Content and publication boundary

This branch adds source-only code and documentation; it contains no XEX/XISO, extracted game files, keys, firmware, or converted assets. Keep game files off GitHub and use any later title integration only with user-local files. The repository is public and already contains generated translated code derived from the game executable; that is a separate rights/takedown consideration. This is engineering work, not legal advice or clearance.

## Technical references

- Existing project README and target description: [`../README.md`](../README.md)
- Game manifest/XEX metadata: [`../simpsons/simpsons_manifest.toml`](../simpsons/simpsons_manifest.toml)
- Existing game target wiring: [`../simpsons/CMakeLists.txt`](../simpsons/CMakeLists.txt)
- ReXGlue platform selection: [`../tools/rexglue-sdk/include/rex/platform.h`](../tools/rexglue-sdk/include/rex/platform.h)
- ReXGlue FPSCR implementation: [`../tools/rexglue-sdk/include/rex/platform/fpscr.h`](../tools/rexglue-sdk/include/rex/platform/fpscr.h)
- ReXGlue PPC context/argument/SIMD code: [`../tools/rexglue-sdk/include/rex/ppc/context.h`](../tools/rexglue-sdk/include/rex/ppc/context.h), [`../tools/rexglue-sdk/include/rex/ppc/function.h`](../tools/rexglue-sdk/include/rex/ppc/function.h), [`../tools/rexglue-sdk/include/rex/ppc/intrinsics.h`](../tools/rexglue-sdk/include/rex/ppc/intrinsics.h)
- WUT toolchain (recommends `wiiu-dev` and `wiiu-examples`): https://github.com/devkitPro/wut
- WUT GX2 declarations: https://github.com/devkitPro/wut/tree/master/include/gx2
- WUT VPAD input API: https://wut.devkitpro.org/group__vpad__input.html
- WUT examples: https://github.com/devkitPro/wiiu-examples
