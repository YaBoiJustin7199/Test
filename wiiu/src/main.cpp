// Copyright (C) 2026 The Simpsons Game Recomp contributors.
// Licensed under the GNU GPL v3.0; see the repository LICENSE.
//
// Minimal WUT shell plus game-independent ABI/platform smoke tests. This
// deliberately does not link the recompiled game or load game data.

#include <coreinit/thread.h>
#include <whb/log.h>
#include <whb/log_console.h>
#include <whb/proc.h>

#include "guest_memory_probe.h"
#include "runtime_platform_probe.h"

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;

  WHBProcInit();
  const bool console_ready = WHBLogConsoleInit();
  const bool platform_passed = wiiu::RunRuntimePlatformProbe();
  const bool endian_passed = wiiu::RunGuestMemoryProbe();

  if (console_ready) {
    WHBLogPrintf("The Simpsons Game Wii U port probes");
    WHBLogPrintf("ReXGlue Wii U/PPC target: %s", platform_passed ? "PASS" : "FAIL");
    WHBLogPrintf("Guest big-endian memory: %s", endian_passed ? "PASS" : "FAIL");
    while (WHBProcIsRunning()) {
      WHBLogConsoleDraw();
      OSYieldThread();
    }
    WHBLogConsoleFree();
  } else {
    while (WHBProcIsRunning()) OSYieldThread();
  }

  WHBProcShutdown();
  return platform_passed && endian_passed ? 0 : 1;
}
