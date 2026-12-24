#pragma once
#include <cstdint>

namespace leaf {
std::uint32_t Read_Parse_Game_Object_Databases_ABX(void* self, const char* filename); // 0x140408830
void Process_Leaving_Players_ABX(std::uint8_t show_menu); // 0x14005f6b0
std::uint32_t Execute_Lazy_Console_Command_ABX(const char* text); // 0x14007e570
void Destroy_Goal_Reference_Storage_ABX(void* self); // 0x140721450
}
