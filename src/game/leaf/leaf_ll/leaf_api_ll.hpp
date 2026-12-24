#pragma once
#include <cstdint>

namespace leaf {
void* Construct_Render_Task_LL(void* self, const void* state, void* task, void* context, void* argument); // 0x14015e020
void* Copy_Records28_LL(const void* first, const void* last, void* destination); // 0x14016ee00
void Get_Render_Dimensions_LL(std::uint32_t* width, std::uint32_t* height, std::uint32_t* depth); // 0x140178490
void* Construct_Texture_Effect_Param_LL(void* self, void* parameter, const char* name); // 0x14018c6d0
void* Get_Transformed_Basis_LL(std::int32_t index); // 0x140197010
void* Get_Inverse_Transformed_Basis_LL(std::int32_t index); // 0x1401970b0
void Refresh_Inverse_Transformed_Basis_LL(); // 0x140197cd0
void Refresh_Transformed_Basis_LL(); // 0x140197d60
void* Construct_Raw_Animation_Record_LL(void* self); // 0x14019ec30
void* Construct_Quantized_Animation_Record_LL(void* self); // 0x1401a0e30
void Tidy_Quantized_Animation_Vector_LL(void* self); // 0x1401a1ba0
void* Construct_Three_Vector_Range_LL(void* allocator, void* destination, std::uint64_t count); // 0x1401a1e00
void Tidy_Animation_Tables_LL(void* self); // 0x1401a2130
void* Allocate_Records10_LL(void* unused, std::uint64_t count); // 0x1401a4ca0
void* Construct_Directional_Light_LL(void* self, std::uint32_t type, float x, float y, float z); // 0x1401aa0f0
void* Construct_Include_Handler_LL(void* self, const char* path); // 0x1401ba520
void Destroy_Text_Record_Nodes_LL(void* unused, void* links); // 0x1401beb60
void* Move_Named_Records64_LL(void* first, void* last, void* destination); // 0x1401bf1d0
void Destroy_Text_Record_LL(void* unused, void* record); // 0x1401bf270
void* Get_Last_List_Name_LL(void* self); // 0x1401c35d0
void Destroy_Last_List_Name_LL(); // 0x1407ec0e0; direct shared owned cleanup.
std::uintptr_t Ensure_Owner_Pointer_Capacity_LL(void* self, std::uint32_t capacity); // 0x1401d0fc0
void* Allocate_Records144_LL(void* unused, std::uint64_t count); // 0x1401d1fa0
void* Construct_GUI_Gadget_LL(void* self); // 0x1401e3c30

void* Get_Lazy_Inverse_Matrix(); // 0x14017f860
void Tidy_Stride10_Vector_LL_Entry(void* self); // 0x1401a4c20
void* Reserve_Copy_Qword_Memcpy_LL_Entry(void* self, std::uint64_t capacity); // 0x140170840
}  // namespace leaf
