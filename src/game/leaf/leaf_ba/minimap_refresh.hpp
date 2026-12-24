#pragma once
#include <cstdint>

namespace leaf {
// Forward to the existing owner, preserving both child-pointer reads.
std::uint64_t Forward_Inner_Then_Tail_BA_Entry(void** self, std::uintptr_t rdx, std::uintptr_t r8, std::uintptr_t r9); // 0x140358610
void Set_Target_Byte_134_BA_Entry(void* self, std::uint8_t value); // 0x140358e90
}
