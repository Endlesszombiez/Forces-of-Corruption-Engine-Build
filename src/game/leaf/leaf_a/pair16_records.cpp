// Helpers for arrays of 16-byte records. Original names unknown.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

namespace {

// Record of a 16-byte array: a 64-bit key at +0 and a pointer value at +8.
struct Pair16 {
    std::uint64_t Key;  // +0x00
    void* Value;        // +0x08
};
static_assert(sizeof(Pair16) == 0x10);
static_assert(offsetof(Pair16, Value) == 0x08);

// Owner holding such an array as a begin/end pair. Original class unknown.
struct Pair16Owner {
    std::uint8_t Pad0[0xf0];
    Pair16* Begin;  // +0xf0
    Pair16* End;    // +0xf8
};
static_assert(offsetof(Pair16Owner, Begin) == 0xf0);
static_assert(offsetof(Pair16Owner, End) == 0xf8);

}  // namespace

// Value of element `index`, or null when the index is negative or past the end.
// The count is compared as a 32-bit signed value, as in the original.
void* leaf::Pair16_Value_At(void* owner_object, std::int32_t index) {
    auto* owner = static_cast<Pair16Owner*>(owner_object);
    const auto count = static_cast<std::int32_t>(owner->End - owner->Begin);
    if (index < 0 || index >= count) return nullptr;
    return owner->Begin[index].Value;
}
REIMPL_REPLACE(0x14012d6f0, leaf::Pair16_Value_At);

// Address of element `index` in an array of 16-byte elements, with the index
// sign-extended. No bounds check.
void* Element16_At(void* base, std::int32_t index) {
    // Unsigned address addition preserves the original wraparound without forming
    // an out-of-bounds C++ array pointer during unchecked index calculation.
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(base) +
        static_cast<std::uint64_t>(static_cast<std::int64_t>(index) * 16));
}
REIMPL_REPLACE(0x1401fe0d0, Element16_At);
