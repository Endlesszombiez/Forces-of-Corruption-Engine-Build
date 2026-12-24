#pragma once
#include <cstdint>
namespace leaf {
void Dispatch_Global_Mouse_Command_ABC(std::int32_t command,const float* mouse,void* object,void* ability); // 0x140037cb0
void Refresh_Keyboard_Phase_ABC(std::int32_t phase); // 0x1400ae4d0
void Cancel_Active_Story_Speech_ABC(void* self); // 0x14032e910
std::uintptr_t Handle_State_Change_ABC(void* event); // 0x140347850
void Dispatch_Auto_Resolve_ABC(std::int32_t phase); // 0x140084ab0
void Handle_Planet_Dialog_ABC(void* event); // 0x140085240
void Check_Filtered_Proximity_ABC(void* self,void* object); // 0x140455480
void Update_Highlight_Timers_ABC(void* self,void* object); // 0x140716730
std::uint32_t Update_Attack_Behavior_ABC(void* self,void* object,std::int32_t frame); // 0x14062ee00
}
namespace leaf {
void Open_Land_Keyboard_Options_ABC(); // 0x1400ab7c0
void Open_Space_Keyboard_Options_ABC(); // 0x1400afba0
}
namespace leaf {
void Update_Story_System_ABC(void* self,float elapsed); // 0x1403271d0
void Reset_Planet_State_ABC(void* self,void* object,std::uint8_t notify); // 0x1403f76c0
}
namespace leaf {
void Initialize_Multiplayer_Lobby_ABC(); // 0x14002b800
std::uint32_t Initialize_Display_And_UI_ABC(std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor); // 0x14004df10
}
namespace leaf {
void Set_Keyboard_Binding_ABC(std::int32_t command,const std::uint32_t* binding); // 0x1400add70
}
class ChunkWriterClass;
namespace leaf {
std::uint8_t Save_Game_State_ABC(void* self,ChunkWriterClass* writer,std::uint8_t partial); // 0x14028c900
}
namespace leaf {
void Start_Recorded_Skirmish_ABC(); // 0x1400eed80
void Load_Recorded_Skirmish_ABC(const char* filename); // 0x1400bd380
}
namespace leaf {
void Finish_Galactic_Battle_ABC(void* self,std::int32_t kind,std::int32_t winner); // 0x1402a7580
}
namespace leaf {
std::uint32_t Handle_Mouse_Command_ABC(void* self,std::int32_t event,float* point,std::uint8_t suppressed,std::uint32_t wheel); // 0x140030fc0
}
