#pragma once
#include <cstdint>
namespace leaf {
void Sort_Float_Pair_Median_KY(void* first, void* middle, void* last); // 0x1402c3010
void* Construct_Tactical_Camera_KY(void* self); // 0x1402cdfe0
void Reset_Stream_Registry_KY(void* self); // 0x1402d2900
void Rehash_Dword_Map_KY(void* self, std::uint64_t requested); // 0x1402d3220
void Draw_Centered_Quad_KY(void* unused, const float* position, const float* size, void* object, const float* uv0, const float* uv1, std::uint32_t mode, const float* color); // 0x140300df0
void Build_Quad_KY(void* unused, void* self, void* vertices, std::uint16_t* indices, std::uint16_t base, std::uint8_t modulate); // 0x140309f10
std::uint32_t Set_Quad_Texture_KY(void* self, const char* name, const float* color, float scale); // 0x140354cc0
void Erase_Named_Record_KY(void* self, void* object); // 0x14037bb10
void* Insert_Qword_Dword_Map_KY(void* self, void* result, const void* pair); // 0x1403bce10
bool Place_Grid_Texture_KY(void* unused, void* object, std::uint64_t* slots, std::int32_t index, std::int32_t origin, std::uint8_t reserve); // 0x1403ca290
void* Construct_Registry_Owner_KY(void* self); // 0x1403ef010
float Path_Bounding_Radius_KY(void* self); // 0x140404cd0
void* Construct_Path_Owner_KY(void* self); // 0x14040d660
bool Equal_Path_Records_KY(const void* first, const void* second); // 0x14040dc90
float* Sample_Combined_Path_KY(void* self, float* out, void* object, float time); // 0x14041ada0
bool Erase_Path_Object_KY(void* self, void* object); // 0x140421ac0
void Clear_Formation_Path_Map_KY(void* self);
void* Erase_Path_Map_Range_KY(void* self, void* first, void* last); // 0x140425690
bool Moving_Circle_Time_KY(const double* position, const double* velocity, const double* center, const double* center_velocity, double radius, double end_radius, float* time); // 0x1404422f0
void Reset_Name_And_Sub_Object_Fields_KY_Entry(void* self); // 0x140521bc0
float Scaled_Child_Value_KY_Entry(void* self); // 0x140373b30
void Destroy_Vector_Object_30_KY_Entry(std::uintptr_t ignored, void* self); // 0x14040bb70
}
