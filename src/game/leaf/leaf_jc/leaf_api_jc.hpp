#pragma once

// Entry points of routines in leaf_jc that other groups reach through reimpl::call
// (the orchestrator rewrites those callers), and entry points of other leaf groups
// that leaf_jc calls directly. Flag_Table_Is_Clear_For (0x1402823e0) takes two
// types from the anonymous namespace of leaf_b/misc_helpers.cpp, so that file has a
// one-line entry at its end that forwards to it.

#include <cstdint>

namespace leaf {
// 0x1404cce30: append to the native shared radius-object vector.
void Append_Radius_Object_JC(void* value);


// 0x1402823e0 (leaf_b/misc_helpers.cpp, appended entry): true when the flag table
// entry of the owner is clear for the object's index.
bool Flag_Table_Is_Clear_For_Entry(void* owner, void* object);  // 0x1402823e0

// 0x1403303d0 (leaf_jc): first element whose name matches the key, case-insensitive, or null.
void* Find_Named_Element_Entry(void* self, void* key);  // 0x1403303d0

// 0x1403bcb40 (leaf_jc): frees the pointer vector storage of each vector in [first, last).
void Free_Pointer_Vector_Range_Entry(void* first, void* last);  // 0x1403bcb40

// 0x14039a230 (leaf_jc): owner pair relation through leaf::Flag_Table_Is_Clear_For_Entry.
std::uint8_t Relate_Flag_Owner_Pair_Entry(void* self, std::uintptr_t key, std::uint8_t second_flag);  // 0x14039a230

// 0x14039a450 (leaf_jc): owner pair relation through collision::Owners_Related.
std::uint8_t Relate_Related_Owner_Pair_Entry(void* self, std::uintptr_t key, std::uint8_t second_flag);  // 0x14039a450

// 0x14039f2a0 (leaf_jc): ensures the light-effect holder and stores the ratio.
void Ensure_Holder_And_Set_Ratio_Entry(void* self);  // 0x14039f2a0

// 0x140397d90 (leaf_jc): scans the record table from index for the first matching record.
void* Scan_Records_From_Index_Entry(void* self, std::int32_t index);  // 0x140397d90

// 0x14038f7b0 (leaf_jc): ensures the garrison pack of the linked object and releases one count.
void Ensure_Garrison_Pack_And_Release_Entry(void* self);  // 0x14038f7b0

}  // namespace leaf

namespace leaf {void* Move_Name_Qword_Records_JC(void*,void*,void*);void* Move_Name_Dword_Records_JC(void*,void*,void*);}
