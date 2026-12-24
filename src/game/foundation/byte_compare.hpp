#pragma once
#include <cstddef>
#include <cstring>

namespace foundation {
static_assert(sizeof(std::size_t) == 8, "Original byte counts are 64-bit");

// Audited consumers inspect equality or sign, never an exact nonzero value.
// Original zero-count paths do not access either input pointer.
inline int Compare_Byte_Spans(const void* first, const void* second, std::size_t count) {
    if (count == 0) return 0;
    return std::memcmp(first, second, count);
}

// Original strchr uses only DL, includes the terminating NUL in the search,
// and returns a pointer with the same constness as this audited input.
inline const char* Find_Character(const char* text, int character) {
    return std::strchr(text, static_cast<int>(static_cast<unsigned char>(character)));
}
} // namespace foundation
