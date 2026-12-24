#pragma once
#include <cstdint>
namespace leaf {
void Refresh_Linked_Objects_ABA(void* self); // 0x14028c4c0
void Check_Story_Tech_Level_ABA(void* self,const std::int32_t* level); // 0x140454030
void Check_Story_Type_And_Context_ABA(void* self,void* object,void* context); // 0x1404540b0
void Check_Story_Objective_Timeout_ABA(void* self,const float* time,const std::uint8_t* paused); // 0x140455340
void Check_Story_Planet_ABA(void* self,void* planet,void* object); // 0x140454a90
void Check_Story_And_Load_Script_ABA(void* self,void* script,void* object); // 0x140455710
void Check_Story_Victory_ABA(void* self,void* player,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140455a20
void Focus_And_Select_Campaign_Object_ABA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402b04b0
void Start_Event_Hyperspace_ABA(void* self); // 0x1403af090
void Check_Story_Object_Availability_ABA(void* self); // 0x140453ce0
void Check_Story_Unfogged_ABA(void* self); // 0x140454d00
bool Activate_Energy_Weapon_ABA(void* self,void* source,void* target); // 0x1406f9ad0
bool Activate_Area_Disable_ABA(void* self,void* source,void* target); // 0x140711c50
void Clear_Mode_Resources_ABA(void* self); // 0x1404b3350
void Receive_Shield_Signal_ABA(void* self,void* generator,std::int32_t signal,void* data); // 0x1405026e0
void Apply_Projectile_Impact_ABA(void* self,void* object,void* impact); // 0x1404cb070
void* Form_Task_Units_ABA(void* self,void* script); // 0x1406cd5b0
void Update_Energy_Weapon_ABA(void* self,void* source); // 0x1406f9e60
void Restart_Campaign_Battle_ABA(); // 0x1400ef700
void Destroy_Player_Assets_ABA(void* player,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14005fe90
bool Activate_Sabotage_ABA(void* self,void* source,void* target); // 0x1405b1920
void Send_Player_Fleets_ABA(void* self); // 0x1403c4460
void Resolve_Planet_Asset_Ownership_ABA(void* self,void* object); // 0x1402aa8e0
void Show_Campaign_Score_ABA(void* input,std::uint8_t force); // 0x140092bb0
void Render_Campaign_UI_ABA(void* self); // 0x1402ff5a0
void Refit_Task_Units_ABA(void* self,float budget,void* planet,std::int32_t** counts,float scale,std::int32_t divisor); // 0x1406d0680
void Issue_Group_Movement_ABA(void* self,void* wrappers,void* settings,float duration); // 0x1405d4730
void Update_Moving_Pair_State_ABA(void* self); // 0x1406814f0
}
