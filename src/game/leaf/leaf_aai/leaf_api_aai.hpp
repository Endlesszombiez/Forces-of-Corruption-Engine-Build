#pragma once
#include <cstdint>
namespace leaf {
void* Remove_Fleet_Target_AAI(void* self, void* source, void* target); // 0x140431910
void Release_Objects_Of_Type_AAI(void* self, void* type); // 0x1402b3960
bool Dispatch_Mouse_Position_AAI(std::uint32_t event, std::uint32_t packed); // 0x140063290
std::uintptr_t Begin_Behavior_Disable_AAI(void* self, std::uint32_t duration, void* attachment); // 0x140647290
void Update_Battle_Camera_AAI(void* self); // 0x1402ccbf0
}
namespace leaf {
void Ensure_Player_Construction_AAI(void* self); // 0x140281240
bool End_Target_Light_Effect_AAI(void* self,void* object,void* target); // 0x1406fe570
bool Refresh_Command_Bar_AAI(void* self); // 0x1402ea110
}
namespace leaf {
void Execute_Object_Position_Event_AAI(void* self); // 0x14040a3b0
std::uint32_t Update_Movement_Damage_AAI(void* self,void* object,std::int32_t frame); // 0x1406379a0
}
namespace leaf {
std::uintptr_t Dispatch_Tech_Dialog_Event_AAI(void* self); // 0x14011e820
std::uint32_t Initialize_Perception_System_AAI(); // 0x1404753b0
}
namespace leaf {
void Reward_Object_Highlight_AAI(void* self); // 0x14045f3f0
void Update_Beam_Target_AAI(void* self,void* object); // 0x140705e50
bool Apply_Probabilistic_Area_Damage_AAI(void* self,void* object,void* target); // 0x1406fe880
}
namespace leaf {
void Clear_Object_Registry_AAI(void* self); // 0x14029c800
}
namespace leaf {
void Spread_Infection_AAI(void* unused,void* object); // 0x140636ae0
}
namespace leaf {
void Repair_Nearby_Allies_AAI(void* self,void* type); // 0x1404cb6f0
}
namespace leaf {
bool Queue_Path_Avoidance_AAI(void* unused,void* object,void* other); // 0x140685490
}

namespace leaf {
bool Commit_Target_Path_AAI(void* self,void* object,void* target,std::uint8_t toward,std::int32_t kind,std::uint32_t mode); // 0x1405c80e0
}

namespace leaf {
void* Place_Reinforcement_Group_AAI(void* self,std::int32_t id,const float* position,std::uint32_t playerId); // 0x1402bf2d0
}

namespace leaf {
void* Place_Transport_Reinforcement_AAI(void* self,std::int32_t id,const float* position,std::uint32_t playerId,std::uint8_t consume); // 0x1402b5fe0
}
