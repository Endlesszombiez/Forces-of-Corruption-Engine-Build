#pragma once
#include <cstdint>
namespace leaf {
void Show_Corruption_Dialog_VF(void* self, void* options, std::uint32_t mode, void* planet, std::uint8_t planetary_info); // 0x1403c6eb0
void Load_Planet_Map_Markers_VF(void* self); // 0x1403d4490
void Show_Auto_Resolve_Dialog_VF(std::uint8_t keep_running); // 0x1400a7fb0
void Show_Game_Options_VF(); // 0x1400a2fe0
void* Create_Gui_Gadget_Conversion_VF(); // 0x1401db6f0
void Refresh_Selected_Speech_VF(); // 0x1400f9640
void Notify_Object_Subscription_VF(void* self, void* source, std::uint32_t event); // 0x1406addf0
std::uintptr_t Set_Team_Filtered_Path_VF(void* self, void* input); // 0x14062f8f0
void Parse_Gadget_Group_VF(void* parser, void* owner, void* iterator); // 0x1401deff0
void Limit_Configuration_Player_Slots_VF(); // 0x1400f4cc0
void Receive_Lan_Save_Game_VF(void* player, std::int32_t message, void* text); // 0x1400ba150
void Show_Invade_Planet_Dialog_VF(void* fleet, void* planet); // 0x1400a7aa0
}
