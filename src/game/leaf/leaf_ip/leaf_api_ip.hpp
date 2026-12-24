#pragma once
// Entry points in other leaf groups that leaf_ip calls directly. Their
// definitions sit in anonymous namespaces, so each owner has a one-line
// leaf:: wrapper appended at the end of its .cpp.
#include <cstdint>

namespace leaf {

void* Init_Masked_Bits_Field_Entry(void* object, std::uint32_t value, std::int32_t bits);  // 0x140207410 (leaf_i.cpp)
void* Get_Item_470_If_Count_Positive_Entry(void* self);                                     // 0x1402ad0e0 (leaf_g.cpp)

}  // namespace leaf
namespace leaf { bool Game_Global_Mode_IP(void*,void*,double*); }
