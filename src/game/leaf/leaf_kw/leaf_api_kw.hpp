#pragma once
#include <cstdint>
namespace leaf {
std::uint64_t Set_Stage_Transform_KW(void* self, std::int32_t stage, std::uint32_t mode, const float* matrix); // 0x140185600
void Sample_Mesh_Triangle_KW(void* self, float* position, float* normal, std::uint8_t alternate); // 0x140188260
void Move_Three_Vector_Records_KW(void* unused, void* first, void* last, void* destination); // 0x1401a1f00
float* Random_Spherical_Direction_KW(void* self, float* output); // 0x1401a5ec0
void Destroy_Nested_Tables_KW(void* self); // 0x1401a8570
void* Delete_Table_Children_KW(void* self, std::uint32_t flags); // 0x1401a9f20
void* Find_Override_Record_KW(void* self, std::uint32_t id, const void* name, std::int32_t index); // 0x1401c3140
void* Load_Override_Texture_KW(void* self, const void* name, std::int32_t index); // 0x1401c3280
bool Read_Override_Values_KW(void* self, const void* name, std::int32_t index, std::uint32_t* values); // 0x1401c3450
void* Erase_Override_Range_KW(void* self, void* first, void* last); // 0x1401c9270
void Update_Hook_Origin_KW(void* self, std::uint32_t value, std::uint8_t save); // 0x1401f67f0
void Clear_Owned_Text_Arrays_KW(void* self); // 0x1401f9aa0
void Destroy_Key_Settings_KW(void* self); // 0x1402040b0
void Choose_Float_Pivot_KW(void* first, void* middle, void* last); // 0x140210da0
void* Construct_Hash_Array_KW(void* unused, void* first, std::uint64_t count); // 0x1402225e0
std::uint64_t Reset_Record_Blocks_KW(void* self); // 0x14022acc0
std::uint32_t Build_Axis_Angle_Matrix_KW(float* output, const float* axis, float angle); // 0x14022ddc0
float Matrix_Determinant_KW(const float* matrix); // 0x1402329f0
void Set_Spherical_Basis_KW(void* self, float theta, float phi); // 0x140236200
// Existing leaf_q helper, exposed by the permitted one-line append.
void Forward_To_Global_Hook_KW_Entry(void* self, std::uint32_t a, std::uint32_t b, std::uint32_t* out); // 0x1401d22e0
} // namespace leaf
