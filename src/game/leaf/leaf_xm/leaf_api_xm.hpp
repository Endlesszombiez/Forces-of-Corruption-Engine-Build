#pragma once
#include <cstdint>
namespace leaf {
bool Start_Group_Track_XM(void* self, void* mode, void* const* objects, std::int32_t count);
void Recreate_Terrain_Renderer_XM(void* self); // 0x140133470
void* Destroy_AI_Player_Type_Manager_XM(void* self, std::uint32_t flags); // 0x1404e99c0
std::uint32_t Update_Scale_Animation_XM(void* self, void* object); // 0x140638100
std::uintptr_t Set_Formation_Path_XM(void* self, void* path); // 0x1405ad140
bool Project_Tactical_Cursor_XM(void* self, const float* pixel); // 0x140040430
bool Set_Object_Camera_Tracks_XM(void* self, void* mode, void* object); // 0x14049f000
bool Set_Two_Object_Camera_XM(void* self, void* mode, std::uint32_t object_id, std::uint32_t selector, std::uint32_t target_id); // 0x1404a47d0
bool Set_Random_Object_Orbit_XM(void* self, void* mode, std::uint32_t id); // 0x1404a17c0
bool Set_Selected_Object_Camera_XM(void* self, void* mode, void* selection); // 0x1404a4ac0
bool Set_Object_Flyby_Camera_XM(void* self, void* mode, std::uint32_t id); // 0x1404a4e30
void* Select_Named_Fleet_Widget_XM(void* self, const char* name); // 0x1402fae90
void Detach_Object_Preserving_Transform_XM(void* self); // 0x140392160
bool Reload_Changed_GUI_XM(void* self); // 0x1401c1f40
bool Set_Object_Sweep_Camera_XM(void* self, void* mode, std::uint32_t id); // 0x1404a1c90
void Set_Attacker_Entry_Camera_XM(void* self); // 0x14049e060
bool Set_Battle_Flyby_Camera_XM(void* self, void* mode, void* first, void* second, std::int32_t kind); // 0x1404a5ef0
void Advance_Team_Along_Path_XM(void* self); // 0x1405adfb0
}
