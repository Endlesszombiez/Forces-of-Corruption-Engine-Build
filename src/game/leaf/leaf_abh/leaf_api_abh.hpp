#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Mouse_Right_Down_ABH(void* window, std::uintptr_t unused, std::uint32_t packed); // 0x1400634f0
std::uint8_t Mouse_Left_Up_ABH(void* window, std::uintptr_t unused, std::uint32_t packed); // 0x140063620
std::uint8_t Mouse_Middle_Up_ABH(void* window, std::uintptr_t unused, std::uint32_t packed); // 0x140063a40
std::uint8_t Mouse_Extra_Up_ABH(void* window, std::uintptr_t unused, std::uint32_t packed); // 0x140063ca0
void Read_Space_Key_Binding_ABH(void* event); // 0x1400af360
void Read_Land_Key_Binding_ABH(void* event); // 0x1400ac620
bool Internet_Wait_Event_ABH(void* event); // 0x1400a78e0
}
namespace leaf {
void Galactic_Keyboard_Event_ABH(void* event); // 0x1400a9e70
void Tactical_Keyboard_Event_ABH(void* event); // 0x1400ad400
void Space_Keyboard_Event_ABH(void* event); // 0x1400b0140
}
namespace leaf {
void Load_Map_Event_ABH(void* event); // 0x1400c0860
void Load_Replay_Event_ABH(void* event); // 0x1400c16d0
void Load_Selected_Replay_ABH(); // 0x1400bd1d0
void Commit_Planet_Corruption_ABH(void* self,void* planet,void* data,std::uint32_t frame); // 0x1403fc5b0
}
namespace leaf {
void Update_Projectile_Aim_ABH(void* self,void* object); // 0x1404cf870
void Receive_Lobby_Message_ABH(void* self,void* message); // 0x140078180
}
namespace leaf {
std::uint8_t Save_Game_ABH(void* self,void* unused,const void* title); // 0x1400528b0
void Auto_Save_Game_ABH(void* self); // 0x140055690
}
namespace leaf {
std::uintptr_t Choose_Corruption_Action_ABH(void* self,void* object,void* planet); // 0x14052b160
}
namespace leaf {
void Finish_Battle_ABH(void* self,std::int32_t kind,std::int32_t winner,std::int32_t loser,std::int32_t planetId,std::uint8_t alternate); // 0x14028bf10
}
namespace leaf {
void Open_Battle_Summary_ABH(void* mode,std::uint8_t force); // 0x140087770
}
namespace leaf {
std::uint8_t Initialize_Campaign_ABH(void* self,void* window,void* config,std::int32_t mode,std::int32_t adjustment,const char* faction); // 0x14028dbe0
}
