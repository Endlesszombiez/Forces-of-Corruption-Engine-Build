#pragma once
#include <cstdint>

namespace leaf {
void Clear_Targeting_Reticles_RV(void* self); // 0x140036cc0
void* Pointer_Array_Element_RV(void* self, std::int32_t index); // 0x140046c40
std::uintptr_t GameMode_Post_Load_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140058000
std::uintptr_t Copy_Bink_To_Texture_RV(void* bink, void* texture); // 0x14013e820
void Pick_Random_Records_If_Present_RV(void* self, void* first, void* second, std::uint8_t state); // 0x14013e930
void Set_Load_Context_RV(void* context); // 0x14017f6b0
std::uintptr_t Get_Render_Interface_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140198410
void* Construct_RefCount_Base_RV(void* self); // 0x1401ba930
bool Equal_Qword_Values_RV(const void* first, const void* second); // 0x140202490
float Get_Indexed_Float_RV(const void* self, std::int32_t index); // 0x140203ac0
std::uintptr_t Remove_Packet_Magic_RV(void* self); // 0x140207450
void Set_Global_Mode_RV(std::uint32_t mode); // 0x14025fb10
void Increment_Enabled_Counter_RV(void* self); // 0x1402d7050
std::uint32_t Add_Dword_Values_RV(void*, const std::uint32_t* first, const std::uint32_t* second); // 0x1402dc740
void Reset_State_Three_RV(void* self); // 0x140355190
void* GameObject_Get_Bounds_From_Cull_RV(void* self); // 0x140395c00
bool Value_At_Least_52_RV(void*, const void* value); // 0x1403d42f0
void Set_Nested_State_RV(void* self, std::uint32_t state); // 0x1403fe710
void Set_Line_Dashes_If_Present_RV(void* self, float length, float gap, float phase); // 0x140428db0
void* Find_Owner_Named_Element_RV(void* self); // 0x1404af360
std::uint32_t Or_Byte_Values_RV(void*, const std::uint8_t* first, const std::uint8_t* second); // 0x1404b6b00
std::uint32_t Clear_Qword_Pair_RV(void* self); // 0x1404bdf30
float Get_Global_Count_As_Float_RV(); // 0x1404c2050
bool Add_Object_To_Grid_RV(void* self, void* object, std::int32_t x, std::int32_t y); // 0x1404fa6d0
bool Set_Dword_Pair_RV(void* self, std::uint32_t first, std::uint32_t second); // 0x1405b06b0
std::uintptr_t TaskForce_Set_Targeting_Priorities_RV(void* self, void* script, void* parameters, std::uintptr_t pass_r9); // 0x1405f9598
std::uintptr_t TaskForce_Get_Total_Health_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9628
std::uintptr_t Evaluate_Player_Visible_RV(void* self, void* context, double* result); // 0x1406d4450
std::uintptr_t Player_Evaluator_Deferred_Update_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1406dfab0
void* Delete_Player_Evaluator_Subobject_RV(void* self, std::uint32_t flags); // 0x1406dfbd8
void* Delete_Combat_Bonus_Subobject_RV(void* self, std::uint32_t flags); // 0x1406f41c0
std::uint64_t Lookup_Owner_Evaluator_RV(void* self); // 0x1407254a0
std::uintptr_t Evaluate_Location_Hidden_RV(void* self, void* context, void* result); // 0x14072d610
} // namespace leaf
