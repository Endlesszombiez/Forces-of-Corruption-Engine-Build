#pragma once
// Leaf routines in group leaf_aw that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_aw.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Returns the int at +0xd8 of self when the pointer at +0xe0 is nonnull, and
// -1 otherwise (the original loads -1 from the .rdata constant at 0x14084ec78).
std::int32_t Get_Index_D8_Or_Minus_One(void* self);  // 0x1401e84f0

}  // namespace leaf

// 0x14048a9c0: existing external native occlusion reset; capacity read before clear.
std::uint64_t Reset_Global_Vector_A20();
