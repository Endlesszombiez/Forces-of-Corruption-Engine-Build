#pragma once
// Leaf group is: entry points for routines in other leaf groups that sit in an
// anonymous namespace there (one-line wrappers appended to the owning .cpp, see
// READY_ROUND.txt). Each is declared with the address of the original routine.
#include <cstdint>

namespace leaf {
void Forward_Float_Pairs_Entry(void* self, std::uint8_t flags, std::uint8_t bit1, std::uint8_t bit2);
// 0x14013d030: leaf_ag Forward_Flags_Tail (flags word from the bytes, then a tail call).
void Forward_Flags_Tail_Entry(std::uint8_t flags, std::uint8_t set_bit1, std::uint8_t set_bit2, void* fourth, void* fifth);  // 0x14013d030
// 0x14026ed80: leaf_j Construct_DrawPrimitive_Base (DrawPrimitive base constructor).
void* Construct_DrawPrimitive_Base_Entry(void* self);  // 0x14026ed80
// 0x1401aeed0: leaf_y Get_Ptr_78_If_70_Set.
void* Get_Ptr_78_If_70_Set_Entry(void* self);  // 0x1401aeed0
// 0x140239660: leaf_v Destroy_Node_Chain (recursive release of an 0x80-byte node chain).
void Destroy_Node_Chain_Entry(void* a, void* b, void* node);  // 0x140239660
// 0x1402364c0: leaf_r Zero_Object_6c (zeroes 0x6c bytes).
void Zero_Object_6c_Entry(void* self);  // 0x1402364c0
// 0x140236500: leaf_z Vec3_Add_Scaled_Unit (dst[i] += src[i] / 0.28209498f, three floats).
void Vec3_Add_Scaled_Unit_Entry(float* dst, const float* src);  // 0x140236500
// 0x14026ce70: leaf_z Init_Record50_Defaults (returns its argument).
void* Init_Record50_Defaults_Entry(void* self);  // 0x14026ce70
// 0x140241940: leaf_bh Initialize_Quantized_Field_Bits (already appended in leaf_bh.cpp).
void Initialize_Quantized_Field_Bits_Entry(void* field, std::int32_t bits);  // 0x140241940
// 0x14020ac80: Take_First_Membership (detaches the first intrusive member, returns its object).
void* Take_First_Membership(void* self, void** out);  // 0x14020ac80
// 0x140260490: Construct_TextureRectClass (constructor of TextureRectClass).
void* Construct_TextureRectClass(void* self);  // 0x140260490
// 0x140267a70: Accumulate_Two_SH_Samples (two SH sample accumulations into one coefficient block).
void Accumulate_Two_SH_Samples(void* self);  // 0x140267a70
}  // namespace leaf
