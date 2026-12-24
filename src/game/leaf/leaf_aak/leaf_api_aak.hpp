#pragma once
#include <cstdint>
namespace leaf {
void Advance_Frame_Time_AAK(); // 0x14025fde0
void* Spawn_Named_Landing_Transport_AAK(void* unused,const char* name,std::int32_t player,const float* point,float facing,std::int32_t value,float first,float second,std::uint8_t flag,const char* hint); // 0x14044af20
bool Can_Target_With_Projectile_AAK(void* unused,void* source,void* target); // 0x140706c80
void Initialize_Mode_Objects_AAK(void* self); // 0x1406905c0
void Apply_AI_Player_Names_AAK(void* objects,void* unused,void* config); // 0x140291d80
void Move_Nearby_Squads_Outward_AAK(void* self); // 0x140621bb0
std::uint32_t Update_Ground_Locomotor_AAK(void* self,void* object,std::uint32_t frame); // 0x140646800
void Trim_Contained_Units_To_Level_AAK(void* self,std::uint32_t level,void* source,std::int32_t category); // 0x1404bb1a0
void* Task_Force_Move_To_AAK(void* self,void* script,void* arguments); // 0x1406cf370
void* Task_Force_Raid_AAK(void* self,void* script,void* arguments); // 0x1406cf590
void Update_Campaign_Camera_Point_AAK(void* self); // 0x1403d1260
void Update_Projectile_Animation_AAK(void* self,std::uint32_t frame); // 0x14071ef10
void Change_Unit_And_Linked_Ownership_AAK(void* unused,void* unit,std::int32_t player,void* effect); // 0x1404ca2f0
bool Activate_Galaxy_Connection_AAK(void* self,void* source,void* target); // 0x1407177a0
bool Rebuild_Movement_Formations_AAK(void* self); // 0x14043e5b0
std::uint32_t Update_Asteroid_Field_Damage_AAK(void* self,void* object,std::uint32_t frame); // 0x140437310
std::uint32_t Update_Space_Locomotor_AAK(void* self,void* object,std::int32_t frame); // 0x140626420
void Update_Spawned_Effect_AAK(void* self,void* object,std::uint32_t frame); // 0x14071e290
bool Advance_Group_Movement_AAK(void* self); // 0x140423070
void Rebalance_Transport_Members_AAK(void* registry,void* objects,void* definition); // 0x1402aea10
bool Take_Control_Of_Target_AAK(void* self,void* source,void* target); // 0x1405b07c0
std::uint32_t Update_Production_Queues_AAK(void* self,void* object,std::uint32_t frame); // 0x140402840
bool Update_Tactical_Markers_AAK(void* self,const float* screen,std::uint8_t force); // 0x140040aa0
}
