#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Remove_Contained_From_Object_AAS(void* unused,void* object); // 0x1403f7430
void Reset_Command_UI_Mode_AAS(); // 0x1404b25f0
void Replace_Object_Once_AAS(void* self,void* object); // 0x14070ec20
bool Apply_Projectile_Effect_AAS(void* self,void* source,void* target); // 0x140706bb0
std::uint8_t Queue_Ground_Target_For_Team_AAS(void* self,void* target,void* context); // 0x140630140
bool Spawn_Corruption_Effect_AAS(void* self,void* source,void* target); // 0x14071d370
void Clear_Object_Effects_AAS(void* self,void* source,void* target); // 0x140502ce0
std::uint32_t Confuse_Nearby_Objects_AAS(void* self,void* source,float radius); // 0x140716ef0
void Capture_Nearby_Units_AAS(void* self,void* type); // 0x1404ca020
void* Choose_Order_Target_AAS(void* self,std::uint32_t frame,void** attachment,std::uint8_t* flag,float* rating); // 0x140568a00
bool Transfer_Team_Target_AAS(void* self,void* source,void* context); // 0x1405cb580
std::uint8_t Format_Key_Binding_AAS(const void* binding,void* output); // 0x1400aa720
void Measure_Fill_Rates_AAS(double* output); // 0x140182470
void Issue_Garrison_Or_Select_AAS(void* input); // 0x140346b90
void Process_Surface_Retreat_AAS(void* self,void* source); // 0x1402aa510
void Update_Group_Movement_AAS(void* self); // 0x140422b70
bool Update_Surface_Effect_AAS(void* self,void* source,void* target); // 0x140502770
std::uint32_t Create_Tactical_Markers_AAS(void* self,std::uintptr_t pass_rdx,const float* screen); // 0x140040640
std::uint32_t Update_Transport_Deployment_AAS(void* self,void* input,std::int32_t frame); // 0x140643c30
std::uint32_t Begin_Auto_Combat_AAS(void* self,std::int32_t player); // 0x14060c9e0
std::uintptr_t Decide_Moving_Collision_AAS(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140684f90
void Process_Pending_Spawns_AAS(void* self); // 0x1403fc750
}
