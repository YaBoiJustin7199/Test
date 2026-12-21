// Copyright (C) 2026 The Simpsons Game Recomp contributors.
// Licensed under the GNU GPL v3.0; see the repository LICENSE.
//
// Minimal WUT process-lifecycle probe. This deliberately does not link the
// recompiled game or include game data. It is the first target-side build
// check before attempting to port the much larger ReXGlue runtime.

#include <coreinit/thread.h>
#include <whb/proc.h>

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;

  WHBProcInit();
  while (WHBProcIsRunning()) {
    OSYieldThread();
  }
  WHBProcShutdown();
  return 0;
}
