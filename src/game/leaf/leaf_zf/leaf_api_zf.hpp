#pragma once
#include <cstdint>
namespace leaf {
void Forward_Create_Fogged_Model_ZF(void* self, void* object); // 0x1404eace0
void Story_Handle_Esc_ZF(void* self); // 0x140328440
void Story_Event_Trigger_ZF(void* self, const void* text); // 0x14052f920
void Galactic_Neutralized_Event_ZF(void* self, void* type, void* object); // 0x1404879b0
void Tactical_Unit_Destroyed_Event_ZF(void* self, void* object); // 0x1404884b0
void* Create_Localized_Text_ZF(void* self, const char* key, void* output, std::uint8_t kind, const float* color, std::uint8_t trailing, std::int32_t x, std::int32_t tag, std::uint8_t adjust, std::uint32_t width); // 0x1402dfc00
void Apply_Weather_Values_ZF(void* self); // 0x140468980
std::uint32_t Save_Game_Object_ZF(void* self, void* writer, std::uint8_t component_only, std::uint8_t omit_script); // 0x1403a5ad0
void Service_Story_Script_ZF(void* self); // 0x14052f720
std::uint64_t Release_Task_Force_Unit_ZF(void* self, void* script, void* arguments); // 0x1405ff2d0
std::uint8_t Save_Story_ZF(void* self, void* writer); // 0x14052fe20
float Query_Path_Height_ZF(void* self, const float* start, const float* end, float height); // 0x14063b640
void Paint_Object_Terrain_ZF(void* self, void* object); // 0x140624310
void Battle_Interaction_Audio_ZF(void* self, void* source, void* target); // 0x1403ba180
void Submit_Particle_Group_ZF(void* self, void* state); // 0x140172290
void Layout_Panel_Components_ZF(void* self); // 0x140301190
bool Can_Place_Type_ZF(void* self, std::int32_t player, const float* point, void* type, std::uint8_t ignore_bounds); // 0x1404d6fd0
void Sample_Camera_ZF(void* self, std::int32_t frame, float* matrix, float* fov); // 0x14049cd00
std::uint32_t Load_Script_ZF(void* self, void* reader); // 0x140246310
void Prepare_Projectile_Turn_ZF(void* self); // 0x14059d4a0
// Compact weapon storage at type+0xe38; preserves its allocator-family flag.
void Free_Definition_Weapons_ZF(void* self);
void Add_Definition_Weapon_ZF(void* self, void* weapon);
void Resolve_Type_Definitions_ZF(void* self); // 0x140377500
}
