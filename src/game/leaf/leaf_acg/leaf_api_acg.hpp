#pragma once
#include <cstdint>

namespace leaf {
void Update_Land_Mode_ACG(void* self, std::int32_t frame); // 0x1403bb440
void Update_Space_Mode_ACG(void* self, std::int32_t frame); // 0x1404d95a0
void Set_IME_Editbox_Text_ACG(void* self, const void* text); // 0x1401f7130
} // namespace leaf
