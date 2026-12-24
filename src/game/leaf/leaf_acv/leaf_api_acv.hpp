#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Load_Player_List_ACV(void* self, void* input, std::uint8_t flags); // 0x140294e30
std::uint32_t Load_Save_Game_ACV(void* self, std::int32_t slot, const char* forced, const char* base); // 0x140052d10
void Load_Quick_Save_ACV(void* self); // 0x1400562c0
void Load_Auto_Save_ACV(void* self); // 0x140055b60
bool Dispatch_Notification_Click_ACV(void* self, std::int32_t event, const float* point); // 0x14004a260
std::uint32_t Handle_Left_Button_Down_ACV(void* window, std::uintptr_t unused, std::uint32_t coordinates); // 0x140063380
void Load_Selected_Save_ACV(); // 0x1400bd960
void Handle_Retry_Dialog_ACV(void* event); // 0x1400dcc40
void Start_Multiplayer_Game_ACV(); // 0x1400c7ca0
void Handle_Connection_Dialog_ACV(void* event); // 0x1400c9900
void Handle_Main_Menu_ACV(void* event); // 0x1400c6590
void Handle_Load_Dialog_ACV(void* event); // 0x1400bc270
bool Handle_Game_Hotkey_ACV(std::int32_t key); // 0x140063f00
bool Handle_Key_Down_ACV(std::int32_t key, std::uint32_t state); // 0x140061fe0
std::intptr_t Main_Window_Procedure_ACV(void* window, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam); // 0x140060c60
}
