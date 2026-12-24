#pragma once
#include <cstdint>

namespace leaf {
bool State_Matches_Unit_Value(void* self);  // 0x1401e31b0
void Set_Int32_Slot_FM(void* self,std::int32_t index,std::int32_t value); // 0x140203b00
}  // namespace leaf

namespace leaf { bool Roll_Percent_Below_FM(std::uint32_t*,std::int32_t); }
