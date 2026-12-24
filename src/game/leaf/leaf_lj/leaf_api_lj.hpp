#pragma once
#include <cstdint>
namespace leaf {
void Stage_Light_Context_LJ(const void* self); // 0x140195bd0
void* Get_Combined_Irradiance_LJ(); // 0x1401971b0
void Update_Combined_Irradiance_LJ(); // 0x140197610
void Draw_Polygon_Outlines_LJ(void* self, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t mode); // 0x14019c220
std::uint32_t Handle_Arcball_Mouse_LJ(void* self, std::uintptr_t window, std::uint32_t message, std::uintptr_t buttons, std::uintptr_t point); // 0x1401aafd0
void* Construct_Render_State_LJ(void* self); // 0x1401abed0
void* Get_Transform_Pointers_LJ(void* self); // 0x1401ac5f0
void Draw_And_Clear_Boxes_LJ(void* self, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t mode); // 0x1401b4120
std::uint32_t Save_Light_Context_LJ(void* self, void* writer); // 0x1401bab70
void* Insert_Id_Overrides_LJ(void* self, void* result, const void* value); // 0x1401beec0
void* Insert_Name_Override_LJ(void* self, void* result, const void* value); // 0x1401bf300
void* Insert_Name_String_LJ(void* self, void* result, const void* value); // 0x1401bf5a0
void* Insert_Id_Pointer_LJ(void* self, void* result, const void* value); // 0x1401ca8f0
void* Insert_Name_Id_LJ(void* self, void* result, const void* value); // 0x1401d9070
void* Insert_Id_String_LJ(void* self, void* result, const void* value); // 0x1401d92b0
void* Construct_Record58_Array_LJ_Entry(void* self); // 0x1401bfad0
float* Map_Point_To_Unit_Sphere_LJ_Entry(void* self, float* out, std::int32_t x, std::int32_t y); // 0x1401aaed0
}
