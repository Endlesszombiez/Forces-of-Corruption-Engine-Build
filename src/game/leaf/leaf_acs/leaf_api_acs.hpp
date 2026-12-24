#pragma once
#include <cstdint>
namespace leaf {
void* Populate_Map_Choices_ACS(void* output, std::int32_t dialog_id, std::int32_t mode, const char* control_name, std::uint8_t selected); // 0x1400fb950
}
namespace leaf {
void Refresh_Staging_Map_ACS(); // 0x14002bf10
void Open_Save_Replay_Dialog_ACS(); // 0x1400e0ab0
}
namespace leaf {
void Process_Skirmish_Event_ACS(void* event); // 0x1400f2690
}
namespace leaf {
void Open_Skirmish_Staging_ACS(std::uint8_t parent); // 0x1400f1230
}
namespace leaf {
void Close_Battle_End_ACS(); // 0x1400884c0
}
namespace leaf {
void Process_Battle_End_Event_ACS(void* event); // 0x140088af0
}
namespace leaf {
void Process_Buy_Forces_Event_ACS(void* event); // 0x1400ee400
}
namespace leaf {
void Open_Custom_Campaign_ACS(std::uint8_t parent); // 0x1400943c0
}
namespace leaf {
void Close_Single_Player_ACS(); // 0x1400e98e0
void Process_Single_Player_Event_ACS(void* event); // 0x1400e9920
}
