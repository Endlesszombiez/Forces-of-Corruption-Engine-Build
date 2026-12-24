#pragma once
#include <cstdint>

namespace leaf {
// Entry point of 0x14019f6a0 (Resize_Vector3_Vector_CE in leaf_ce.cpp), whose
// definition is in that file's anonymous namespace.
void Resize_Vector3_Vector_CE_Entry(void* self, std::int32_t capacity, bool set_count, bool copy_old);  // 0x14019f6a0
}  // namespace leaf
