#pragma once

// Entry points of other groups' recovered routines used by leaf_jt.cpp.

#include <cstdint>

namespace leaf {

// 0x1403976f0 (leaf_k.cpp): clamped ratio of a child value, as a float.
float Clamped_Ratio_Of_Child_Value_Entry(void* self);

// 0x140073a50 (leaf_jt.cpp): kind lookup over the owner's two record arrays.
std::int32_t Kind_Slot_Lookup(void* owner, std::int32_t kind, std::int32_t skip_a,
                              std::int32_t skip_b, void** out_record,
                              std::int32_t* out_count);

}  // namespace leaf
