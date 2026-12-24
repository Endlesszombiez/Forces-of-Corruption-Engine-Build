#pragma once
#include <cstdint>
namespace leaf {
void Clear_Mode_Selection_AAD(void* self); // 0x140036c20
void Refresh_Capture_Owners_AAD(void* self); // 0x1402aafb0
std::uint32_t Probe_Projectile_Position_AAD(void* source,const float* position,void* output); // 0x14054aa30
void Select_Object_And_Layout_AAD(void* self,void* selected); // 0x1402e3200
void* Poll_Group_Move_Result_AAD(void* self); // 0x14073a8d0
void* Delete_Movement_Coordinator_System_AAD(void* self,std::uint32_t flags); // 0x140425d20
void Issue_Space_Degenerate_Move_AAD(void* self,void* target); // 0x1405d2030
void Damage_Contained_And_Owner_AAD(void* self,std::uint32_t cause,float amount,void* source); // 0x1406cbd70
void Transfer_Objects_And_Notify_AAD(void* self,void* transfer); // 0x1406438a0
void Reset_Movement_State_AAD(void* self,void* state); // 0x1405c9d40
void* Create_Attached_Object_AAD(void* self,void* type); // 0x14038d580
void Execute_Position_Order_AAD(void* self); // 0x1403ad100
void Execute_Facing_Order_AAD(void* self); // 0x1403aebb0
void Update_Orbit_And_Damage_AAD(void* unused,void* object,void* state); // 0x14063f730
void Countdown_Area_Damage_AAD(void* self,void* object); // 0x14071c9a0
void Apply_Area_Effect_AAD(void* self,void* object); // 0x1406fbc20
std::uint32_t Update_Death_Motion_AAD(void* self,void* object,std::uint32_t frame); // 0x14058d430
std::uint32_t Load_Evaluator_Directory_AAD(void* self,std::uint8_t reload); // 0x1405e8220
bool Load_Plan_Directories_AAD(void* self,std::uint8_t reload); // 0x1404e7e30
}

namespace leaf {
bool Advance_Cable_Capture_AAD(void* self,void* object); // 0x1406f3800
bool Fire_Weapon_At_Object_AAD(void* unused,void* source,void* target); // 0x140491cd0
}

namespace leaf {
std::uintptr_t Update_Spawn_Approach_AAD(void* self,void* object); // 0x1407141f0
}

namespace leaf {
std::uint32_t Load_Script_Directory_State_AAD(void* self,void* reader); // 0x1405e79d0
void Retreat_Surface_Objects_AAD(void* self,void* planet,std::int32_t owner,std::uint8_t alternate); // 0x1402ba850
}

namespace leaf {
std::uint32_t Update_Crush_Collisions_AAD(void* self,void* object,std::uint32_t frame); // 0x140629fa0
}

namespace leaf {
bool Update_Landing_Motion_AAD(void* self,void* state,std::uint32_t* interval); // 0x140626c80
}

namespace leaf {
void Update_Planet_Rows_AAD(void* self); // 0x1403ea1b0
}
