#pragma once
#include <cstdint>

namespace leaf {
[[noreturn]] void Throw_Container_Length_RX(); // 0x140022630
std::int64_t Pointer_Range_Count_RX(void* self); // 0x1400478c0
std::uint64_t Set_Global_Stage_Transform_RX(std::int32_t stage, std::uint32_t mode, const float* matrix); // 0x14013d880
void Reload_Shaders_If_Enabled_RX(std::uint8_t force); // 0x14013e190
std::int32_t Set_Global_FVF_RX(std::uint32_t format); // 0x140177db0
std::int32_t Set_Effect_Value_RX(void* self, const char* name, const void* data, std::uint32_t bytes); // 0x1401b0200
void Prefetch_If_Enabled_RX(const void* data); // 0x140216820
void* Reset_Thread_Vtable_RX(void* self); // 0x14022e3e0
std::uint32_t Lua_State_Checksum_RX(void* self, std::uint32_t seed); // 0x140243630
std::uintptr_t Lua_Is_Pool_Safe_RX(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14024a10c
std::uintptr_t Xor_Pointer_Cookie_RX(std::uintptr_t value); // 0x14024a890
std::int32_t Evict_Managed_Resources_RX(); // 0x14025fb20
std::uint32_t Set_Global_Byte_Value_RX(std::uint8_t value); // 0x140263290
void Set_Float_Pair_RX(void* self, float first, float second); // 0x140267fe0
void* BaseComponent_Clear_Output_RX(void*, std::uint64_t* output); // 0x14034bdb0
std::int64_t Set_Pointer_Slot_RX(void* self, void* value, std::int32_t index); // 0x140353ad0
void Destroy_Fourth_Color_RX(void*, std::uintptr_t, std::uintptr_t, void* color); // 0x140364ef0
bool Is_Below_Global_Threshold_RX(void* self); // 0x140372210
std::uint32_t Or_Dword_Inputs_RX(void*, const std::uint32_t* first, const std::uint32_t* second); // 0x1403f3780
void* Get_Embedded_Record_RX(void*, void* owner); // 0x1403f8b60
void Set_Global_Pointer_Pair_RX(std::uintptr_t first, std::uintptr_t second); // 0x140463c80
std::uint32_t Get_Nested_Byte_Flag_RX(void* self); // 0x1404f5920
void Set_State_And_Flag_RX(void* self, std::uint32_t state, std::uint8_t flag); // 0x140532620
void Reset_State_Storage_RX(void* self); // 0x140534b10
std::uint64_t Snapshot_Global_Qword_RX(); // 0x14053d520
void Locale_Facet_Add_Ref_RX(void* self); // 0x1405822d0
std::uintptr_t TaskForce_Is_Valid_RX(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f95b0
std::uintptr_t TaskForce_Move_To_RX(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x1405f9640
void Check_Nonnull_Callback_RX(void* self, void* value); // 0x140635590
std::uintptr_t Clear_Perceptual_Player_RX(void* secondary, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1406e1680
std::uintptr_t Activate_Special_Ability_RX(void* self, void* source, void* target, std::uintptr_t pass_r9); // 0x1406f40b0
void* ForceHealing_Deleting_Destroy_Adjusted_RX(void* self, std::uint32_t flags); // 0x1406fb844
bool Evaluate_Visible_Location_RX(void* self, void* context, double* output); // 0x14072de60
} // namespace leaf
