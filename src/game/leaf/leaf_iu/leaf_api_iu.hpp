#pragma once
// Entry points of other groups' routines that group iu calls. Each is a
// one-line forwarder appended to the end of the owning file.
#include <cstdint>

namespace leaf {

// 0x140374310 (leaf_in). Returns the float at +0x3b0 when it is positive,
// otherwise the result of 0x140372560 on the same object.
float Positive_Value_3b0_Or_Scaled_38C_Entry(void* self);  // 0x140374310

// 0x140372400 (leaf_s). Returns min(self->+0x92c, 5) or the count of the object's
// +0xb8 record.
std::uint32_t Capped_Value_92c_Or_Delegate_Entry(void* self, void* object);  // 0x140372400

// 0x140396560 (leaf_ak). Clamped ratio of the float at +0xf8 to the value of the
// reference at +0x298.
float Clamped_Ratio_Of_Ref298_Entry(void* self);  // 0x140396560

bool Tactical_Unit_Clamped_IU(void*,void*,double*);
}  // namespace leaf
