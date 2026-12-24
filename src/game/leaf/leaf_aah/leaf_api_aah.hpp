#pragma once
#include <cstdint>
namespace leaf {
void Cull_Excess_Controlled_Objects_AAH(void* self); // 0x1405358f0
bool Reset_Scoring_Player_List_AAH(void* self); // 0x1404868e0
void Reload_Scoring_Script_AAH(void* self,void* names); // 0x1404876e0
std::uint8_t Initialize_Scoring_Script_AAH(void* self); // 0x1404889d0
void Execute_Bombing_Run_Event_AAH(void* self); // 0x1405246d0
std::uint32_t Load_Scoring_Manager_AAH(void* self,void* reader); // 0x140486690
void* Destroy_Land_Mode_AAH(void* self,std::uint32_t flags); // 0x1403b58b0
std::uint32_t Load_Script_References_AAH(void* self,void* reader,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14068f090
bool Queue_Target_Destination_AAH(void* self,void* target,std::uintptr_t auxiliary); // 0x14063d2e0
void Update_Planet_Control_Alpha_AAH(void* self); // 0x1403dda70
void* Query_Group_Empty_AAH(void* self); // 0x14073cae0
void Update_Named_Animation_AAH(void* self,void* object); // 0x140719ee0
void Update_Cable_Ability_AAH(void* self,void* object,std::uint32_t frame); // 0x1406f2d50
bool Apply_Area_Corruption_AAH(void* self,void* object,const float* position); // 0x14071d4a0
void Activate_Self_Destruct_AAH(void* self); // 0x140630950
std::uint32_t Update_Special_Weapon_AAH(void* self,void* object,std::uint32_t frame); // 0x1404ea6f0
std::uint32_t Evaluate_Goal_Context_AAH(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406c47c0
bool Display_Loading_And_Play_Logo_AAH(); // 0x140066140
void Distract_Nearby_Objects_AAH(void* self,void* definition); // 0x1404ca930
void Apply_Area_Ability_AAH(void* self,void* source,void* target); // 0x1406f5550
std::uint8_t Sabotage_Planet_Production_AAH(void* self,void* actor,void* planet); // 0x1405b32c0
void Update_Planet_Corruption_Links_AAH(void* self,void* object,void* data); // 0x1403ff230
void Batch_Registry_Objects_AAH(void* self,std::int32_t mode); // 0x14029dc30
}
