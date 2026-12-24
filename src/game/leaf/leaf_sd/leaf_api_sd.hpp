#pragma once
#include <cstdint>

namespace leaf {
bool Has_State_SD(void* self); // 0x14006e1a0
std::int32_t Call_Nt_Power_Information_SD(std::int32_t level, void* input, std::uint32_t input_size, void* output, std::uint32_t output_size); // 0x14012b06d
std::uintptr_t Update_Emitter_Particles_SD(void* self, float delta, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14013be70
std::uint32_t Scan_Global_Word_Table_SD(); // 0x14013f110
void Enable_Global_Flag_SD(); // 0x140195bc0
void Set_Global_Uniform_Quad_SD(float value); // 0x140196fb0
std::uint32_t Save_Current_Dword_SD(void* self); // 0x1401e4030
void* Get_Record32_SD(void* self, std::uint32_t index); // 0x1401faa50
void Set_Pointer_Pair_SD(void* self, void* first, void* second); // 0x14023c980
std::uintptr_t Invoke_Adjusted_Member_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140244d70
bool Pointers_Equal_SD(const void* self, const void* other); // 0x14024ab20
std::uintptr_t Lua_Form_Units_Or_Thread_Active_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140254a4c
void* Delete_Model_From_Subobject_SD(void* self, std::uint32_t flags); // 0x140263cc4
std::uint32_t Get_Table_Dword_SD(void* self, std::int32_t index); // 0x1402813b0
void* Get_Record56_SD(void* self, std::int32_t index); // 0x1402acb60
void Dispatch_Inactive_Selection_SD(void* selection); // 0x140346910
std::uintptr_t Destroy_Model_Component_Virtual_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140350c00
void Clear_Component_Flag40_SD(void* self); // 0x140355170
float Return_Zero_Float_SD(); // 0x14035deb0
void Set_Quad_SD(void* self, const void* value); // 0x140380160
void Set_Dword_Pair_SD(void* self, std::uint32_t first, std::uint32_t second); // 0x1403af450
void* Set_Contained_Float_SD(void* unused, void* object, float value); // 0x1404355f0
std::uint32_t Return_Global_Camera_SD(void* unused, float seconds); // 0x14044d110
void Clear_Name_And_Map_SD(void* self); // 0x1404775c0
std::uint32_t Clear_Triple_SD(void* self); // 0x140557c10
bool Has_Mask_Bits_SD(void* self, std::uint32_t mask); // 0x140583670
std::uintptr_t Query_Locomotor_Default_SD(void* self, std::uintptr_t unused_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405abbf0
std::uintptr_t TaskForce_Set_Single_Ability_Autofire_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f95f8
std::uintptr_t TaskForce_Get_Stage_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9688
bool Get_Object_Output_SD(void* self, void* unused, void** output); // 0x14064dc50
void Set_Plan_Budget_SD(void* self, float value); // 0x1406bd790
float Get_Ratio_SD(void* self); // 0x1406cc0a0
bool Evaluate_Target_Radius_Enabled_SD(void* self, void* context, double* output); // 0x1406d7200
} // namespace leaf
