#pragma once
// Leaf routines in group leaf_ba that other recovered code calls directly.
// Original names are unknown; the definitions are in leaf_ba.cpp.
#include <cstdint>

namespace leaf {

// Calls slot 0x50 (index 10) of the object in the global at 0x140a6d478 with
// the values selected by the byte at 0x140a6d390 and the argument `value`, and
// returns true when the callee's int32 result is 0.
bool Test_Global_Slot50_Result_Is_Zero(std::uint32_t value);  // 0x140177260

// Existing native kind-gated alignment values; binary32 return andstored bits retained.
float Value_If_Kind_Equals_Owner_BA(void* self,void* object); // 0x140370f70
float Value_If_Kind_Differs_From_Owner_BA(void* self,void* object); // 0x140370fa0

}  // namespace leaf

namespace leaf {
std::uint32_t Value_At_Index(void* self, std::int32_t index); // 0x140371ba0
}

namespace leaf {float Scaled_Count_Ratio_BA(void*);}
