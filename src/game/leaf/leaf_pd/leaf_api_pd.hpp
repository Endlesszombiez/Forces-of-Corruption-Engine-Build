#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Initialize_Begin_Button_PD(); // 0x14008ef00
void Update_Projected_Size_PD(void* self, void** camera); // 0x14012dd00
void* Destroy_alD3dMesh_PD(void* self); // 0x1401868b0
std::uintptr_t Count_Unselected_Renderables_PD(void* self, std::uintptr_t unused, std::uint32_t* result); // 0x140190b70
std::uintptr_t Count_Selected_Renderables_PD(void* self, std::uintptr_t unused, std::uint32_t* result); // 0x140192260
void* Construct_Motion_Curve_PD(void* self); // 0x140499560
std::uint8_t Save_Collision_Owner_PD(void* self, void* output); // 0x14050a570
float Sum_Grid_Rectangle_PD(void* self, const float* rectangle, std::uint64_t categories, void* player, std::uint8_t clear); // 0x1406565e0
bool Sum_Matching_Type_Values_PD(void* self, void* input, double* result); // 0x1406682c0
bool Sum_Alternate_Type_Values_PD(void* self, void* input, double* result); // 0x14066b1c0
void Update_Player_Income_PD(void* self, std::int32_t tick); // 0x1406951a0
bool Average_Category_Values_PD(void* self, void* input, double* result); // 0x1406d28b0
bool Query_Position_Protection_PD(void* self, void* input, double* result); // 0x1406d72c0
bool Query_Controller_Player_PD(void* self, void* input, double* result); // 0x1406e0620
bool Count_Objects_In_Radius_PD(void* self, void* input, double* result); // 0x140733870
} // namespace leaf
