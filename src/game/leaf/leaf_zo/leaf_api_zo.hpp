#pragma once
#include <cstdint>
namespace leaf {
bool Has_Particle_Instances_ZO(void* self); // 0x14013c680
std::int32_t Recreate_Render_Device_ZO(); // 0x140176560
std::int32_t Set_Render_Mode_ZO(std::uint32_t mode); // 0x1401787c0
std::uintptr_t Validate_Reduce_Production_Time_ZO(void* self); // 0x14070bc30
std::uint32_t Save_Production_List_ZO(void* self, void* writer); // 0x140725ac0
void Rename_Command_Label_ZO(void* self, const void* key, const void* name); // 0x14032ad10
void Flash_Matching_Command_ZO(void* self, std::int32_t category, void* type); // 0x1402f5a50
bool Begin_Render_Frame_ZO(void* target, void* depth, std::uint8_t clear, std::uint8_t color, std::uint8_t stencil, std::uint32_t face); // 0x140178060
void* Path_Facing_Angles_ZO(void* self, void* output, void* path, const float* position); // 0x140645690
void Queue_Fleet_Move_ZO(void* self, void* fleet, void* destination, std::uint8_t sound); // 0x14003bf20
std::uint8_t Save_Story_State_ZO(void* self, void* writer); // 0x14032b380
std::uintptr_t Start_Command_Timer_ZO(void* self); // 0x140280c50
void Initiate_Land_Invasion_ZO(void* self, std::uint32_t planet, const void* units, std::int32_t attacker, std::int32_t defender, const char* name, std::uint8_t prepend); // 0x1402b0520
void On_Planet_Build_Event_ZO(void* self, void* sender, std::int32_t event, void* data); // 0x14053c4f0
std::uintptr_t Update_Land_Retreat_ZO(void* self, std::int32_t frame); // 0x140535b40
void Refresh_Object_Icon_List_ZO(void* self); // 0x140318720
}
