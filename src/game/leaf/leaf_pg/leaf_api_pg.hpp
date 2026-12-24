#pragma once
#include <cstdint>
namespace leaf {
void Clear_Command_Mode_Flags_PG(void* self); // 0x140039220
void* Delete_Line_Holder_PG(void* self, std::uint32_t flags); // 0x140046f10
std::uintptr_t Set_Texture_Cursor_PG(std::uint32_t x, std::uint32_t y, void* texture); // 0x14013e9e0
void Destroy_Skeleton_Data_PG(void* self); // 0x1401459e0
std::uintptr_t Load_Cube_Texture_PG(void* self, const char* name); // 0x1401991e0
std::uintptr_t Set_Effect_Texture_PG(void* self, std::int32_t index, void* texture); // 0x1401afc70
void Reset_State_Storage_PG(void* self); // 0x1403409f0
void Destroy_Victory_Monitor_PG(void* self); // 0x140341af0
std::uintptr_t Face_Object_Toward_PG(void* self, const float* destination); // 0x140394440
std::uintptr_t Set_Movement_Threshold_PG(void* self, float value); // 0x1403ac100
void* Find_Special_Contained_Object_PG(void* self); // 0x14061b610
double Planet_Travel_Distance_PG(void* self, void* from, void* to, void* filter); // 0x140662b30
void* Clone_Renderable_By_Name_PG(void* self, const char* name); // 0x1401440f0
void* Pop_Filtered_Packet_PG(void* self, void* filter); // 0x140209f40
std::uintptr_t Clone_Additive_Mesh_Shaders_PG(void* self); // 0x140501710
void Reset_Mode_Button_Color_PG(void* self); // 0x1402f4a80
void Destroy_Connection_PG(void* self); // 0x140209730
}
