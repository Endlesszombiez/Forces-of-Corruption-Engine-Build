#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Handle_Activation_ZX(std::uintptr_t action); // 0x140177350
void Unlock_Object_Orders_ZX(void* unused, void* object, std::uint32_t event); // 0x1406acb80
std::uintptr_t Remove_Plan_Object_ZX(void* self, void* object); // 0x140719840
void Attach_Movement_Order_ZX(void* self,void* object); // 0x1405abac0
void Spawn_Missing_Player_Types_ZX(void* self,void* player); // 0x1402afc10
void Destroy_Filtered_Objects_ZX(void* self,void* filter,std::uint8_t respawn); // 0x1404b7670
std::uint32_t Execute_Named_Ability_ZX(void* self,const char* name,void* target,std::uint8_t enabled); // 0x14037b750
void Move_Group_To_Position_ZX(void* self,const float* position,std::uint8_t clear); // 0x14073bf40
void Update_Weather_Transition_ZX(void* self); // 0x14046a0c0
bool Transfer_Stolen_Vehicle_ZX(void* unused,void* source,void* target); // 0x14063fae0
}
namespace leaf {
void Issue_Garrison_Orders_ZX(void* self,void* object); // 0x140045100
void Move_Group_Direction_ZX(void* self,std::uint8_t clear); // 0x14073b180
void Remove_Plan_Effects_ZX(void* self,void* object,void* target); // 0x140715870
void* Create_Named_Galactic_Fleet_ZX(void* unused,void* type,void* object,std::int32_t owner); // 0x140401660
}
namespace leaf {
void Create_Surface_Effect_ZX(void* self,void* object,std::int32_t index); // 0x1405ee200
void Handle_Player_Ready_Event_ZX(void* event); // 0x140086d40
}
namespace leaf {
bool Create_Movement_Compass_ZX(void* self,const float* start,const float* end); // 0x140040040
std::uint32_t Update_Cash_Point_ZX(void* self,void* object,std::int32_t frame); // 0x140621370
}
namespace leaf {
bool Initialize_Space_Flight_ZX(void* self,void* state,std::uint32_t* result); // 0x140627590
bool Spawn_Projectile_Copy_ZX(void* self,void* source,void* owner,void* target,float spread); // 0x1404cca10
}
namespace leaf {
void Update_Camera_Transition_ZX(void* self,float elapsed); // 0x1402cf2f0
void Finish_Tactical_Construction_ZX(void* self,void* building,void* temporary); // 0x14042e890
}
namespace leaf {
bool Advance_Bomber_Path_ZX(void* self,void* path,std::uintptr_t pass_r8,const float* input,const float* facing,float* position,float* angles); // 0x140645bd0
}
namespace leaf {
std::uint32_t Update_Harass_ZX(void* self,void* object,std::int32_t frame); // 0x14058dd10
}
namespace leaf {
bool Update_Banked_Movement_ZX(void* self); // 0x14063e2b0
}
namespace leaf {
void Populate_Type_Tooltip_ZX(void* self,void* type,std::uint8_t show_cost,void* object); // 0x1402f15d0
}
namespace leaf {
void* Spawn_From_Reinforcement_Pool_ZX(void* self,void* script,void* arguments); // 0x1406aa200
}
namespace leaf {
void Place_Land_Formations_ZX(void* self,void* input,void* ignored_objects); // 0x140439360
}
namespace leaf {
void Update_Fleet_Entry_ZX(void* self,std::int32_t index); // 0x1403eb680
}
