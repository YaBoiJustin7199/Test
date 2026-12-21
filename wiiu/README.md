# Wii U port bootstrap

This directory starts a **homebrew shell**, not a playable port. It is for the Wii U build target and future platform adapters; it does not include or link The Simpsons Game's executable or assets.

## First check: build and launch the shell

Install devkitPro and its Wii U development packages (`wiiu-dev`, which includes WUT), then from the repository root:

```sh
make -C wiiu
```

The WUT Make rules should produce a Wii U RPX under `wiiu/build/`. Launch it only through your normal homebrew setup. The current program initializes WUT's process lifecycle and yields until the application is asked to exit. It has no game renderer, sound, input mapping, or Xbox runtime yet. This source has not been built in this environment; confirm the exact toolchain/build result before treating the shell as validated.

## Port boundaries

- Keep game dumps and extracted game content off GitHub. The long-term runtime should read user-provided files from local Wii U storage; this bootstrap does not load any.
- Do not add a Wii U target by blindly linking the existing desktop/Android ReXGlue runtime. Its dependencies and graphics/window/audio/input backends are not Wii U backends.
- The intended path is to port the existing ahead-of-time translated game code where viable, then implement/port a target runtime and graphics/audio/input backends against WUT and Wii U services. See [`../docs/wiiu-port-assessment.md`](../docs/wiiu-port-assessment.md) for evidence, architecture, phases, and blockers.

## Planned source layout

```text
wiiu/
  Makefile             WUT / devkitPPC homebrew build entry
  src/main.cpp         minimal WUT lifecycle probe; no game code
  runtime/             future Wii U platform and Xbox HLE adapters
  graphics/            future Xenos command/shader translation to GX2
  audio/               future Xbox audio/XMA to Wii U AX adapter
  input/               future XInput to VPAD/KPAD mapping
  assets/              future local-only content lookup; never commit game files
  STATUS.md            verified work, blockers, and next slice
```

Directories are introduced as implementation work proceeds; this list does not claim those systems exist yet.

## Status

The only current Wii U implementation is the process-lifecycle probe. No title is loaded, no game-specific code is linked, and a build or on-device test has not been verified. See [`STATUS.md`](STATUS.md).
