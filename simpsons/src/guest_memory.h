#pragma once

#include "guest_endian.h"

#include <bit>
#include <cstdint>

#include <rex/platform.h>

namespace simpsons {

// Match REX_PHYS_HOST_OFFSET in the generated code. Windows reserves an
// extra page before the physical heaps; ordinary virtual addresses do not.
inline const uint8_t* GuestToHost(const uint8_t* base, uint32_t address) {
#if REX_PLATFORM_WIN32
  return base + address + (address >= 0xE0000000u ? 0x1000u : 0u);
#else
  return base + address;
#endif
}

inline uint8_t* GuestToHost(uint8_t* base, uint32_t address) {
  return const_cast<uint8_t*>(GuestToHost(static_cast<const uint8_t*>(base), address));
}

inline uint32_t LoadGuestU32(const uint8_t* base, uint32_t address) {
  return guest_memory::LoadBE32(GuestToHost(base, address));
}

inline uint16_t LoadGuestU16(const uint8_t* base, uint32_t address) {
  return guest_memory::LoadBE16(GuestToHost(base, address));
}

inline void StoreGuestU32(uint8_t* base, uint32_t address, uint32_t value) {
  guest_memory::StoreBE32(GuestToHost(base, address), value);
}

inline float LoadGuestFloat(const uint8_t* base, uint32_t address) {
  return std::bit_cast<float>(LoadGuestU32(base, address));
}

inline void StoreGuestFloat(uint8_t* base, uint32_t address, float value) {
  StoreGuestU32(base, address, std::bit_cast<uint32_t>(value));
}

}  // namespace simpsons
