#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Millisecond_Timer_ME(); // 0x140014290
std::uintptr_t SignalDispatcher_Singleton_Reset_ME(void* self); // 0x140052760
bool D3D_Device_Is_Ready_ME(); // 0x1401768f0
bool alD3dTexture_Save_DDS_ME(void* self,const char* filename); // 0x1401861b0
void* alD3dDepthBuffer_Delete_ME(void* self,std::uint32_t flags); // 0x140198d40
std::int32_t alD3dResolutionConstantsParam_Apply_ME(void* self,void* effect); // 0x1401ad710
std::int32_t alWindBendParam_Apply_ME(void* self,void* effect); // 0x1401ad940
std::int32_t alWindGrassParam_Apply_ME(void* self,void* effect); // 0x1401ada40
std::uintptr_t GUIGadgetCustomImageClass_Apply_Color_ME(void* self); // 0x1401ea9b0
void* WaypointLineSubClass_Delete_ME(void* self,std::uint32_t flags); // 0x140428710
void* TheGameScoringManagerClass_Delete_ME(void* self,std::uint32_t flags); // 0x140485480
void* alExtraRenderPass_Delete_ME(void* self,std::uint32_t flags); // 0x14048a250
std::uintptr_t OutgoingEventQueueClass_Clear_ME(void* self); // 0x1404b3b10
void* InvasionBlockStatus_Delete_ME(void* self,std::uint32_t flags); // 0x140511870
std::uintptr_t HeroClashManagerClass_Remove_ME(void* self,void* clash); // 0x14056cda0
std::uintptr_t SetGUIIndexEventClass_Execute_ME(void* self); // 0x1405b12a0
void* PlanetAITargetLocationClass_Delete_ME(void* self,std::uint32_t flags); // 0x1406654b0
void* LightningEffectBlockStatus_Delete_ME(void* self,std::uint32_t flags); // 0x1406a5ef0
bool Resolve_Evaluator_Name_ME(void* self); // 0x1406df330
std::uintptr_t RootLookupPerceptualEvaluatorClass_Evaluate_ME(void* self,void* context,void* output); // 0x1406df800
bool EatAttackAbilityClass_Matches_Target_ME(void* self,void* target); // 0x1406f7fb0
bool PlanetIncomeGamblingAbilityClass_Cancel_For_Player_ME(void* self,void* source,void* target,void* player); // 0x1407082b0
float* TacticalRegionAITargetLocationClass_Get_Bounds_ME(void* self,float* bounds); // 0x1407254f0
}
