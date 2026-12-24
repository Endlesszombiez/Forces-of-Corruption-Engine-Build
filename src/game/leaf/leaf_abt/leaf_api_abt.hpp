#pragma once
#include <cstdint>

namespace leaf {
void Update_Game_Object_ABT(void* self, std::uint32_t frame, std::uint8_t animation_only); // 0x1403a6b80
void Create_Object_Ground_Displays_ABT(void* self, void* object); // 0x1403c19c0
std::uint32_t Load_Plan_List_ABT(void* self, void* reader); // 0x140725940
bool Execute_Console_File_ABT(const char* filename); // 0x140060260
void RevealBehavior_Mark_Grid_ABT(void* self, void* object, void* player); // 0x140537390
}
