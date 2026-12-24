#pragma once
// Leaf routines in group leaf_az that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_az.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Original1404f7260; scans coordinator entries at+10/+18 using the native membership predicate.
bool Any_Pointer_Entry_Accepts_Entry(void* self, std::uint64_t key);

// Passes its self and key arguments through to 0x140612bd0 (which returns a
// holder object) and clears the dword at +0x28 of that holder.
void* Clear_Dword_28_Of_Helper_Result(void* self, void* key);  // 0x140612d60

bool Owner_Cell_Contains_Value_1c4_Entry(void* self,void* owner); // 0x1404fb060
bool Owner_Cell_Contains_Value_1cc_Entry(void* self,void* owner); // 0x1404fb0e0

}  // namespace leaf
