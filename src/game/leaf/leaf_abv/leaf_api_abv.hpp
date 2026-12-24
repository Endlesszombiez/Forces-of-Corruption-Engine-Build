#pragma once
#include <cstdint>

namespace leaf {
void Restore_Campaign_Screen_ABV(void* self); // 0x1402fd330
std::uint32_t Handle_Editbox_Key_ABV(void* self, std::uint64_t key); // 0x1401f4770
std::uint32_t Load_Goal_References_ABV(void* self, void* input); // 0x140722130
void Update_All_Player_States_ABV(void* self); // 0x140297e30
std::uint32_t Execute_Global_Console_Command_ABV(const char* text); // 0x14004f320
}
