#pragma once
#include <cstdint>
namespace leaf {
void* SteamCallbacksImpl_Delete_MK(void* self,std::uint32_t flags); // 0x14006c4c0
std::uintptr_t alRenderableMesh_Release_Submeshes_MK(void* self); // 0x14014dae0
std::int32_t alD3dTextureEffectParam_Apply_MK(void* self,void* target); // 0x14018c9a0
std::int32_t alD3dCloudTextureEngineParam_Apply_MK(void* self,void* effect); // 0x1401ad140
std::int32_t alD3dFOWTextureEngineParam_Apply_MK(void* self,void* effect); // 0x1401ad590
std::int32_t alLightScaleParam_Apply_MK(void* self,void* target); // 0x1401ad850
std::int32_t alD3dSkyCubeTextureEngineParam_Apply_MK(void* self,void* effect); // 0x1401adb30
void* Find_Locked_Stream_Payload_MK(void* self,void* filter); // 0x14020a090
void* LuaExternalFunction_Delete_MK(void* self,std::uint32_t flags); // 0x1402592b0
std::uintptr_t SimpleSceneClass_Set_Camera_MK(void* self,void* input); // 0x140267f50
std::uintptr_t LandRetreatCoordinatorClass_Reset_Locomotors_MK(void* self); // 0x140535c40
void* ReinforceBlockStatus_Delete_MK(void* self,std::uint32_t flags); // 0x14069fb20
void* ExploreAreaBlockStatus_Delete_MK(void* self,std::uint32_t flags); // 0x1406aff10
std::uintptr_t LandLocationPerceptualEvaluatorClass_Refresh_MK(void* self); // 0x1406d6540
std::uint8_t GalaxyWideUpgradeAbilityClass_Update_MK(void* self,void* object,std::int32_t skipApply,std::int32_t skipRemove); // 0x1406ff7d0
bool RepairAbilityClass_Can_Repair_MK(void* self,void* target); // 0x14070cae0
void* FreeStoreMovementBlockStatus_Delete_MK(void* self,std::uint32_t flags); // 0x14071f690
}
