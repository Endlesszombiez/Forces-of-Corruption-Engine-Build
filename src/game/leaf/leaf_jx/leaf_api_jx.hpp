#pragma once
#include <cstdint>

// Entry points of other groups' routines that this group calls. The definitions are
// appended at the end of the owning .cpp (leaf_ep_strings.cpp) because the originals sit
// in an anonymous namespace there.

namespace leaf {

// 0x140365810: refresh the mode's four embedded Fog color tables.
void Set_Colour_Table_Entries_Entry(void* self);

// 0x140469280: uppercases the mutable name and returns its native weapon category.
std::int32_t Classify_Weapon_Type_Name_Entry(void* name);

// Entry of 0x140469200 (leaf_ep_strings.cpp, anonymous): upper-cases the game string at self in place.
void Uppercase_String_In_Place_Entry(void* self);

}  // namespace leaf

namespace leaf {bool Read_Planetary_Object_References_JX(void* self,void* reader);}
