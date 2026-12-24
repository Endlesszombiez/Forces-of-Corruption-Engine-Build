#pragma once
#include <cstdint>
namespace leaf {
void* Construct_String_Tree_Owner_MY(void* self); // 0x14010ea10
std::uint32_t Scene_Bounds_MY(void* self, float* output); // 0x1401b3670
std::uint32_t Update_Viewport_Coordinates_MY(void* self); // 0x14026b350
void Build_Behavior_Masks_MY(void* self); // 0x140374dc0
std::uint32_t Load_Ability_State_MY(void* self, void* reader); // 0x14039ca90
std::uint32_t Save_Ability_State_MY(void* self, void* writer); // 0x1403a6900
std::uint32_t Load_Object_State_MY(void* self, void* reader, void* extra); // 0x14041d5b0
bool Get_Movement_Bounds_MY(void* self, void* output); // 0x14043a7f0
bool Load_Shape_MY(void* self, void* reader); // 0x1404a86f0
bool Path_Avoids_Land_Entries_MY(void* self, void* object); // 0x1405093c0
void* Insert_Weighted_Lua_Value_MY(void* self, void* result, const void* input); // 0x1405f3430
std::uint32_t Load_Identity_State_MY(void* self, void* reader); // 0x140695790
}
