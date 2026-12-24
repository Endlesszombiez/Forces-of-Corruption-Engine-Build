#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Pair_Pointer_LQ(void* self, void* output, const void* key); // 0x14007a0e0
void Clear_Text_Record_Table_LQ(void* self); // 0x1401c9760
void* Partition_Float_Pointers_LQ(void* output, void* first, void* last); // 0x140210f60
void Rehash_Fnv_String_Table_LQ(void* self, std::uint64_t requested); // 0x1402157b0
void* Insert_Integer_Vector_Copy_LQ(void* self, void* output, const void* value); // 0x140221d20
std::uint64_t Reset_Sixteen_Record_Block_LQ(void* self); // 0x140228d40
void* Construct_Record_Block_Manager_LQ(void* self); // 0x140229320
void* Insert_String_Zero_LQ(void* self, void* output, const void* key); // 0x14022b1c0
std::uint32_t Build_Vector_Rotation_LQ(float* output, const float* from, const float* to); // 0x14022dfb0
float Compute_Discarded_Frustum_LQ(void* unused, const void* transform, const float* matrix); // 0x1402332d0
std::uint32_t Transform_Frustum_LQ(void* self, const float* corners); // 0x140233720
float Associated_Legendre_LQ(std::uint32_t degree, std::uint32_t order, float x); // 0x140235b80
void Invert_Matrix2_LQ(const float* input, float* output); // 0x140238620
void* Insert_Integer_Vector_Move_LQ(void* self, void* output, void* value); // 0x140241260
void* Insert_String_List_Move_LQ(void* self, void* output, void* value); // 0x1402420f0
void* Copy_Record_Reset_Tail_Entry(void* dst, const void* src); // 0x1402321c0
}
