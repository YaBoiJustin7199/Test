#include "guest_memory_probe.h"

#include <array>
#include <cstdint>

#include <guest_endian.h>

namespace wiiu {

bool RunGuestMemoryProbe() noexcept {
  std::array<uint8_t, 8> bytes{};

  // Unaligned guest addresses are valid byte sequences; do not assume the
  // Wii U host's native byte order or permit a host-endian reinterpret cast.
  bytes[1] = 0x12;
  bytes[2] = 0x34;
  bytes[3] = 0x56;
  bytes[4] = 0x78;
  if (simpsons::guest_memory::LoadBE32(bytes.data() + 1) != 0x12345678u) return false;

  simpsons::guest_memory::StoreBE32(bytes.data() + 1, 0x89ABCDEFu);
  if (bytes[1] != 0x89 || bytes[2] != 0xAB || bytes[3] != 0xCD || bytes[4] != 0xEF) {
    return false;
  }
  if (simpsons::guest_memory::LoadBE32(bytes.data() + 1) != 0x89ABCDEFu) return false;

  simpsons::guest_memory::StoreBE16(bytes.data() + 5, 0xA1B2u);
  return bytes[5] == 0xA1 && bytes[6] == 0xB2 &&
         simpsons::guest_memory::LoadBE16(bytes.data() + 5) == 0xA1B2u;
}

}  // namespace wiiu
