#pragma once
#include <cstdint>
namespace leaf {
void Production_Event_YN(void* self); // 0x140346520
void Tutorial_Map_Event_YN(std::int32_t event); // 0x1400ea3a0
void Slice_Dialog_Event_YN(void* event); // 0x1400f53f0
bool Apply_Weapon_Disable_YN(void* self, void* object, void* target); // 0x140712dc0
void Recharge_Starbase_YN(void* self, void* object, void* type); // 0x1405b1d40
void Start_Idle_Animation_YN(void* self, std::uint8_t force); // 0x140569540
void* Get_Next_Starbase_Type_YN(void* self, void* script, void* args); // 0x14069a4e0
void Clear_Locomotor_And_Animate_YN(void* self, std::int32_t force); // 0x14042c920
void Complete_Capture_YN(void* self, void* object, void* target); // 0x14042ecd0
std::uintptr_t Set_Story_Tech_Level_YN(void* self); // 0x140461fc0
bool Update_Turning_Animation_YN(void* self); // 0x1406204f0
std::uint32_t Upload_Mesh_Storage_YN(void* self); // 0x1401887a0
void Warn_Inactive_Superweapon_YN(); // 0x1402f4f30
void Reset_Swept_Bounds_YN(void* self); // 0x1405d8140
std::uintptr_t Start_Game_Mode_YN(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14035cb10
bool Advance_Locomotor_State_YN(void* self, std::uint32_t* status); // 0x14061fc30
bool Apply_Rotation_Ability_YN(void* self, void* object, void* target); // 0x1406eec40
bool Apply_Bone_Ability_YN(void* self, void* object, void* target); // 0x14071ad50
void Open_Load_Game_Dialog_YN(std::uint8_t mode); // 0x1400bbf20
void Refresh_Object_Inspection_YN(); // 0x14010a4a0
void Open_Sound_Audition_YN(); // 0x140058a70
void Finish_Setup_Stage_YN(void* self); // 0x1403bfba0
bool Begin_Victory_YN(void* self, void* record); // 0x140343b90
void* Combine_Geometry_YN(void* objects); // 0x140187650
void Set_Shield_State_YN(void* self, void* object, std::uint8_t enabled, std::uint8_t mode, std::uint8_t force); // 0x14056b540
float Estimate_Production_Time_YN(void* self, void* types, std::uint32_t category, void* output, std::uint8_t existing); // 0x1406639f0
void Sound_Editor_Event_YN(void* event); // 0x1400e60a0
}
