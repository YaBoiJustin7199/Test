#pragma once

namespace wiiu {

// Compile-time check that the WUT target is identified as PPC/Wii U by ReXGlue.
bool RunRuntimePlatformProbe() noexcept;

}  // namespace wiiu
