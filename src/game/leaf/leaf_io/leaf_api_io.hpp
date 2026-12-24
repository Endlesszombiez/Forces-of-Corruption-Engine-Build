#pragma once
// Leaf routines of group leaf_io that other code calls directly, plus entry
// points into other groups' anonymous namespaces that this group calls.
#include <cstdint>

namespace leaf {
void* Construct_Empty_WString_IO(void* self); // original 0x14001e760 owned constructor facade
bool Player_Property_As_Double_IO(void*,void*,double*); // original6e09a0 private owner facade
void Speech_Finished_IO(void* event); // 0x140107ed0; ignores event


// Original 0x1401d2180 (defined in leaf_ah.cpp, anonymous namespace): allocates
// a buffer of `count` 16-bit elements in place and returns self.
void* Init_Word_Buffer_Entry(void* self, std::int32_t count);  // 0x1401d2180

// Original 0x14030ac40 (defined in leaf_r.cpp, anonymous namespace): resets the
// session text object at self (text, flags, render lists).
void Reset_Text_And_Flags_Entry(void* self);  // 0x14030ac40

}  // namespace leaf

std::uint32_t Set_Holder_Flag_660_True(void*); // 0x1407243a0
std::uint32_t Set_Holder_Flag_660_False(void*); // 0x1407247a0
namespace leaf { bool Game_Global_Count_IO(void*,void*,double*); }
