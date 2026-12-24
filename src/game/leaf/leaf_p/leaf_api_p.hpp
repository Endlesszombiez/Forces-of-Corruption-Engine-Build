#pragma once
// Leaf routines (src/game/leaf/leaf_p) that other recovered code calls
// directly. Object parameters are untyped; each definition casts to its own
// partial layout struct. Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

float Ability_Recharge_Fraction_Remaining(void* self, std::int32_t index);  // 0x14042f6a0
void Refresh_Int34_From_Slot5(void* self);                                  // 0x1404c3710
bool Pair_List_Contains_Key(void* list, void* key);                         // 0x1404c4e00

float Pair_Span_Over_Global_Divisor(void* pair);  // 0x1404ad310
void Reset_State_If_Last_Item_Unready(void* self);  // 0x140422040

}  // namespace leaf
