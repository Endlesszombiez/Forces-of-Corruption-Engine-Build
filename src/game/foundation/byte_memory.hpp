#pragma once
#include <cstddef>
#include <cstring>

namespace foundation {
static_assert(sizeof(std::size_t) == 8, "Original byte counts are 64-bit");

// Original zero-count paths return destination without accessing either pointer.
// Overlapping ranges are supported; do not replace this with memcpy.
inline void* Move_Bytes(void* destination, const void* source, std::size_t count) {
    if (count == 0) return destination;
    return std::memmove(destination, source, count);
}

inline void* Fill_Bytes(void* destination, int value, std::size_t count) {
    if (count == 0) return destination;
    return std::memset(destination, static_cast<int>(static_cast<unsigned char>(value)), count);
}

// The audited caller consumes only equality with zero.
inline int Compare_Strings(const char* first, const char* second) {
    return std::strcmp(first, second);
}
} // namespace foundation
