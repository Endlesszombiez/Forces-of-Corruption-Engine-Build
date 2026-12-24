#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
std::uint32_t Load_Saved_Property_Chunks_VE(void* self,ChunkReaderClass* reader); // 0x140380c30
void Set_Skirmish_Timer_Slider_VE(); // 0x1400ecda0
void Show_License_Dialog_VE(); // 0x1400bacb0
void Show_Auto_Resolve_Result_VE(void* text); // 0x140086150
void Show_Multiplayer_Dialog_VE(); // 0x1400cd1c0
void Show_Audio_Options_VE(); // 0x140081680
void Update_Sound_Selection_VE(); // 0x1400e8500
}
namespace leaf {
void Update_Movement_Region_VE(void* self,void* target); // 0x140414720
bool Find_Terrain_Graph_Path_VE(void* self,void* unused,void* output); // 0x14067b8a0
}
namespace leaf {
void Refresh_Skirmish_Options_VE(); // 0x1400eba10
}
namespace leaf {
std::uintptr_t Show_Disconnect_Dialog_VE(); // 0x14009ae00
}
namespace leaf {
void Process_Lua_Debug_Message_VE(void* self,void* connection,void* input); // 0x14024cf20
}
