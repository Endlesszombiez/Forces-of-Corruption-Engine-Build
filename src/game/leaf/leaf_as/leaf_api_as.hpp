#pragma once
// Leaf routines in group leaf_as that other recovered code calls directly.
#include <cstdint>

namespace leaf {
// 549490: ignores the first argument; returns object+f0 inner+fc or +0.
float Get_Object_Shield_Amount_AS(void* unused, void* object);
void Clamp_And_Store_F8(std::uintptr_t rcx, void* self, float value);  // 0x14056c1b0
// Exact raw facade for existing owned 0x1405b0140.
std::int32_t Get_Field_11c_Or_90_Entry(void* self, std::uint8_t flag);

}  // namespace leaf
