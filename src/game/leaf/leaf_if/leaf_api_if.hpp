#pragma once
// Entry points of leaf_if routines that other code calls directly.
#include <cstdint>

namespace leaf {
bool Has_Two_Lists_Containing_Key_Entry(void* self, std::uintptr_t key);  // 0x1404b82c0 (leaf_ay)
}  // namespace leaf
