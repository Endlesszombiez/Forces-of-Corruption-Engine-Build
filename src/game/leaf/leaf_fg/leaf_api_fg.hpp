#pragma once
#include <cstdint>
namespace leaf_fg {
// Inferred name; draws the borrowed group when flag2699 is zero/count26a0<=0.
void Draw_Idle_Group(void* self); // Original300dc0, void tail-call contract.
}

namespace leaf_fg {
// Original2d2830;existing native wrapping increment with signed positive clamp.
void Increment_Enabled_Counter_Clamped(void*);
}

namespace leaf_fg {
// Existing native2f4dd0 body;keeps CRC32 and map insertion/value semantics.
std::uint64_t Find_Value_By_Name_Crc_Entry(void*,const char*);
}

namespace leaf_fg {
// Existing native2d8d40 body;borrowed GameString layout,exact byte comparison.
bool Game_String_Equals_CString_Entry(const char*,const void*);
}
