#pragma once
#include <cstdint>
namespace leaf {
void Resize_Pair32_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x14002d0e0
void Resize_Pair64_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x14023ac40
void Resize_Indexed_Record_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x140324710
void Resize_Tagged_Pair_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x1404bba90
std::uintptr_t Show_Special_Slot_NQ(void* self); // 0x140462170
std::uint32_t PerceptualEvaluatorClass_Save_NQ(void* self,void* writer,std::uint8_t mode); // 0x14064f020
float Fraction_Matching_Unit_AI_NQ(void* self,std::uint64_t categories,void* target,void* source); // 0x140654940
bool Planet_Force_Ability_Probability_NQ(void* self,void* context,double* output); // 0x1406d9180
std::uintptr_t Update_IME_Selection_NQ(void* self); // 0x1401f6d30
std::uintptr_t TeamTargetingBehaviorClass_Clear_Targets_NQ(void* self,std::uint8_t all); // 0x140565f90
void Prune_Path_Objects_NQ(void* self,void* path); // 0x1406744a0
std::uint8_t Save_Model_Records_NQ(void* self,void* writer,std::uint8_t mode); // 0x1404ebe00
}
