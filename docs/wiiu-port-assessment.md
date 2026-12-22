# The Simpsons Game — Wii U port assessment

**Scope:** the Xbox 360 game literally titled *The Simpsons Game* (2007), as represented by this repository's existing static recompilation project. This assessment uses repository source, project metadata, and public Wii U toolchain documentation only. No game dump or extracted content was inspected or added.

## Bottom line

A Wii U homebrew port is technically plausible as a major runtime/platform port, but this is not a drop-in build target. The repo is already a substantial Xbox 360 static recompilation with generated guest code, hand-written game hooks, and a ReXGlue/Xenia-derived runtime. It targets desktop and Android. A successful Wii U port needs at least: a devkitPPC/WUT build of the generated C++, a Wii U-compatible runtime and OS/HLE boundary, Xenos-to-GX2 graphics work, and audio/input/storage adapters. None of those game-running Wii U pieces are present yet.

The Wii U and Xbox 360 both have PowerPC lineage, but that alone does **not** make the Xbox 360 executable run natively on Wii U. This project translates guest CPU code into C++ and emulates its expected guest environment; it is not simply relinking a PPC executable. The Wii U target is 32-bit devkitPPC/WUT homebrew, while the existing target configurations are x86-64 and ARM64. The generated C++ and runtime need to be proven on the Wii U toolchain and hardware constraints before estimating performance.

## What the repo already has

- The root README describes a working desktop static recompilation and an Android ARM64 development preview, and explicitly says game content is not shipped.
- `simpsons/simpsons_manifest.toml` names `../extracted/default.xex` as the Xbox 360 entrypoint and `../extracted` as its game root. Xbox 360 uses **XEX** here, not the original Xbox's XBE format.
- `simpsons/generated/default/` has 90 generated `simpsons_recomp.N.cpp` translation units (`.0` through `.89`), plus generated initialization/register sources. The checked-in file inventory indicates a large translation output; `simpsons/CMakeLists.txt` itself describes the project as about 82,000 recompiled functions.
- Hand-written patches and platform/game hooks live under `simpsons/src/`; game setup is in `simpsons/CMakeLists.txt` and calls `rexglue_setup_target(simpsons)`.
- `tools/rexglue-sdk/` supplies the current ReXGlue runtime. Its README describes ahead-of-time PowerPC-to-C++ translation and Xenia-derived foundations. Existing runtime/build configuration covers desktop and Android targets, not Wii U.
- The vendored `tools/XenonRecomp/README.md` documents x86 intrinsics and says that recompiler path currently supports x86 platforms only. The repo's newer ReXGlue integration has ARM64 builds, but neither document shows an existing Wii U/PPC-EABI target. Treat porting generated code as an explicit compatibility workstream, not an assumed success.
- `simpsons/CMakeLists.txt` conditionally adds an Android JNI library and has Windows/Linux host setup. There is no WUT/devkitPPC target, GX2 renderer, Wii U AX audio backend, or VPAD/KPAD adapter in the current project.

## Progress in this branch

- `wiiu/` now has a WUT process shell with an OSScreen log console. The Makefile targets an RPX, but the build has not been run here.
- Added `simpsons/src/guest_endian.h`: bytewise big-endian 16/32-bit load/store helpers that are independent of the host's byte order. `simpsons/src/guest_memory.h` now delegates to them instead of unconditionally calling `std::byteswap` for guest memory accesses.
- Added a no-content Wii U probe that exercises the shared helpers with known 16/32-bit values and an unaligned 32-bit address, and reports PASS/FAIL on screen. It does not include a PPC context, generated game function, or game data. This test is written but has not been built or run on a Wii U target.

## Confirmed ReXGlue port blockers

The source-level audit found concrete compile/semantic gaps; this is not merely an absence of a Makefile:

1. `tools/rexglue-sdk/include/rex/platform.h` has no Wii U OS selection and ends with `#error Unsupported target OS.` for the WUT target. Add an explicit Wii U platform identity and then resolve the services it exposes; do not disguise it as Linux.
2. `tools/rexglue-sdk/include/rex/platform/fpscr.h` implements only x86-64 and AArch64 FP control and emits `#error "Missing implementation for FPSCR."` for other architectures. PPC/Wii U needs a tested mapping for guest rounding/flush behavior to the target FPU.
3. `tools/rexglue-sdk/include/rex/ppc/intrinsics.h` includes x86 SIMD interfaces and contains explicit architecture `#error` branches for vector shift helpers outside x86-64/ARM64. Those functions need a correct PPC or portable implementation, verified against instruction tests; merely compiling them away is unsafe.
4. `tools/rexglue-sdk/include/rex/ppc/function.h` manually uses `__builtin_bswap32` for guest stack arguments. That assumption needs an endian-aware audit on a big-endian PPC host. The new project-level endian helper fixes only the handwritten `simpsons/src/guest_memory.h` adapter, not every ReXGlue/generated-code access.
5. The 32-bit target must still be audited for 64-bit host pointer assumptions, address dispatch, generated C++ size/link limits, toolchain C++ library support, and memory budget. None has been tested on devkitPPC.

These findings make the first WUT compile/test of the shell and the PPC-EABI guest-context fixture the right next gates. They do **not** imply that the full runtime is close to building.

## Required work, in order

### 1. Build and run the shell probe

Build the RPX with WUT/devkitPPC, test process startup and clean exit, and record actual tool versions plus the visible guest endian probe result. Add CI only after a reproducible builder exists. Do not treat a Makefile or a successful host-side configure as a platform validation.

### 2. Make the CPU/ABI layer target-aware

- Add a real Wii U platform selection in ReXGlue, not an alias to another OS.
- Implement PPC FPSCR support and replace unsupported vector helpers only with semantics verified against the existing PPC instruction tests.
- Audit byte order across all guest memory and stack argument paths. The shared bytewise helper is the first seam, not proof of complete big-endian support.
- Compile a small synthetic guest context/function fixture with the actual PPC-EABI compiler. Check register layout, function calls, indirect dispatch, stack alignment, 32-bit guest address math, and host pointers before building any generated game unit.
- Verify vector lane order and big-endian memory behavior with explicit expected-byte tests on target. Test unaligned access where guest code permits it.
- Start with tiny generated-like test functions, not the 90 large generated units. Preserve checked-in generated files and do not regenerate without user-provided local input.

### 3. Port the runtime and guest OS contract

The existing runtime's Xbox kernel/XAM emulation is distinct from the host platform layer. A Wii U build must map platform services to WUT/Cafe APIs and keep emulated Xbox behavior correct. Audit thread scheduling, virtual memory, file I/O, synchronization, timers, notifications, audio workers, and graphics submission. Reuse tested platform-neutral code only after separating it from SDL, Vulkan/D3D, desktop filesystem, and Android JNI code.

### 4. Graphics is a separate, high-risk subsystem

The Xbox 360 Xenos/D3D-style guest command path is not GX2. Existing ReXGlue has Vulkan and Direct3D paths; Wii U homebrew exposes GX2. Implementing a backend means translating guest draw/state/resource/shader behavior to GX2, including GPU memory layout/cache rules, shaders, textures, render targets, resolves, synchronization, and frame presentation. A GX2 triangle/sample is an early independent milestone; it is not evidence that the game's command stream works. Shader conversion and timing/VRAM limits remain unknown until a real prototype is measured.

### 5. Audio, input, storage, and integration

- Audio: connect current Xbox audio/XMA behavior to Wii U AX/sndcore2 output and test mixing, timing, and lifetime. WUT exposes Wii U APIs but does not supply XMA game decoding policy.
- Input: translate the current XInput-oriented guest controls to VPAD (GamePad) and KPAD/WPAD (supported controllers), including player assignment and rumble where applicable.
- Storage: implement a user-local content root and save path using Wii U filesystem services. No title data should be added to the repo or release.
- Integration order: load a synthetic guest/context test, run translated code with a stubbed import, boot to a no-content diagnostic state, then private local title testing; introduce graphics/audio/input one at a time.

## Risk and feasibility

| Area | Current state | Main unknown / work |
|---|---|---|
| Translation output | 90 generated C++ units already checked in | PPC-EABI compile, intrinsic support, 32-bit assumptions, linker/runtime scale |
| CPU/runtime | ReXGlue works on listed desktop/Android platforms | Wii U platform/FPSCR/vector support, Xbox HLE and host services, thread/memory constraints |
| Graphics | Existing host renderers are Vulkan/D3D; progress is documented for desktop/Android | Entire GX2 backend and guest GPU/shader translation |
| Audio | ReXGlue has host audio support | AX/sndcore2 adaptation and XMA integration |
| Input | Existing project supports desktop/Android inputs | VPAD/KPAD mapping and service lifecycle |
| Content | Repo says it does not ship game data; manifest points to local extracted root | Private local installation and filesystem integration; no content packaging |
| Performance | No Wii U measurements | CPU/GPU/VRAM budget and full-game streaming behavior |

The broadest risk is graphics/runtime, not finding a Wii U compiler. A successful shell RPX proves only the homebrew target and the small ABI probe. No one should promise playability or a time estimate until the PPC-EABI fixture and GX2 prototype are measured.

## Content and publication boundary

This branch adds source-only code and documentation; it contains no XEX/XISO, extracted game files, keys, firmware, or converted assets. Keep game files off GitHub and perform any later integration with content stored locally by the user. The repository is public and already includes generated translated code derived from the game executable; that is a separate rights/takedown consideration, and this engineering assessment is not legal advice or a clearance determination.

## Technical references

- Existing project README and target description: [`../README.md`](../README.md)
- The game's manifest and XEX entrypoint metadata: [`../simpsons/simpsons_manifest.toml`](../simpsons/simpsons_manifest.toml)
- Existing target wiring: [`../simpsons/CMakeLists.txt`](../simpsons/CMakeLists.txt)
- ReXGlue platform selection: [`../tools/rexglue-sdk/include/rex/platform.h`](../tools/rexglue-sdk/include/rex/platform.h)
- ReXGlue FPSCR platform handlers: [`../tools/rexglue-sdk/include/rex/platform/fpscr.h`](../tools/rexglue-sdk/include/rex/platform/fpscr.h)
- ReXGlue PPC context, stack argument wrapper, and vector intrinsics: [`../tools/rexglue-sdk/include/rex/ppc/context.h`](../tools/rexglue-sdk/include/rex/ppc/context.h), [`../tools/rexglue-sdk/include/rex/ppc/function.h`](../tools/rexglue-sdk/include/rex/ppc/function.h), [`../tools/rexglue-sdk/include/rex/ppc/intrinsics.h`](../tools/rexglue-sdk/include/rex/ppc/intrinsics.h)
- Shared guest endian helpers and Wii U probe: [`../simpsons/src/guest_endian.h`](../simpsons/src/guest_endian.h), [`../wiiu/src/guest_memory_probe.cpp`](../wiiu/src/guest_memory_probe.cpp)
- devkitPro WUT (Wii U RPX/RPL toolchain; recommends `wiiu-dev` and `wiiu-examples`): https://github.com/devkitPro/wut
- WUT GX2 declarations and surface model: https://github.com/devkitPro/wut/tree/master/include/gx2
- WUT VPAD input API documentation: https://wut.devkitpro.org/group__vpad__input.html
- WUT example projects: https://github.com/devkitPro/wiiu-examples
- Xbox 360 XEX format background/reference: https://github.com/xenia-project/xenia
