#pragma once
// Leaf routines in group leaf_h that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own layout.
// Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

bool Slot_Flag_Clear_Or_Value_Ordered(void* owner, std::int32_t index);                      // 0x14042f7a0
bool Slot_Value_Nonpositive(void* owner, std::int32_t index);                                // 0x14042f8e0
void* Key_Init_From_Source(void* key, const void* source, std::uint64_t value_10,
                           std::int32_t value_18);                                           // 0x1404ad4c0
void* Init_Default_Record(void* self);                                                       // 0x14054e620

}  // namespace leaf
