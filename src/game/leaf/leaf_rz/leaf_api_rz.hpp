#pragma once
#include <cstdint>

namespace leaf {
std::int32_t Register_Exit_Callback_RZ(); // 0x1400136a0
void Debug_Printf_RZ(const char*, ...); // 0x140025760
void Throw_Vector_Too_Long_RZ(); // 0x1400501c0
void Stage_SH_Irradiance_RZ(const float* coefficients); // 0x14013d8a0
void Set_Global_Scale_RZ(float scale); // 0x14014ee20
std::int32_t Set_Effect_Vector_RZ(void* self, const char* parameter, const float* vector); // 0x1401b0240
void* Advance_Cursor_RZ(void* self); // 0x1401b48f0
std::uint32_t Get_Global_Low_Ten_Bits_RZ(); // 0x1401d3310
std::uint32_t Return_Zero_RZ(); // 0x14023b630
float Get_Indexed_Float_Step_RZ(void* self, std::uint32_t index, std::int32_t record); // 0x14023bbf0
std::int32_t Get_Closure_Registry_Key_RZ(void* self, void* closure); // 0x1402456f0
std::uintptr_t Forward_Lua_Slot_19_RZ(void* self, void* script, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140254a1c
std::uintptr_t Set_Fill_Rect_Position_RZ(void* self, float x, float y); // 0x140268330
std::uint32_t Add_Counter_RZ(void* self, std::uint32_t amount); // 0x140282180
bool Has_Index_RZ(void* self); // 0x14028ae30
std::uint32_t Return_Camera_To_Current_RZ(void* self, float seconds); // 0x1402cdba0
bool Has_Range_Elements_RZ(void* self); // 0x14037d7e0
std::uintptr_t Disable_And_Remove_Model_RZ(void* self); // 0x14039d6a0
std::uint32_t Copy_Global_Frame_RZ(void* self); // 0x140419f20
void Set_Triple_RZ(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t z); // 0x1404c1cd0
void Set_Flags_RZ(void* self, std::uint8_t first, std::uint8_t second); // 0x1404c1e60
std::uintptr_t Evaluate_Owned_Token_RZ(void* self, void* context, void* output); // 0x1404dd340
bool Add_Object_To_Member_Grid_RZ(void* self, void* object, std::int32_t x, std::int32_t y); // 0x1404fa6e0
void Reset_Reference_RZ(void* self); // 0x140551d40
std::uint32_t Store_Value_Return_Three_RZ(std::uintptr_t, std::uintptr_t, std::uintptr_t value, std::uintptr_t, std::uintptr_t* output); // 0x140582af0
std::uintptr_t Forward_GameObject_Lua_Slot_36_RZ(void* self, void* script, void* args, std::uintptr_t pass_r9); // 0x1405f95c8
std::uintptr_t Forward_GameObject_Lua_Slot_26_RZ(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9658
void Clear_Positive_Gravity_Field_RZ(void* self, void* object); // 0x14061c8d0
void Set_Member_Registry_Scale_RZ(void* self); // 0x140695a10
void Set_Reference_Field_RZ(void* self, void* value); // 0x1406ae690
void* Delete_Hack_Ability_Interface_RZ(void* self, std::uint32_t flags); // 0x140701228
std::uintptr_t Apply_Income_Stream_If_Present_RZ(void* self, void* object, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140704870
std::uintptr_t Create_Evaluator_Diagnostics_RZ(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14072c65c
} // namespace leaf
