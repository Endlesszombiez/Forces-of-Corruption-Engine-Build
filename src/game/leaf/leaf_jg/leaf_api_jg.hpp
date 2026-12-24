#pragma once
#include <cstddef>
#include <cstdint>

namespace leaf {
void Notify_Child_If_Flag_38_Via_1403c1f90_Entry(void*,std::int32_t);
// Entry points of group jg that other groups call (see REPORT.txt).
std::uint8_t Bump_Slot_B_Then_Tail_14017fc70(std::uint64_t p1, std::uint64_t p2, std::uint64_t p3,
                                             std::uint64_t p4);  // 0x14013d4e0
std::uintptr_t Forward_To_Child_100_Plus8_Via_14037ce30(void* first, void* self);  // 0x1403a04a0
void Clear_Identity_Map_Node18(void* map);  // 0x140365f10
}  // namespace leaf
