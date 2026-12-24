#pragma once
#include <cstdint>
namespace leaf {
bool Reset_Device_Succeeded_ZV(); // 0x14013eec0
bool Issue_Move_Command_ZV(void* self,const float* position); // 0x1405ea910
std::uint32_t Stop_Wrapped_Object_ZV(void* self,void* script); // 0x140581300
void* Blocking_Is_Finished_ZV(void* self); // 0x1406af410
void Clear_Formation_Orders_ZV(void* self); // 0x1404f6c60
void Spawn_When_Countdown_Ends_ZV(void* self,void* object); // 0x14071cff0
void End_Render_Frame_ZV(); // 0x140178250
void Remove_Objects_Except_Faction_ZV(void* self,void* faction,std::uint8_t respawn); // 0x1404b7860
void Execute_Story_Media_ZV(void* self); // 0x1404608c0
bool Advance_Evacuation_ZV(void* self,void* state,std::uint32_t* result); // 0x1405cd680
bool Move_Two_Allied_Players_ZV(void* self,void* source); // 0x1406ab200
void End_Ability_Effect_ZV(void* self,void* object,void* target); // 0x140707390
void Move_Group_To_Least_Threat_ZV(void* self); // 0x1406b06f0
bool Fire_Super_Laser_ZV(void* self,void* object,void* target); // 0x140714fa0
void Refresh_Attack_Ability_ZV(void* self,void* object); // 0x140704f50
bool Move_Reference_Group_ZV(void* self,const float* position); // 0x140628820
void Destroy_Object_Manager_ZV(void* self); // 0x14029aaa0
void End_Target_Records_ZV(void* self,void* object,void* target); // 0x1406f5d50
void Create_Player_Space_Weapons_ZV(void* self); // 0x140293d60
std::uint8_t Apply_Player_Buffs_ZV(void* self,void* object,std::uint8_t enabled); // 0x1406f8fb0
void Open_Battle_End_Dialog_ZV(void* self); // 0x140088050
void* Spawn_Special_Weapon_ZV(void* self,void* script,void* args); // 0x1406aa790
void Receive_Object_Array_ZV(void* self,void* generator,std::uintptr_t signal,void* event); // 0x1406a1440
std::uint32_t Initialize_AI_Plan_ZV(void* self,void* input); // 0x1405f7090
std::uint8_t Save_Game_Mode_ZV(void* self,void* output,std::uint8_t componentOnly); // 0x140362f60
void Populate_Fleet_Icons_ZV(void* self,std::int32_t index,std::int32_t category,void* control); // 0x1402efb40
}
