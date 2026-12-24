#pragma once
#include <cstdint>
namespace leaf {
void Notify_And_Update_Campaign_Camera_AAT(void* self); // 0x140346a10
void Start_Mode_And_Reset_Sound_AAT(void* self); // 0x1403b7aa0
bool Commit_Reversed_Collision_Path_AAT(void* self,std::uint32_t mode); // 0x140683140
bool Build_Offset_Collision_Path_AAT(void* self); // 0x140682e80
bool Apply_Planet_Owner_Reset_AAT(void* self,void* source,void* target); // 0x1406ef860
void Detach_All_Flagged_Object_Abilities_AAT(void* self); // 0x1404b2c70
std::uint32_t Disable_And_Record_Targets_AAT(void* self,void* source,float radius); // 0x140712190
void Update_Object_Surface_State_AAT(void* self,void* target,float progress); // 0x1405efe50
}
namespace leaf {
std::uintptr_t Add_Planet_Highlight_AAT(void* unused,void* script,void* arguments); // 0x1406a6940
void Reparse_Type_Preserving_Identity_AAT(void* cursor,void* source,void* destination); // 0x140376cc0
void Destroy_Planetary_Behavior_AAT(void* self); // 0x1403f3340
bool Begin_Single_Peer_Collision_Path_AAT(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140681ef0
void Prepare_Tactical_Player_Records_AAT(void* self); // 0x14035d540
}
namespace leaf {
bool Initialize_Space_Mode_AAT(void* self,std::int32_t mode,std::int32_t tactical); // 0x1404d7820
bool Initialize_Land_Mode_AAT(void* self,std::int32_t mode,std::int32_t tactical); // 0x1403b81b0
std::uint32_t Update_Launch_State_AAT(void* self,void* object,std::uint32_t frame); // 0x1405cb830
}
namespace leaf {
void Update_Object_Highlight_AAT(void* self,void* target); // 0x140716850
void Apply_Radius_Behavior_Disable_AAT(void* self,void* definition); // 0x1404d01c0
}

namespace leaf {
void Update_Planet_Production_After_Battle_AAT(void* self,std::int32_t player); // 0x1402bff60
bool Sabotage_Ground_Base_AAT(void* self,void* source,void* target); // 0x1405b2910
}

namespace leaf {
void Destroy_Game_Object_AAT(void* self); // 0x1403893e0
}

namespace leaf {
void* Place_Taskforce_Reinforcements_AAT(void* self,void* script,const float* target,float radius); // 0x1406ed9f0
}

namespace leaf {
void Reload_Changed_Databases_And_Art_AAT(); // 0x140066980
}

namespace leaf {
std::uint32_t Update_Fleet_Travel_AAT(void* self,void* target,std::uint32_t frame); // 0x14056a1e0
}
