#pragma once
// Leaf group jn: entry points of this group's routines. Object parameters are
// untyped; the definitions cast them to their own layouts.
#include <cstdint>

namespace leaf {
// Thread-guarded static tables (MSVC function-local static guards).
void* Gated_Vector_Element_JN(void* self, std::uint32_t index);                     // 0x1405c4b80
void* Gated_Switch_Field_JN(void* self, std::uint32_t index);                       // 0x14060f780
void* Gated_Record_Field_JN(void* self, std::uint32_t index);                       // 0x14067bfc0

// Angle residual step and light-effect setup.
void Advance_Angle_Residual_JN(void* self, float delta, float* residual);           // 0x1405c8fb0
void Set_Light_Effect_Triple_JN(void* unused, void* object, const float* triple);   // 0x1405f0330

// Vector storage resets and record helpers.
void Reset_Vector_Records40_JN(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity); // 0x140600aa0
void Reset_Vector_Records16_JN(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity); // 0x14061b2c0
double Average_Matching_Records_JN(void* self, void* key);                          // 0x14068dbd0
void Reset_Dword_Vectors_From_Table_JN(void* self);                                 // 0x1406950f0
void Clear_Owner_Members_JN(void* self);                                            // 0x1406b7bf0
}  // namespace leaf
