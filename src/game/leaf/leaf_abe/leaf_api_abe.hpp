#pragma once
#include <cstdint>
namespace leaf {
void Open_Galactic_Keyboard_Dialog_ABE(); // 0x1400a98d0
void Open_Tactical_Keyboard_Dialog_ABE(); // 0x1400ace60
void Apply_Space_Key_Conflict_ABE(std::int32_t phase); // 0x1400b1210
void Apply_Land_Key_Conflict_ABE(std::int32_t phase); // 0x1400ace30
std::int32_t Resume_And_Take_Pause_Request_ABE(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404ae0d0
std::uintptr_t Enter_Paused_Mode_ABE(); // 0x140347580
void Destroy_Named_Player_Assets_ABE(const char* text); // 0x14005fdb0
std::uint32_t Update_Target_By_Mode_ABE(void* self,void* object,std::int32_t frame); // 0x140633a30
bool Leave_Lobby_ABE(); // 0x1400a7980
}
namespace leaf {
void Mods_Dialog_Event_ABE(void* event); // 0x1400242a0
void Exit_Game_Mode_ABE(std::int32_t requested); // 0x140061e30
bool Update_Cinematic_Completion_ABE(void* self); // 0x1404aaf00
std::uint32_t Load_Selected_Save_ABE(); // 0x1400c0ac0
}
namespace leaf {
void Set_Galactic_Key_Binding_ABE(std::int32_t index,const void* pair); // 0x1400ab020
void Set_Space_Key_Binding_ABE(std::int32_t index,const void* pair); // 0x1400af410
}
namespace leaf {
void Check_Group_Movement_ABE(void* self,void* input); // 0x1405d55f0
}
namespace leaf {
void Multiplayer_Menu_Event_ABE(void* event); // 0x1400cd550
}
namespace leaf {
std::uint32_t Update_Auto_Resolve_ABE(void* self,std::uint8_t force); // 0x14060b930
}
namespace leaf {
bool Load_Map_World_ABE(void* self,void* input,std::uint8_t mode,std::int32_t level,std::uint32_t flags); // 0x1403b8cd0
}
namespace leaf {
void Start_Selected_Skirmish_ABE(); // 0x1400c9e10
}
namespace leaf {
bool Process_Build_Task_ABE(void* self,std::int32_t event,std::int32_t state); // 0x14064aec0
}
namespace leaf {
void Process_Space_Battle_ABE(void* self,void* first,void* second); // 0x1402b92e0
}
