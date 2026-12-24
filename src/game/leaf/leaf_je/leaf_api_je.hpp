#pragma once
// Leaf group je: entry points into other leaf groups that this group calls.
#include <cstdint>

namespace leaf {
// Imported from leaf_m (0x1401a83f0, anonymous-namespace routine): address of
// element `index` of the strided array `self`.
void* Get_Element_Address_By_Mode_Entry(void* self, std::uint32_t index);  // 0x1401a83f0
// Imported from leaf_n (0x14021cf20, anonymous-namespace routine): table value.
float Get_Table_Value_Scaled_Entry(void* self, std::uint32_t index);  // 0x14021cf20
// Imported from leaf_iq (0x1400ce590, anonymous-namespace routine): save list.
void Read_Save_Game_List_Control_Entry();  // 0x1400ce590
}  // namespace leaf

// Global routine in leaf_aw.cpp (0x14013f1d0): a mode value gated by a predicate.
void Apply_Mode_Gated_By_Predicate(std::int32_t value);  // 0x14013f1d0
