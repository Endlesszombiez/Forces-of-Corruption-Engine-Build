#pragma once
#include <cstdint>
namespace leaf {
void Retreat_Global_Button_YK(); // 0x1400dca10
std::int32_t Reload_Cube_Texture_YK(void* self); // 0x140199320
void Create_Terrain_Indices_YK(void* self); // 0x140190380
bool Register_Planet_Type_Evaluator_YK(void* self); // 0x140651200
void Append_Type_And_Value_YK(void* self,void* type,std::uint32_t value); // 0x1405f9fd0
void Update_Fleet_Summary_YK(); // 0x1401173d0
void Update_Income_Summary_YK(); // 0x1401136a0
void Stop_Ability_Animation_YK(void* self,void* object); // 0x1406fe6c0
bool Start_Ability_Animation_YK(void* self,void* object); // 0x140713a90
void Stop_Timed_Ability_YK(void* self,void* object,std::int32_t reason); // 0x140713710
void Update_Timed_Ability_YK(void* self,void* object); // 0x140713ba0
bool Begin_Target_Ability_YK(void* self,void* object,void* target); // 0x140712600
bool Begin_Teleport_Attack_YK(void* self,void* object,void* target); // 0x1406fe1b0
bool Begin_Superweapon_Cooldown_YK(void* self); // 0x14042a200
void Play_Directional_Turn_YK(void* self,float duration,const void* direction); // 0x14062dde0
void* Next_Ground_Base_Type_YK(void* self,void* script,void* parameters); // 0x14069a390
bool Set_Object_Action_Visibility_YK(void* self,std::int32_t action,std::uint8_t visible); // 0x1403a4250
std::uint32_t Update_Target_Aiming_YK(void* self,void* target,std::int32_t frame); // 0x140632270
void* Collect_Planet_Cache_Representatives_YK(void* self); // 0x1404e1b60
void Activate_First_Group_Object_YK(void* self,std::int32_t group); // 0x1402e0570
void Apply_Healing_To_Nearby_Objects_YK(void* self,void* source); // 0x1406fbf80
void Process_Construction_Request_YK(void* self); // 0x1405242c0
bool Update_Movement_Animation_YK(void* self,std::uint32_t* status); // 0x14061f840
void Issue_Cursor_Target_Event_YK(void* self,const float* mouse); // 0x140036300
bool Begin_Link_Effect_YK(void* self,void* source,void* target); // 0x14070c580
void Update_Ability_Availability_YK(void* self,void* object,void* context,void* target); // 0x140360d90
void Create_Terrain_Blend_YK(void* self,void* terrain,std::int32_t tile_x,std::int32_t tile_y,std::int32_t first,std::int32_t second); // 0x1401b8a30
}
