#pragma once
#include <cstdint>

namespace leaf {
bool GalaxyWideUpgradeAbilityClass_Remove(void* self, void* source, void* target); // 0x1406ff8f0
void* GameModeClass_Get_Empty_Bounds(void* self, void* output); // 0x14035e390
void* GameObjectPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags); // 0x1406d7f70
std::uint8_t GameObjectTypeWrapper_Save(void* self, void* context, void* writer); // 0x140606630
bool GarrisonUpgradeAbilityClass_Apply(void* self, void* source); // 0x1406ffc60
bool GarrisonUpgradeAbilityClass_Remove(void* self, void* source); // 0x1406ffe30
void* GenericAttackAbilityClass_Delete(void* self, std::uint32_t flags); // 0x140700080
std::uint8_t GenericSignalBlockStatus_Save(void* self, void* context, void* writer); // 0x1406afb70
std::uint8_t GenericSignalBlockStatus_Load(void* self, void* context, void* reader); // 0x1406afc70
std::uint8_t GiveDesireBlockStatus_Save(void* self, void* context, void* writer); // 0x14069a210
void* HackAbilityClass_Delete(void* self, std::uint32_t flags); // 0x140701240
void HardPointClass_Receive_Signal(void* self, void* sender, std::int32_t signal, void* replacement); // 0x140386a90
std::uint64_t HeroInstantiationMarshallerClass_Evaluate(void* self, std::int32_t index, void* context); // 0x1407271f0
bool HeroProtectionAbilityClass_Can_Target(void* self, void* source, void* target); // 0x140703470
void* HintPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags); // 0x1406de6c0
bool HintPerceptualEvaluatorClass_Evaluate(void* self, void* context, std::uint64_t* output); // 0x1406dee80
void IconComponentClass_Set_Flashing(void* self, std::uint8_t enabled, std::uint8_t mode, std::uint8_t force); // 0x1403513f0
void* InfectionAbilityClass_Delete(void* self, std::uint32_t flags); // 0x1406cc570
bool InfectionAbilityClass_Can_Target(void* self, void* source, void* target); // 0x1406cc810
// Wrapper appended to leaf_kf.cpp for its existing anonymous-namespace routine.
std::uint32_t Walk_Chunks_With_Callback_LF_Entry(void* self, void* context, void* reader); // 0x1407d8fa0
}
