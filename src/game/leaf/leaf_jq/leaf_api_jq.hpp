#include <cstdint>
#pragma once

// Entry points of routines in leaf_jq that other groups reach through reimpl::call, and
// the leaf_ac entry that leaf_jq calls. The implementations take untyped object pointers.

namespace leaf {

// 0x1402396e0 (leaf_jq): clears the two game strings of a record at +0x00 and +0x20 and
// the qword at +0x40 and byte at +0x48.
void Clear_Two_Game_Strings_And_Flags(void* self);  // 0x1402396e0

// 0x14028c640 (leaf_ac.cpp, appended entry): resets a record of cleared strings.
void Reset_Record_Strings_Entry(void* self);  // 0x14028c640

}  // namespace leaf

namespace leaf { std::uint32_t Erase_Dword_Key_Node_Entry(void*,const std::int32_t*); }
