#pragma once
// Leaf routines in group leaf_j that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own layout.
// Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

// Pointer at Begin[index] of the 24-byte-strided slot `group` (group <= 0x76),
// or null when the index is not below that slot's count.
void* Slot_Pointer_At_Or_Null(void* self, std::int32_t group, std::uint32_t index);  // 0x14027b480

bool Target48_Flag30_Or_True_J_Entry(void* self);  // 0x140264cb0

}  // namespace leaf
