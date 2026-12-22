# Wii U port bootstrap

This directory starts a **homebrew shell**, not a playable port. It is for the Wii U build target and future platform adapters; it does not include or link The Simpsons Game's executable or assets.

## First check: build and launch the shell

Install devkitPro and its Wii U development packages (`wiiu-dev`, which includes WUT), then from the repository root:

```sh
make -C wiiu
```

The WUT Make rules should produce a Wii U RPX under `wiiu/build/`. Launch it only through your normal homebrew setup. The OSScreen log console reports the result of a game-independent guest-memory probe: known big-endian 16/32-bit loads and stores, including an unaligned 32-bit address. It exercises the shared `simpsons/src/guest_endian.h` routines. This is a small ABI/data-representation check, not translated game execution. The shell and probe have not been built in this environment; confirm the exact toolchain/build result before treating them as validated.

## Port boundaries

- Keep game dumps and extracted game content off GitHub. The long-term runtime should read user-provided files from local Wii U storage; this bootstrap does not load any.
- Do not add a Wii U target by blindly linking the existing desktop/Android ReXGlue runtime. Its dependencies and graphics/window/audio/input backends are not Wii U backends, and the existing PPC context/runtime headers have target-specific gaps.
- The intended path is to port the existing ahead-of-time translated game code where viable, then implement/port a target runtime and graphics/audio/input backends against WUT and Wii U services. See [`../docs/wiiu-port-assessment.md`](../docs/wiiu-port-assessment.md) for evidence, architecture, phases, and blockers.

## Planned source layout

```text
wiiu/
  Makefile             WUT / devkitPPC homebrew build entry
  src/main.cpp         WUT lifecycle and visible probe result; no game code
  src/guest_memory_probe.cpp  game-independent guest BE load/store checks
  runtime/             future Wii U platform and Xbox HLE adapters
  graphics/            future Xenos command/shader translation to GX2
  audio/               future Xbox audio/XMA to Wii U AX adapter
  input/               future XInput to VPAD/KPAD mapping
  assets/              future local-only content lookup; never commit game files
  STATUS.md            verified work, blockers, and next slice
```

Directories are introduced as implementation work proceeds; this list does not claim those systems exist yet.

## Status

The current code contains a WUT process shell and a guest-memory probe, but neither has been built or run on a Wii U target here. No title is loaded and no game-specific code is linked. See [`STATUS.md`](STATUS.md).
