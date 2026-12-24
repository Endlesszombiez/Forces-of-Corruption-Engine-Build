#pragma once
#include <cstdint>
#include "game/lua/script/lua_script.hpp"
namespace leaf {
bool Compare_Priority_SF(const void* lhs, const void* rhs); // 0x14010c330
std::uint32_t Force_Model_Child_Visibility_SF(void* self); // 0x14012dee0
void Dirty_Render_Pointer_If_Present_SF(void* self); // 0x14013d800
void Set_Primary_Device_Gamma_SF(float gamma); // 0x14013f310
bool Render_Resource_Is_Available_SF(std::uint32_t kind); // 0x14013f430
void* Initialize_Default_Pair_SF(void* self); // 0x14015d850
std::uintptr_t Effect_Get_Value_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14018ce90
bool Has_Multiple_Items_SF(const void* self); // 0x14019dc10
std::int64_t Set_Indexed_Weight_SF(void* self, std::int32_t index, float value); // 0x140203c20
void* Copy_Referenced_Member_SF(void* self, void* destination); // 0x1402647e0
std::uint32_t Clear_State_Value_SF(void* self); // 0x140286350
std::uintptr_t BaseComponent_Destroy_SF(void* self); // 0x14034a770
std::uint32_t Get_State_Bit_Six_SF(const void* self); // 0x14034ce10
float Get_Resource_Value_SF(void*, const void* holder); // 0x1404327a0
std::uintptr_t AIPerception_Post_Load_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1404d9fb0
void* AITargetPerceptionNode_Delete_Adjusted_SF(void* self, std::uint32_t flags); // 0x1404db048
std::uint32_t Schedule_AI_System_SF(void* self); // 0x1404e4510
std::uintptr_t Targeting_Force_Update_SF(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405688e0
luascript::LuaTable* Guard_Target_Mode_Two_SF(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* args); // 0x140579da0
bool Is_Enabled_SF(const void* self); // 0x1405d9e00
std::uintptr_t Clear_Global_Resource_Hash_SF(); // 0x1405f3420
void* Find_Global_Child_SF(const void* self); // 0x1405f55e0
std::uintptr_t TaskForce_Get_Units_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9610
std::int64_t TaskForce_Get_Unit_Count_SF(const void* self); // 0x1405fca10
std::uintptr_t Clear_Movement_Threshold_SF(void* self); // 0x1406360b0
void* Combatant_Get_Object_Link_SF(const void* self); // 0x140638930
std::uintptr_t Combatant_Check_State_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140638af0
void Invalidate_Generation_SF(void* self); // 0x1406491f0
bool Compare_Score_Descending_SF(const void* lhs, const void* rhs); // 0x1406b5fa0
void* Initialize_Negative_Pair_SF(void* self); // 0x1406cc2c0
void* GameObjectPerceptualEvaluator_Delete_Adjusted_SF(void* self, std::uint32_t flags); // 0x1406d7f64
std::uintptr_t Evaluate_Location_Without_Flag_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t); // 0x14072d5d0
} // namespace leaf
