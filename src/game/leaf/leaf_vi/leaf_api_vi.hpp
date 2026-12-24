#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Build_Runtime_Text_Data_Files_VI(void* self, const char* filename, const void* output_directory, std::uint8_t sort); // 0x1401fb600
void Initialize_Advanced_Options_VI(std::uint8_t flag, void* context, std::int32_t skirmish, std::int32_t position, std::int32_t kind); // 0x1400ea8d0
void Change_Lobby_Player_Type_VI(std::int32_t type, std::int32_t old_type, std::int32_t slot); // 0x14002ba70
void Find_Speech_From_Search_VI(); // 0x1400f9420
void Show_Planet_Corruption_Choices_VI(void* self, void* event); // 0x1403cd000
void Toggle_Game_Options_VI(); // 0x1400a3540
}
