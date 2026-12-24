#pragma once
// Leaf routines (src/game/leaf/leaf_k) that other recovered code calls
// directly. Object parameters are untyped; each definition casts to its own
// partial layout struct. Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

float Float_4E8_Per_Count_158(void* self, void* obj);                  // 0x140373630
void* Int_Triple_Table_Get(void* self, void* out, std::int32_t index); // 0x1403742c0
bool Ratio_108_Below_Limit(void* self);                                // 0x140380ad0
bool Ratio_100_Below_Limit(void* self);                                // 0x140380b70

bool Child_Id_Lookup_Then_Check(void* self, void* obj, std::uint8_t use_74);  // 0x14039a4e0
std::uint64_t Tree_Find_Value_Or_Zero(void* self, const void* key_source);  // 0x140331c40

}  // namespace leaf
