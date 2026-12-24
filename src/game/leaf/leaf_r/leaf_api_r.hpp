#pragma once
// Leaf routines in group leaf_r that other recovered code calls directly.
// Object parameters are untyped; the definition casts to its own partial
// layout struct (see leaf_r.cpp). The original name is unknown.
#include <cstdint>

namespace leaf {

// Separating-axis style test along `direction` (x, y floats). Projects both
// objects' extents through 0x14020d140 and returns false when the projected
// offset between their floats at +0x10/+0x14 lies outside the summed extents.
bool Separating_Axis_Test(void* first, void* second, const float* direction);  // 0x14020d710

void Set_Stream_Sample_Volume_Pan(void* stream, float volume, float pan); // 0x14021d460

// Signed counts at +0x5c/+0x24 are nonpositive and byte +0x20 is exactly one.
bool Counts_Clear_And_Flag20_Set_R(void* self); // 0x140342dc0

}  // namespace leaf

namespace leaf {void Store_Record_Via_Field_C8_R(void*,std::int32_t,const void*);}
