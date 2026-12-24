#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t SpecialAbilityClass_Apply_Mode_Checked_OX(void* self, void* source, void* target); // 0x14048e2d0
std::uintptr_t SpecialAbilityClass_Remove_Mode_Checked_OX(void* self, void* source, void* target); // 0x14048e3e0
bool TeamTargetingBehaviorClass_Member_Heading_Differs_OX(void* self, void* target); // 0x14062ed60
std::uintptr_t Load_Input_Method_Exports_OX(); // 0x1401d3c20
void* Construct_Targeting_HUD_OX(void* self); // 0x14002de90
std::uintptr_t Layout_Two_Component_Rows_OX(void* self, const float* position, void* bundle); // 0x1403db950
void Layout_Inline_Components_OX(void* self, const float* position, void* bundle); // 0x1403dbc00
void Interleave_Formation_Categories_OX(void* self); // 0x1404ff100
bool Evaluate_Location_Protection_OX(void* self, void* context, double* result); // 0x1406d5860
std::uintptr_t Assign_Selection_Group_OX(void* self, std::int32_t group, std::uint8_t activate); // 0x14027fbf0
std::uintptr_t Destroy_Type_Registries_OX(); // 0x14046f8a0
std::uintptr_t Reserve_Object_Records_OX(void* self, std::int32_t capacity, std::uint8_t set_count, std::uint8_t copy); // 0x1403040e0
std::uint64_t Destroy_Primitive_Renderer_Resources_OX(); // 0x14017e8a0
} // namespace leaf
