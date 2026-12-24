#pragma once
// Leaf routines of group eg that other recovered code calls directly. Object
// parameters are untyped; each definition casts to its own partial layout.
#include <cstdint>

namespace leaf_eg {
// Original4ad800: initializes an owned0x30 float/index map holder.
void* Init_Float_Pair_With_Sentinel_List(void* self,float value,std::int32_t index);
}

namespace leaf {

// Existing native4af1a0/4af1f0: borrowed pair text only when both strings are set.
const char* Pair_First_Text_EG(void* self,std::int32_t index);
const char* Pair_Second_Text_EG(void* self,std::int32_t index);

// Recovered4b6db0: spawn into owner+150 and refresh building level on success.
void* Create_Ground_Structure_EG(void* owner,void* type,void* planet);

bool Remove_At_Index_Shift(void* self, std::int32_t index);  // 0x1404b7530

// Update the first matching current-mode element, with live end recheck.
void Call_Slot3_Of_Matching_Element_EG(void* self); // 0x1404b0ca0

}  // namespace leaf

namespace leaf {bool Append_Record28_EG(void* self,const void* value);} // 0x140499bc0 facade
