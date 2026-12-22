#pragma once

#include <cstdint>

// The recompiled Xbox 360 guest uses big-endian memory. Keep these routines
// independent of host byte order and CPU intrinsics so they can be shared by
// host adapters and the Wii U portability probe.
namespace simpsons::guest_memory {

inline uint16_t LoadBE16(const uint8_t* bytes) noexcept {
  return (static_cast<uint16_t>(bytes[0]) << 8) |
         static_cast<uint16_t>(bytes[1]);
}

inline uint32_t LoadBE32(const uint8_t* bytes) noexcept {
  return (static_cast<uint32_t>(bytes[0]) << 24) |
         (static_cast<uint32_t>(bytes[1]) << 16) |
         (static_cast<uint32_t>(bytes[2]) << 8) |
         static_cast<uint32_t>(bytes[3]);
}

inline void StoreBE16(uint8_t* bytes, uint16_t value) noexcept {
  bytes[0] = static_cast<uint8_t>(value >> 8);
  bytes[1] = static_cast<uint8_t>(value);
}

inline void StoreBE32(uint8_t* bytes, uint32_t value) noexcept {
  bytes[0] = static_cast<uint8_t>(value >> 24);
  bytes[1] = static_cast<uint8_t>(value >> 16);
  bytes[2] = static_cast<uint8_t>(value >> 8);
  bytes[3] = static_cast<uint8_t>(value);
}

}  // namespace simpsons::guest_memory
