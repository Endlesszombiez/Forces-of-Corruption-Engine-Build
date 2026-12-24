#pragma once
namespace leaf {
void Store_Packed_Rgb_Color_Components(const float* rgb); // 0x14013cf40
}

#include <cstdint>
namespace leaf {
// Native facade; all current callers discard the prior byte value.
std::uint32_t Take_Value_90_And_Mark_Q(void*,std::int32_t,const void*);
}
