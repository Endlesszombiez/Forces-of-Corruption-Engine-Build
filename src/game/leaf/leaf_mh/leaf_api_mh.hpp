#pragma once
#include <cstdint>
namespace leaf {
bool Expired_Event_Gate_MH(); // 0x1400a2650
std::int32_t Compare_Lobby_Records_MH(void*, void*); // 0x1400c34c0
void Smooth_Animation_State_MH(void*, float); // 0x140173450
void Refresh_Animation_Vectors_MH(void*, std::int32_t); // 0x140174b80
void* alD3dTextureEffectParam_Clone_MH(void*); // 0x14018cd10
void* alD3dTexture2D_Destroy_MH(void*); // 0x14018d890
std::uintptr_t GUIGadgetVScrollbarClass_Update_Images_MH(void*); // 0x1401eca40
std::uint8_t LuaScriptWrapper_Load_MH(void*, void*, void*); // 0x140258820
void* AIGoalTargetPerceptionFunctionNodeClass_Get_Target_Name_MH(void*, void*); // 0x1404dd850
void* DebugTreeItem_Delete_MH(void*, std::uint32_t); // 0x1405f5f40
std::uint32_t AutoResolveClass_Reset_MH(void*); // 0x14060cf30
void* SimpleSpaceLocomotorBehaviorClass_Get_Angles_MH(void*, void*); // 0x140625460
std::uint8_t Load_State_Chunks_MH(void*, void*); // 0x140680f90
bool IncomeStreamAbilityClass_Remove_MH(void*, void*, void*); // 0x140703be0
bool PoliticalControlProtectionAbilityClass_Remove_MH(void*, void*, void*); // 0x140709470
std::uint32_t ReduceProductionPriceAbilityClass_Update_MH(void*, void*, std::int32_t, std::int32_t); // 0x14070a990
std::uint32_t WeatherproofAbilityClass_Remove_MH(void*, void*, void*); // 0x140711a00
void* AIGoalTargetPerceptionNodeClass_Delete_MH(void*, std::uint32_t); // 0x1404db090
std::uintptr_t GalacticPerceptionSystemClass_Clear_MH(void*); // 0x1404e4520
}
