#pragma once
#include <cstdint>
namespace leaf {
void Report_Join_Failure_VK(void* self, std::int32_t reason); // 0x140026a50
void Clear_Listbox_Rows_VK(void* self, std::uint8_t refresh); // 0x1401cdd60
void Advance_Listbox_Reveal_VK(void* self); // 0x1401d1da0
std::uint32_t Load_Planet_Targets_VK(void* self, void* input); // 0x1404e28e0
}
