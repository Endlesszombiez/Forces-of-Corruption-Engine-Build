#pragma once
// Leaf routines in group leaf_aq that other recovered code calls directly.
// The object parameter is untyped; the definition casts it to its own partial
// layout struct (see leaf_aq.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {
void Set_Flag_0x2_In_Sub48(void*,std::uint8_t); // 0x1402646f0
void Set_Flag_0x4_In_Sub48(void*,std::uint8_t); // 0x140264720
void Set_Bits_0x31_In_Sub48(void*,std::uint8_t); // 0x140264750; ORs the full argument byte.

std::uint64_t Set_Stack_Label(void*); // 14023b640
void Find_Record_Index_By_Key(void*,std::uint64_t key); // 0x1402488a0


float* Ratio_Int_Pair_To_Float_Pair(float*,const std::int32_t*); // 0x14026cc00

// Returns the int32 at self+0x458 + index*4 when index is 0..7 (unsigned
// compare), otherwise 0.
std::int32_t Get_Dword_Entry_Or_Zero(void* self, std::int32_t index);  // 0x140281740

}  // namespace leaf
