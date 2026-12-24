#pragma once
#include <cstdint>
namespace leaf {
void Update_Enabled_Production_AAE(void* self,void* object); // 0x140594400
void Apply_Owner_Damage_AAE(void* self,std::uint32_t cause,float amount,void* source); // 0x140638e70
bool Reinitialize_Render_Resources_AAE(); // 0x14013ee40
bool Remove_Modifier_And_Audio_AAE(void* self,void* source,void* target); // 0x140710670
void Destroy_Movement_Coordinator_AAE(void* self); // 0x1404f6990
std::uint32_t Load_Weather_State_AAE(void* self,void* input); // 0x140468f80
bool Check_Movement_Completion_AAE(void* self); // 0x140410a60
void Create_Object_Highlight_AAE(void* self,const float* translation,std::uint8_t small); // 0x140398860
void Cancel_Ability_Effect_AAE(void* self,void* source,void* target); // 0x1407069e0
void* Create_Composite_Object_AAE(void* registry,void* input,std::int32_t player,const void* position,const void* orientation); // 0x1402bfdd0
void Build_Income_Records_AAE(void* self,void* item,void* input,void* output); // 0x1405f1990
void Execute_Move_Event_AAE(void* self); // 0x1403ae6c0
void Trigger_Ability_Command_AAE(void* self,std::int32_t ability); // 0x14042f460
bool Attach_Scoring_Script_AAE(void* self,const char* name,std::uint8_t fresh,std::uint8_t discard); // 0x1404854e0
std::uint32_t Update_Death_Behavior_AAE(void* self,void* input,std::uint32_t frame); // 0x14058f210
std::uint32_t Update_Fade_Behavior_AAE(void* self,void* input,std::uint32_t frame); // 0x140633330
void* Spawn_Landing_Transport_AAE(void* unused,void* input,std::int32_t player,const float* point,float facing,std::int32_t value,float first,float second,std::uint8_t flag,const char* hint); // 0x1402cb7a0
std::uint32_t Load_Base_Map_AAE(void* self); // 0x140360970
void Handle_Garrison_Signal_AAE(void* self,void* source,std::int32_t signal,std::uintptr_t data); // 0x140443d10
std::uint32_t Update_Sequence_Behavior_AAE(void* self,void* input,std::uint32_t frame); // 0x140492010
void Update_Persisted_Object_AAE(void* self,void* input); // 0x14042df80
void Move_Selected_Behaviors_AAE(void* self,void* target,std::uint8_t initialize,std::uint32_t category); // 0x140738b90
void Execute_Invasion_Event_AAE(void* self); // 0x14048ff50
void Issue_Mouse_Movement_AAE(void* self,const float* point,std::uint8_t queued,std::uint8_t playSound); // 0x14003b360
void Handle_Text_Editor_Event_AAE(void* event); // 0x140120a00
void Update_Formation_Speeds_AAE(void* self); // 0x14041dbb0
}
