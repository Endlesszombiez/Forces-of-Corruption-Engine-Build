#pragma once
#include <cstdint>
namespace leaf {
bool Read_Settings_MB(void*, void* reader, void* output); // 0x140053b30
std::uintptr_t alD3dEffectInstance_Set_Key_MB(void* self, std::uintptr_t key); // 0x14018b690
void* alD3dTextureEffectParam_Delete_MB(void* self, std::uint32_t flags); // 0x14018c880
void* Probe_Multisample_Pairs_MB(void* self, void* request); // 0x1401a9530
std::uintptr_t GUIGadgetEditboxClass_Reset_Colors_MB(void* self); // 0x1401e5240
std::uintptr_t GUIGadgetFrameClass_Set_Opacity_MB(void* self, float value); // 0x1401f9120
void* Construct_Packet_Queue_MB(void* self); // 0x140208ff0
void* NATUtilsClass_Construct_MB(void* self); // 0x140223000
bool Allocate_Sample_Pool_MB(void* self); // 0x14022a280
void* GetEvent_Pop_MB(void* self, void* script); // 0x14025a190
void* TargetingPrioritySetManagerClass_Delete_MB(void* self, std::uint32_t flags); // 0x140483d80
void SpecialAbilityClass_Visit_Targets_MB(void* self, void* object, std::int32_t force); // 0x14048f1e0
bool StarshipLocomotorBehaviorClass_Set_Destination_MB(void*, const float* position, void* object); // 0x140623530
std::uintptr_t TeamTargetingBehaviorClass_Set_Enabled_MB(void* self, std::uint8_t enabled); // 0x14062f4c0
bool GalaxyWideUpgradeAbilityClass_Apply_MB(void* self, void* object, void* target); // 0x1406ff530
void Begin_Tactical_Selection_MB(void* self); // 0x140039420
void* LocomotorCommonClass_Get_Position_MB(void* self, void* output, std::uint8_t flag); // 0x14042c9f0
}
