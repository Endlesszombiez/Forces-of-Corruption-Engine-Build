#pragma once
#include <cstdint>

namespace leaf {
void Run_Steam_Callbacks_SC(); // 0x14006bdd0
void Clamp_Global_Word_Limit_SC(std::int32_t limit); // 0x14013f0f0
std::uintptr_t Forward_Global_Render_Object_SC(void* object, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140177dd0
void* Delete_Texture_From_Interface_SC(void* self, std::uint32_t flags); // 0x14018df68
void Mark_Render_State_Dirty_SC(); // 0x140195bb0
bool Is_Float_Range_Unordered_Or_Ascending_SC(void* self); // 0x1401b2280
std::uintptr_t Hide_Gadget_Frame_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1401dfff0
void* Get_Record32_SC(void* self, std::uint32_t index); // 0x1401faa30
std::uintptr_t Invoke_Owned_Callback_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14024a560
bool Pointer_Precedes_SC(std::uintptr_t left, std::uintptr_t right); // 0x14024a880
std::uintptr_t Invoke_Lua_Thread_Slot_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140254a40
void Set_Quad16_SC(void* self, const void* value); // 0x14025be40
void* Set_Indexed_Dword_SC(void* self, std::int32_t index, std::uint32_t value); // 0x140288800
void Set_Shifted_Flag_SC(void* self, std::uint8_t value); // 0x14034cda0
void Set_Flag_Eight_SC(void* self); // 0x140355180
std::uint32_t Compare_Global_Threshold_SC(void* self); // 0x140375260
bool Has_Nonnegative_Index_SC(void* self); // 0x140380b60
void Throw_Length_Error_SC(); // 0x1403f2db0
void Increment_Owned_Garrison_SC(void* self); // 0x140444aa0
bool Reset_Global_Mode_SC(); // 0x14044b120
std::uint64_t Find_Global_Named_Value_SC(const void* key); // 0x140474c40
std::uint64_t Get_Obfuscated_Id_SC(void*, const void* object); // 0x1404d2930
void* Set_Indirect_Pointer_SC(void*, void* object, void* value); // 0x1404f45c0
std::uint32_t Is_State_One_SC(void* self); // 0x1405823d0
std::uint32_t Set_Owner_Flags_SC(void* self, std::uint32_t flags, std::uint8_t recompute); // 0x14059f4b0
std::uintptr_t Activate_Task_Force_Ability_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f95ec
std::uintptr_t Release_Task_Force_Movement_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f967c
void* Set_Owned_Byte_SC(void* self, std::uint8_t value); // 0x140638420
void Set_Owned_Record_Float_SC(void* self, float value); // 0x1406bd600
bool Evaluate_Land_Visible_SC(void* self, void* context, double* output); // 0x1406d5750
bool Evaluate_Target_Radius_Clear_SC(void* self, void* context, double* output); // 0x1406d71f0
void Clear_Record_Pointer_SC(void* self); // 0x1407246d0
std::uintptr_t Evaluate_Tactical_Player_Slot_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1407347c4
} // namespace leaf
