#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Save_Game_Mode_Bit_AAA(void* self,void* output,std::uint8_t componentOnly); // 0x1403baf10
std::uint32_t Choose_Context_Plan_AAA(void* self,void* context); // 0x1406b8850
bool Meets_Plan_Altitude_AAA(void* self,void* context); // 0x1406b8660
std::uint32_t Probe_Projectile_AAA(void* source,void* target,void* output); // 0x14054a970
void Find_Separation_Path_AAA(void* first,void* second,float* output); // 0x1405c6ba0
void* Create_Attached_Effect_AAA(void* self,void* type,const char* bone); // 0x14038d230
void Remove_Contained_Heroes_AAA(void* self,void* object); // 0x140431860
bool Apply_Plan_Animation_AAA(void* self,void* object,void* target); // 0x140715350
bool Start_Area_Bomb_Plan_AAA(void* self,void* object,void* target); // 0x14071a4d0
void Change_Player_Adjustment_AAA(void* self,std::int32_t value); // 0x1404b0dc0
void Sell_Tactical_Object_AAA(void* self,void* object); // 0x1405248b0
bool Find_Path_With_Output_AAA(void* self,const void* input,void* output,float padding,float* distance,float* next); // 0x14067b310
void Update_Spawn_Animation_AAA(void* self,void* object,void* state); // 0x1406401b0
std::uint32_t Update_Proximity_Attacks_AAA(void* self,void* object,std::int32_t frame); // 0x14062b4c0
void Attach_Death_Effect_AAA(void* self,void* object); // 0x14058cdb0
bool Clear_Pending_Battle_Objects_AAA(void* self); // 0x140533e30
void Update_Delayed_Damage_AAA(void* self,void* object); // 0x1407003d0
void Update_Surface_Effect_AAA(void* self,void* object,float progress,std::int32_t index); // 0x1405ee570
bool Start_Radius_Damage_AAA(void* self,void* object,void* target); // 0x1406fd010
void* Damage_Nearby_Enemies_AAA(void* self,void* object); // 0x140637540
std::uintptr_t Lua_Start_Cinematic_Space_Retreat_AAA(void* self,void* script,void* arguments); // 0x140544ae0
void Shutdown_Game_UI_AAA(); // 0x14004e290
void Issue_Tactical_Build_AAA(void* self,void* object,void* requested,std::int32_t owner); // 0x14042edf0
void Update_Beam_Damage_AAA(void* self,void* object); // 0x14071b5d0
void Update_Chained_Area_Damage_AAA(void* self,void* object); // 0x140712fd0
void Remove_Registry_Object_AAA(void* self,void* object); // 0x1402a6a00
std::uint8_t Handle_Mouse_Event_AAA(void* self,std::int32_t event,const float* mouse); // 0x1402f6c30
}
