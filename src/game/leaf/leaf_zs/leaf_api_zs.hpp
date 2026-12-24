#pragma once
#include <cstdint>

namespace leaf {
bool Advance_Weather_Forward_ZS(void* self); // 0x140468500
std::int32_t Set_Display_Mode_Forward_ZS(std::int32_t width, std::int32_t height, std::int32_t mode); // 0x14013d3e0
void Cancel_Entry_Movement_ZS(void* self); // 0x140427190
std::uintptr_t Save_Player_State_ZS(void* self, void* file); // 0x1402ac160
void Stop_Fighter_Locomotor_ZS(void* self, std::uint8_t stopped); // 0x1405cb020
void Stop_Space_Locomotor_ZS(void* self, std::uint8_t stopped); // 0x1406251d0
std::uintptr_t Update_Ability_Target_ZS(void* self, void* object, void* target); // 0x140707010
bool Complete_Black_Market_Action_ZS(void* self, std::uint32_t buyer_id, float delay, void* respawn); // 0x14061ab60
void Refresh_Object_Attachments_ZS(void* self); // 0x1403952e0
float* Calculate_Formation_Extents_ZS(void* self); // 0x140411640
bool Advance_Locomotor_Position_ZS(void* self); // 0x140646990
bool Begin_Projectile_Launch_ZS(void* self, void* source, void* destination); // 0x140700860
void Remove_Named_Ability_Effect_ZS(void* self, void* source, void* target); // 0x1406fa120
bool Move_Linked_Team_ZS(void* self, const float* point); // 0x1406327d0
void Execute_Group_Attack_ZS(void* self); // 0x140429960
void Execute_Group_Move_Order_ZS(void* self); // 0x140409d30
void Apply_Combat_Modifier_ZS(void* self, void* source, void* target, void* reference); // 0x1407064e0
void Remove_Planetary_Modifier_ZS(void* self, void* source, void* target); // 0x140710880
bool Begin_Transport_Ability_ZS(void* self, void* source, void* target); // 0x14071db50
void Update_Spawn_Ability_ZS(void* self, void* source); // 0x1407128a0
bool Apply_Political_Control_ZS(void* self, void* source, void* target); // 0x14070dc80
std::uint32_t Begin_Credit_Siphon_ZS(void* self, void* source, void* target); // 0x14070e440
void Destroy_Weighted_Objects_ZS(std::int32_t count, void* type, std::int32_t owner, void* respawn); // 0x14052b870
std::uint32_t Create_Fleet_Detail_ZS(void* self, void* source); // 0x1402f1130
void* Assign_Object_Type_ZS(void* self, const void* other); // 0x14036c000
}
