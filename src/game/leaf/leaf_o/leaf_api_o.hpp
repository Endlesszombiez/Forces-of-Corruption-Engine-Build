#pragma once
// Leaf routines in group leaf_o that other recovered code calls directly.
// Object parameters are untyped; each definition in leaf_o.cpp casts to its
// own partial layout struct. Original names are unknown.
#include <cstdint>

namespace leaf {

// Native372230: exact raw mode-dependent type flag;mode -1 uses current context.
std::uint8_t Type_Mode_Flag_O(void* type,std::int32_t mode);

// 0x1403f9610: scoped entry to the native private component-value query.
float Query_Component_Value_Entry(void* self,void* object);

// 0x1403f8af0: scoped entry to the native private ground-count query.
std::int32_t Get_Value_160_When_Count_130_Positive_Entry(void* self,void* object);

// 0x14029bc60. Adds `item` to the set at owner+0x178 (keyed by item+0x18)
// unless present; calls the item's vtable slot 0 when the insert returns 1.
bool Add_Item_Once_To_Set_178(void* owner, void* item);  // 0x14029bc60

// 0x140378e50. True when the object's +0xc48 count exceeds 1, or when the
// first (or second) pointed-to entry at +0x18 has type 0x3c.
bool Front_Entry_Is_Type_3C(void* owner);  // 0x140378e50

// 0x140394e10. First listed entry whose +0x20 sub-object has id at +0x20.
void* Find_Listed_Entry_By_Id(void* owner, std::int32_t id);  // 0x140394e10

// 0x140396420. Float at +0xfc of the object at +0xf0, or 0 when unavailable.
float Read_Float_FC_Or_Zero(void* owner);  // 0x140396420

// 0x14034c050. Borrowed subfield selected by the existing component settings owner.
void* Select_Subfield_300_Or_308_Entry(void* self);

}  // namespace leaf

void Copy_Pair_To_18_Then_Refresh(void*,const void*); // 0x1402d03d0

namespace leaf {bool Mode_Allows_Action_O(void* self);}
