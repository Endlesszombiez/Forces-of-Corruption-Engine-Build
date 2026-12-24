#pragma once
#include <cstdint>
namespace leaf {
bool Reload_Animation_Sounds_XW(void* self); // 0x140476e00
std::uint32_t Select_Current_Particles_XW(void* self,std::int32_t id); // 0x14013c700
void Stop_At_Path_Threshold_XW(void* self,std::uint32_t owner); // 0x14061e570
std::uint32_t Insert_Configuration_Unless_Excluded_XW(void* self,const void* configuration); // 0x140260fe0
void Update_Visibility_Players_XW(void* self,void* object,std::int32_t old_player,std::int32_t new_player); // 0x1405371c0
void Post_Attack_Selection_XW(void* self,std::uint8_t play_sound); // 0x140037250
void* Copy_Object_Modifiers_XW(void* unused,void* output,void* object); // 0x1403f8620
void Refresh_Callstack_If_Changed_XW(void* self); // 0x140250f60
void Refresh_Callstack_If_Prefix_XW(void* self); // 0x140251160
void Change_Record_Sound_XW(void* self,void* object,std::int32_t index); // 0x1405ef6d0
bool Register_Tactical_Unit_Evaluators_XW(void* self); // 0x140733960
void Update_Particle_Bounds_XW(void* self,float delta); // 0x140163670
bool Register_Game_Evaluators_XW(void* self); // 0x1406e2170
void Initialize_Object_Callbacks_XW(void* self); // 0x1406c2d60
std::uint32_t Choose_Mouse_Cursor_XW(void* self); // 0x1402f5c80
std::uint32_t Load_AI_Player_Files_XW(void* self,std::uint8_t replace); // 0x1404e9ec0
void Complete_Workshop_Query_XW(void* self,void* query,std::uint8_t failed); // 0x140072c90
std::uint32_t Collect_Perception_Groups_XW(void* self,const void* input,std::uint8_t require_behavior,void* output,void* output_bits,std::uint8_t append); // 0x1403f12e0
void Update_Combat_Effect_Balances_XW(void* self,void* input,void* source,void* output,std::int32_t player); // 0x14060d2a0
void Build_Rear_Sphere_Detour_XW(void* self,void* object,void* target); // 0x1404cceb0
void Build_Front_Sphere_Detour_XW(void* self,void* object,void* target); // 0x1404cdb00
}
