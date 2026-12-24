#pragma once
// Leaf routines in group leaf_m that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own partial
// layout struct (see leaf_m.cpp). Original names are unknown for both.
#include <cstdint>

namespace leaf {

// Removes the first at-exit table entry equal to `record`, moving the later
// entries down one slot. Returns false when no entry matches.
bool Onexit_Table_Remove(void* record);                                                 // 0x140022470

// Copies the 0x30-byte record at `record` into row `index` of the row table
// behind owner+0xe8, then sets bit 5 of the byte at owner+0x30.
void Store_Record_And_Set_Flag20(void* owner, std::int32_t index, const void* record);  // 0x14012d480

// Largest int32 at +0xc4 of the objects referenced by the entry list at
// owner+0xf0..+0xf8; -1 when the list is empty.
std::int32_t Max_Object_Field_C4(void* owner);                                          // 0x14012dca0

void* Find_Holder_Index_By_Id(void* self, std::int32_t id, std::uint32_t* index_out);  // 0x140172d60

}  // namespace leaf
