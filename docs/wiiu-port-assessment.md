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
- The vendored `tools/XenonRecomp/README.md` documents x86 intrinsics and says that recompiler path currently supports x86 platforms only. The repo's newer ReXGlue integration has ARM64 builds, but neither document shows an existing 32-bit Wii U/PPC-EABI target. Treat porting generated code as an explicit compatibility workstream, not an assumed success.
- `simpsons/CMakeLists.txt` conditionally adds an Android JNI library and has Windows/Linux host setup. There is no WUT/devkitPPC target, GX2 renderer, Wii U AX audio backend, or VPAD/KPAD adapter in the current project.

## Initial bootstrap in this branch

`wiiu/` contains a tiny WUT process-lifecycle probe. It deliberately does not link game code or load content. It exists to establish a reproducible devkitPPC/WUT build target before pulling the very large recompiled target into a new ABI. The source is not yet built or hardware-tested in this environment; see [`../wiiu/STATUS.md`](../wiiu/STATUS.md).

WUT's own README recommends the devkitPro `wiiu-dev` package and points to `wiiu-examples`. WUT documents the RPX/RPL homebrew toolchain, and its API surface includes GX2, VPAD, and related Wii U interfaces. Those are platform facilities, not a ready-made Xbox 360 compatibility layer.

## Required work, in order

### 1. Build and test the shell

Build the RPX with WUT/devkitPPC, test process startup and clean exit on a Wii U development setup, and record actual tool versions/results. Add CI only after a reproducible builder exists. Do not treat a Makefile or a successful host-side configure as a platform validation.

### 2. Port the CPU translation boundary

- Compile a small standalone generated-code fixture with the actual PPC-EABI compiler before compiling the whole tree.
- Audit the generated C++ and runtime for x86/ARM intrinsics, compiler-specific behavior, C++ library dependencies, threading assumptions, and C++ standard requirements. Add portable helpers or a target-specific implementation only where semantics are tested.
- Verify guest big-endian memory helpers and vector lane ordering against the existing instruction tests. Distinguish guest endianness from the Wii U host ABI rather than assuming they cancel out.
- Audit guest 32-bit address arithmetic, host pointers, function dispatch, alignment, and memory footprint under a 32-bit process. ReXGlue/XenonRecomp's current host build support does not establish these properties for Wii U.
- Start with a deliberately tiny test fixture, not the 90 large generated units. Preserve the checked-in generated files and regenerate only from user-provided local input if/when needed.

### 3. Port the runtime and guest OS contract

The existing runtime's Xbox kernel/XAM emulation is distinct from the host platform layer. A Wii U build must map its platform services to WUT/Cafe APIs and keep emulated Xbox behavior correct. Audit thread scheduling, virtual memory, file I/O, synchronization, timers, notifications, audio workers, and graphics submission. Reuse tested platform-neutral code only after separating it from SDL, Vulkan/D3D, desktop filesystem, and Android JNI code.

### 4. Graphics is a separate, high-risk subsystem

The Xbox 360 Xenos/D3D-style guest command path is not GX2. Existing ReXGlue has Vulkan and Direct3D paths; Wii U homebrew exposes GX2. Implementing a backend means translating guest draw/state/resource/shader behavior to GX2, including GPU memory layout/cache rules, shaders, textures, render targets, resolves, synchronization, and frame presentation. A GX2 triangle/sample is an early independent milestone; it is not evidence that the game's command stream works. Shader conversion and timing/VRAM limits remain unknown until a real prototype is measured.

### 5. Audio, input, storage, and integration

- Audio: connect the current Xbox audio/XMA behavior to Wii U AX/sndcore2 output and test mixing, timing, and lifetime. WUT exposes Wii U APIs but does not supply XMA game decoding policy.
- Input: translate the current XInput-oriented guest controls to VPAD (GamePad) and KPAD/WPAD (supported controllers), including player assignment and rumble where applicable.
- Storage: implement a user-local content root and save path using Wii U filesystem services. No title data should be added to the repo or release.
- Integration order: load a synthetic guest/context test, run translated code with a stubbed import, boot to a no-content diagnostic state, then private local title testing; introduce graphics/audio/input one at a time.

## Risk and feasibility

| Area | Current state | Main unknown / work |
|---|---|---|
| Translation output | 90 generated C++ units already checked in | PPC-EABI compile, intrinsic support, 32-bit assumptions, linker/runtime scale |
| CPU/runtime | ReXGlue works on listed desktop/Android platforms | Wii U OS/HLE and host services, thread/memory constraints |
| Graphics | Existing host renderers are Vulkan/D3D; progress is documented for desktop/Android | Entire GX2 backend and guest GPU/shader translation |
| Audio | ReXGlue has host audio support | AX/sndcore2 adaptation and XMA integration |
| Input | Existing project supports desktop/Android inputs | VPAD/KPAD mapping and service lifecycle |
| Content | Repo says it does not ship game data; manifest points to local extracted root | Private local installation and filesystem integration; no content packaging |
| Performance | No Wii U measurements | CPU/GPU/VRAM budget and full-game streaming behavior |

The broadest risk is graphics/runtime, not finding a Wii U compiler. A first successful RPX would only prove the shell. No one should promise playability or a time estimate until the PPC-EABI fixture and GX2 prototype are measured.

## Content and publication boundary

This branch adds a source-only harness and documentation; it contains no XEX/XISO, extracted game files, keys, firmware, or converted assets. Keep game files off GitHub and perform any later integration with content stored locally by the user. The repository is public and already includes generated translated code derived from the game executable; that is a separate rights/takedown consideration, and this engineering assessment is not legal advice or a clearance determination.

## Technical references

- Existing project README and target description: [`../README.md`](../README.md)
- The game's manifest and XEX entrypoint metadata: [`../simpsons/simpsons_manifest.toml`](../simpsons/simpsons_manifest.toml)
- Existing target wiring: [`../simpsons/CMakeLists.txt`](../simpsons/CMakeLists.txt)
- ReXGlue runtime overview: [`../tools/rexglue-sdk/README.md`](../tools/rexglue-sdk/README.md)
- XenonRecomp instruction/output/runtime limitations: [`../tools/XenonRecomp/README.md`](../tools/XenonRecomp/README.md)
- devkitPro WUT (Wii U RPX/RPL toolchain; recommends `wiiu-dev` and `wiiu-examples`): https://github.com/devkitPro/wut
- WUT GX2 API declarations and surface model: https://github.com/devkitPro/wut/tree/master/include/gx2
- WUT VPAD input API documentation: https://wut.devkitpro.org/group__vpad__input.html
- WUT example projects: https://github.com/devkitPro/wiiu-examples
- Xbox 360 XEX format background/reference (Xenia-based public documentation): https://github.com/xenia-project/xenia
