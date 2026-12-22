#include "runtime_platform_probe.h"

#include <cstdint>

#include <rex/platform.h>

#if !REX_PLATFORM_WIIU
#error "WUT build must be identified as REX_PLATFORM_WIIU"
#endif

#if !REX_ARCH_PPC
#error "WUT build must be identified as REX_ARCH_PPC"
#endif

static_assert(sizeof(void*) == sizeof(uint32_t), "Wii U target must use 32-bit pointers");

namespace wiiu {

bool RunRuntimePlatformProbe() noexcept { return true; }

}  // namespace wiiu
