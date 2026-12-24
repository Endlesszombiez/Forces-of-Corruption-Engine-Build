#pragma once
#include <cstdint>

namespace leaf {
std::uintptr_t Steam_Callback_Run_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14006c640
void* Find_Owner_Named_Record_SG(void* self); // 0x14006e1f0
std::uintptr_t Invoke_Global_Resource_Index_SG(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14013e770
void Sample_Optional_Mesh_Triangle_SG(void* self, float* position, float* normal, std::uint8_t alternate); // 0x14013e920
bool Check_Global_Kind_SG(std::int32_t kind); // 0x14013f440
bool Effect_Is_State_One_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14018cef0
std::uintptr_t Invoke_Held_Object_Slot12_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1401acee0
std::uint32_t Reset_Owner_Span_SG(void* self, void* first); // 0x1401e3eb0
float Get_Table_Float_SG(void* self, std::int32_t index); // 0x140203aa0
void* Prepend_Node_SG(void* self, void* node); // 0x14023e080
void* Set_Dword_Pair_SG(void* self, std::uint32_t first, std::uint32_t second); // 0x140241820
void* Copy_Owner_Referenced_Record_SG(void* self, void* destination); // 0x140264870
std::int32_t Round_Scaled_Count_SG(void* self, float scale); // 0x14027c9a0
std::uint32_t And_Byte_Values_SG(void*, const std::uint8_t* left, const std::uint8_t* right); // 0x14027f1e0
void Activate_State_Six_SG(void* self); // 0x14029c020
std::uint32_t Destroy_Nested_String_Vector_SG(void* self); // 0x140325ea0
bool Value_At_Least_52_SG(void*, const void* record); // 0x1403d4180
std::uint32_t Get_Owned_Flag_SG(void*, const void* self); // 0x140432c80
void Clear_Global_Object_SG(); // 0x14048f1d0
void Detach_Cell_Element_SG(void* self, void* owner); // 0x1404f9d30
void Advance_Progress_SG(void* self); // 0x1405c4920
std::uintptr_t Collision_Update_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405c80d0
std::uintptr_t TaskForce_Get_Self_Threat_Max_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f961c
void* BlackMarketAbility_Delete_Adjusted_SG(void* self, std::uint32_t flags); // 0x14061a2bc
bool Has_Positive_Count_SG(void* self); // 0x140692d10
std::uint32_t Copy_Record_Value_SG(void* self, const void* source); // 0x1406bdbe0
bool Is_Disabled_SG(void* self); // 0x1406cb8a0
void* Get_Nested_Pointer_SG(void* self); // 0x1406cc0b0
void Evaluator_Gather_Nearby_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1406d7e40
void* PlayerEvaluator_Delete_Adjusted_SG(void* self, std::uint32_t flags); // 0x1406dfbcc
std::uint64_t Find_Owner_Evaluator_SG(void* self); // 0x140724cd0
std::uintptr_t TacticalLocation_Evaluate_Default_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t); // 0x14072d600
} // namespace leaf
