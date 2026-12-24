#pragma once
#include <cstdint>

namespace leaf {
[[noreturn]] void Throw_Vector_Too_Long_RW(); // 0x140022610
void* Construct_Empty_Word_RW(void* self); // 0x14002c400
std::int32_t Find_Owner_String_Index_RW(void* self, const char* key); // 0x14012d2a0
std::uintptr_t End_Scene_RW(); // 0x14013ce40
void Set_Render_Global_RW(std::uint32_t value); // 0x140178470
void Set_Render_Pointer_Dirty_RW(void* value); // 0x14017f6d0
void* Get_Global_Transform_Pointers_RW(std::uint32_t); // 0x14017faf0
std::uint32_t Copy_Texture_Format_RW(void* self, const std::uint32_t* value); // 0x14018cf00
std::uintptr_t Refresh_Texture_RW(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14018df60
std::uintptr_t Commit_Backend_RW(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1401aeef0
void* Copy_Word_RW(void* self, const void* source); // 0x1402024a0
void* Set_Generic_Multi_Linked_List_Vtable_RW(void* self); // 0x14020a960
void* Pointer_Array_Element_RW(void* self, std::int32_t index); // 0x1402126b0
void Prefetch_If_Enabled_RW(const void* pointer); // 0x140216840
void Set_Enabled_Value_RW(void* self, float value); // 0x14021d090
std::uintptr_t End_Scene_Forward_RW(); // 0x14025e3f0
void Set_Owner_Colour_RW(void* self, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a); // 0x140354a90
void Process_Owner_Pending_RW(void*, void* owner); // 0x1403f7440
void* Set_Linked_Scale_RW(void* self, float value); // 0x14042b430
void Set_Options_RW(void* self, std::uint32_t mode, std::uint8_t first, std::uint8_t second); // 0x140436240
float Multiply_Pointed_Floats_RW(void*, const float* a, const float* b); // 0x1404ad990
std::int64_t Set_Indexed_Byte_RW(void* self, std::uint8_t value, std::int32_t index); // 0x1404d9fa0
bool Compare_Record_Value_RW(const void* a, const void* b); // 0x1404e0b40
void Update_Object_Cells_If_Present_RW(void* self, void* object); // 0x1404f90f0
std::uintptr_t Validate_Special_Ability_RW(void* self); // 0x14052c940
void* Decrement_Reference_RW(void* self); // 0x1405822a0
std::uintptr_t Set_Targeting_Stickiness_Threshold_RW(void* self, void* script, void* parameters, std::uintptr_t pass_r9); // 0x1405f95a4
std::uintptr_t Test_Target_Contrast_RW(void* self, void* script, void* parameters, std::uintptr_t pass_r9); // 0x1405f9634
std::uintptr_t Clear_Game_Object_Evaluator_RW(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1406d8240
std::uintptr_t Evaluate_Player_Slot9_RW(void* self, void* context, void* output, std::uintptr_t pass_r9); // 0x1406dfbb8
void* Destroy_Eat_Attack_Secondary_RW(void* self, std::uint32_t flags); // 0x1406f7afc
bool Evaluate_Tactical_Location_RW(void* self, void* context, void* output); // 0x14072de30
bool Evaluate_Tactical_Player_RW(void* self, void* context, void* output); // 0x140735030
} // namespace leaf
