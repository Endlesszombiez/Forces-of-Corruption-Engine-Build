#pragma once
// Leaf group leaf_ae: entry points other groups call.
#include <cstdint>

namespace leaf {
void* Random_Item_From_Table110(void* self); // 0x140405870

bool Ptr_A8_Field_1f0_Equals(std::uint64_t value, void* obj);  // 0x14041cf50

float Remaining_Ratio_Clamped(void* self);  // 0x140498fd0

bool Vec104_Count_Is_One(void* self);  // 0x14041b260
bool Entry58_Matches_Info_C(void* self, void* a, void* b);  // 0x14048e0c0

}  // namespace leaf

namespace leaf {std::uint32_t Production_Group_Count_AE(void* self,std::int32_t group);}
