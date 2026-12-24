#pragma once
#include <cstdint>
namespace luascript { struct LuaTable; }
namespace leaf {
void Show_Dialog_Box_VC(std::uintptr_t context,const void* caption,const void* left,const void* center,const void* right,const void* text1,const void* text2,const void* text3,const void* custom,std::uint8_t centered); // 0x140099d90
void Refresh_Text_Selection_VC(); // 0x1401229e0
void Show_Lobby_Filter_VC(); // 0x1400c3d40
void Show_Tutorial_VC(const char* text_key,std::uint8_t hide_continue); // 0x140123d70
void Show_Ingame_Chat_VC(); // 0x1400a4730
void Show_Main_Campaign_VC(); // 0x1400c4d90
void Show_Enter_Password_VC(std::uintptr_t context,const void* password); // 0x1400a3db0
bool Capture_Hardware_Profile_VC(void* self); // 0x14025e080
void Show_Auto_Resolve_Results_VC(void* input); // 0x140085050
void Show_IME_Test_VC(); // 0x14012ae70
luascript::LuaTable* Return_Thread_Callstacks_VC(void* unused,void* script); // 0x140254cb0
bool Find_Normalized_Value_VC(void* self,const void* name,void** output); // 0x14046e900
}
