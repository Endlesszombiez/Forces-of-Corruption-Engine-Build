#include "game/foundation/formation_member_count.hpp"
#include <bit>
#include <cstring>

namespace foundation {
std::int64_t Formation_Member_Count(const void* self) noexcept {
    const auto* bytes = static_cast<const std::uint8_t*>(self);
    std::uint64_t first, last;
    std::memcpy(&last, bytes + 0x18, sizeof(last));
    std::memcpy(&first, bytes + 0x10, sizeof(first));
    // Match SUB64 wrap and arithmetic SAR3, including reversed/partial spans.
    return std::bit_cast<std::int64_t>(last - first) >> 3;
}

void* Formation_Member_At(const void* self, std::int32_t index) noexcept {
    std::uint64_t first;
    std::memcpy(&first, static_cast<const std::uint8_t*>(self) + 0x10, sizeof(first));
    const auto offset = static_cast<std::uint64_t>(static_cast<std::int64_t>(index)) * 8;
    void* value;
    std::memcpy(&value, reinterpret_cast<const void*>(first + offset), sizeof(value));
    return value;
}
}
