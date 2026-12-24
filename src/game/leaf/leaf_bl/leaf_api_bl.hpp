#pragma once
#include <cstdint>

namespace leaf {
bool Destroy_Pending_Game_Object(void* object); // 0x1400403f0
std::uint32_t Find_Enabled_Entry_Ordinal(void* object, std::int32_t id); // 0x140055650
std::uint64_t Validate_Steam_Id(void* object, const std::uint64_t* id); // 0x14006be20
void Close_Data_Chart_Stats_Dialog(); // 0x140096d20
void Close_Summary_Dialog(); // 0x14009cf60
void Reset_Pause_State_After_Load(); // 0x1400a3c40
void Close_Connection_Dialog_By_Kind(std::int32_t kind); // 0x1400a7890
void Set_Connection_Settings(void* object, const void* settings); // 0x14006e030
void Resume_Global_Sound_State(); // 0x1400a3be0
bool Queue_Clear_Selection_Event(void* object); // 0x14003af30
void Broadcast_Lan_Save_Game_List(); // 0x1400ba2b0
void Poll_Steam_Callbacks(void* object); // 0x14006a1e0
void Close_Dialog_And_Return_To_Menu(); // 0x140093ef0
} // namespace leaf
