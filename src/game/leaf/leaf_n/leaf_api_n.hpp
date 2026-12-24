#pragma once
// Leaf routines (src/game/leaf/leaf_n) that other recovered code calls
// directly. Object parameters are untyped; each definition casts to its own
// partial layout struct. Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

bool Heading_Difference_Within(void* first, void* second, float threshold);  // 0x14020af60
void* Copy_Assign_Vector8(void* self, void* source);                         // 0x140212740
void* Copy_Vec3_At_Index(void* self, void* out, std::uint32_t index);        // 0x14022fd40

void Release_Pending_Entries(void* self);  // 0x14022a220

}  // namespace leaf
