#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Render_Cube_If_Ready_ZZ(void* self,void* depth,void* scene,const float* position); // 0x14013d340
void Initialize_Barrage_Target_ZZ(void* self); // 0x140429cb0
void Kill_Behavior_Owner_ZZ(void* self); // 0x140638bc0
void Issue_Selected_Object_Order_ZZ(void* self,void* object,std::uint8_t move); // 0x14003bc30
std::uintptr_t Mark_Obstacle_Owner_ZZ(void* self,void* object); // 0x1404f8800
void* Destroy_Movement_Coordinator_ZZ(void* self,std::uint32_t flags); // 0x1404f6a60
std::uint8_t Start_Projectile_Animation_ZZ(void* self,std::uint32_t frame); // 0x14071ed40
void Release_Object_Resources_ZZ(void* self); // 0x14039fc90
void Reset_Tactical_Panel_ZZ(void* self); // 0x1402f8ea0
void Check_Proximity_Death_ZZ(void* self,void* object,std::uint32_t frame); // 0x140637190
void Begin_Control_For_Player_ZZ(void* self,std::int32_t owner); // 0x1405350d0
std::uint32_t Apply_Area_Damage_ZZ(void* self,void* source,float radius); // 0x1406feb50
void Update_Tactical_Panel_Rows_ZZ(void* self); // 0x140300c00
std::uint32_t Move_Away_From_Enemy_ZZ(void* self,void* object,std::int32_t frame); // 0x140628b40
void Cull_Excess_Controlled_Objects_ZZ(void* self); // 0x1403404c0
std::uint32_t Update_Ion_Storm_ZZ(void* self,void* object,std::int32_t frame); // 0x1405495e0
void Copy_Hardpoint_State_ZZ(void* self,void* source,void* target); // 0x14070ec70
std::uint8_t Advance_Ground_Movement_ZZ(void* self); // 0x140645370
std::uint32_t Update_Flying_Movement_ZZ(void* self,void* object,std::int32_t frame); // 0x14063d7f0
std::uint8_t Assassinate_Conflict_Target_ZZ(void* self,void* source,void* context); // 0x1407022c0
void Mark_Terrain_Footprint_ZZ(void* self,void* object); // 0x140628e60
std::uint8_t Start_Battle_Camera_ZZ(void* self,void* game); // 0x14049ebb0
std::uint32_t Apply_Beam_Damage_ZZ(void* self,void* source,void* target); // 0x140705590
void Request_Bombing_Run_ZZ(void* self,std::int32_t player,const float* target); // 0x140492d60
std::uint32_t Activate_Ability_ZZ(void* self,void* script,void* arguments); // 0x140570a50
}
