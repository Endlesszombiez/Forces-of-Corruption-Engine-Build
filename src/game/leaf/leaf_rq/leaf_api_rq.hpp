#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Path_Object_Signal_RQ(void* self, void* sender, std::uint32_t signal, void* argument); // 0x14050a240
std::uint8_t Save_Path_Pair_RQ(void* self, void* writer); // 0x1406874c0
bool Can_Target_Damaged_Object_RQ(void* self, void* owner, void* target); // 0x14070ca40
bool Evaluate_Remaining_Type_Value_RQ(void* self, void* context, double* result); // 0x140733400
float Get_Active_Hardpoint_Fraction_RQ(void* self); // 0x140396e60
void Select_Weighted_Category_RQ(void* unused, void* type, void* weights, void* values, void* limits, float* best, std::int32_t* selected, void* object, float scale, std::uint8_t unrestricted); // 0x14072b6a0
float* Solve_Motion_Intercept_RQ(void* unused, float* result, void* object, const float* destination, const float* origin, float radius); // 0x140399e20
std::uint8_t Save_Path_Parameters_RQ(void* self, void* writer); // 0x140681210
void Subtract_Type_Category_Value_RQ(void* type, std::int32_t category, void* values, void* modifiers, void* context, std::int32_t key, void* object); // 0x1406bf840
}
