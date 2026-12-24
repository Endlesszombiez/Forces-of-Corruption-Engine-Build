#pragma once
#include <cstdint>
namespace leaf {
void Add_Story_Text_Rows_NJ(std::int32_t count); // 0x140106bb0
bool Select_Fullscreen_Combo_NJ(std::uint8_t requireHAL, std::uint8_t requireREF, void* monitor); // 0x140179460
void* Cursor_Trackball_Quaternion_NJ(void* output, void* window, float radius); // 0x1401aa3f0
const char* D3D_Format_Name_NJ(std::int32_t format, std::uint8_t includePrefix); // 0x1401aaa40
void Update_Sample_Channels_NJ(void* self, std::uint32_t time); // 0x140227f20
std::uintptr_t TeletypeTextClass_Get_Bounds_NJ(void* self, float* left, float* right, float* top, float* bottom); // 0x140278550
std::uintptr_t TextComponentClass_Queue_Draw_NJ(void* self); // 0x14034f8f0
float Movement_Path_Distance_NJ(void* self, float speed); // 0x140413100
void Clear_Named_Allocations_NJ(); // 0x14047f690
void Advance_Modified_Interpolator_NJ(void* self, std::int32_t ticks); // 0x1404adab0
float Named_Modifier_Sum_NJ(void* self, const void* name); // 0x140527260
float Sum_Cell_Type_Values_NJ(void* self, std::uint32_t x, std::uint32_t y, std::uint64_t categories, void* player, std::uint8_t clear); // 0x140656800
}
