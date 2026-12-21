# Wii U port status

**State:** bootstrap only; not playable.

## Verified in repository inspection

- The project already contains the static recompilation project and generated C++ under `simpsons/generated/default/`.
- `simpsons/simpsons_manifest.toml` identifies the Xbox 360 executable as `../extracted/default.xex` (not an XBE) and generated output as `generated/default`.
- `simpsons/CMakeLists.txt` sets up a ReXGlue runtime target and currently has Android, Windows, and other-host build paths; it has no Wii U target.
- The source tree describes the game as playable on its existing desktop platforms and an Android preview. That is not evidence of Wii U compatibility.

## Implemented in this branch

- A minimal WUT process lifecycle probe and Makefile, isolated in `wiiu/`.
- No XEX, XISO, game data, keys, or firmware are present in this scaffold.

## Not yet verified

- The WUT target has not been built here or run on Wii U hardware/emulator.
- No recompiled game object is linked into the RPX.
- No Xbox kernel/XAM shim, GPU command processor, GX2 renderer, audio, input, storage, save, or title boot path exists for Wii U.

## Next slices

1. Build the shell with the user's devkitPro/WUT environment and record the compiler/toolchain version and result.
2. Add a tiny platform-neutral translated-code fixture and test it under devkitPPC (no game functions or data); inventory PPC/EABI, vector, endian, pointer-width, and compiler-intrinsic incompatibilities.
3. Build the smallest ReXGlue-independent guest memory/context and function-dispatch stub that can be tested without game content.
4. Only after the CPU/context slice is sound, scope Wii U OS/HLE, filesystem, GX2, AX, and VPAD/KPAD adapters independently.
5. Use privately held game content only for later local integration tests; never commit or upload it.
