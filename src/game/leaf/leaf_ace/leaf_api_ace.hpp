#pragma once
#include <cstdint>

namespace leaf {
bool Select_All_Goal_Categories_ACE(void* self, void* proposals); // 0x1406c8710
void Remove_IME_Composition_ACE(void* self, void* unused, std::uint8_t discard, std::uint32_t retained); // 0x1401f71d0
void Complete_IME_Composition_ACE(void* self, void* window, std::uint8_t insert); // 0x1401f4370
void Refresh_Object_Tooltip_ACE(void* self, void* object, void* context); // 0x1403b1580
} // namespace leaf
