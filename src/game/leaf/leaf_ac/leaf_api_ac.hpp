#pragma once
// Leaf routines in group leaf_ac that other recovered code calls directly.
// Shared native entry points retain the recovered ABI contracts.
// Original names are unknown for all of them.
#include <cstdint>

namespace leaf {
std::int32_t Classify_Model_Shadow_AC(void*); // 0x140373ac0; native result is0/1/2.
float Scale_By_Lookup_Or_One(void* self, std::uint64_t arg2);  // 0x1403722a0

std::uint64_t Read_Political_Control_AC(void* type,std::int32_t* out,void* source);

}  // namespace leaf
