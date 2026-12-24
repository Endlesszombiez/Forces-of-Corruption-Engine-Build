#pragma once
#include <cstdint>

namespace leaf {
void Add_Object_Name_Tooltip_ACB(void* self, void* tooltip, void* object); // 0x14039d8f0
std::uint32_t Load_AI_Goal_System_ACB(void* self, void* reader); // 0x1406ca4a0
void Handle_Tutorial_Dialog_ACB(void* event); // 0x1401243f0
bool Handle_Demo_Key_ACB(void* self, std::int32_t key); // 0x140022d80
void Handle_Quit_Confirmation_ACB(std::int32_t choice); // 0x140124730
} // namespace leaf
