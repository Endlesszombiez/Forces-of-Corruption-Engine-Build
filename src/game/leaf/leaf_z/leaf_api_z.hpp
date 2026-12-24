#pragma once
// Leaf routines in group leaf_z that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_z.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Returns the id (dword at +0) of the entry at index +0xc4 of the owner's
// pointer array at +0xa8, or -1 when the owner is inactive (+0xc8 or +0xc1
// clear, count at +0x198 below 1, or index negative).
std::int32_t Selected_Entry_Id_Or_Minus1(void* self);  // 0x1401cea90

// Clears the 0x70..0xa4 control block of the object: sets +0x78 to 1 and
// +0x80 to a run-time global, zeroes the other fields it names.
void Init_Object_Fields_70(void* self);  // 0x14023be00

// Index of `value` between the (min, max, step) floats at self+0..+8, as a
// rounded int64: (clamp(value) - min) / step + 0.5, truncated.
std::int64_t Float_Range_Index(void* self, float value);  // 0x140241980

// Returns min + index * step (floats at self+0 and self+8), or 0.0 when its
// magnitude is below step (at self+8).
float Float_Step_Value_Or_Zero(void* self, std::uint32_t index);  // 0x1402419c0

void Init_Version_String_Globals();  // 0x14021dbe0

}  // namespace leaf
