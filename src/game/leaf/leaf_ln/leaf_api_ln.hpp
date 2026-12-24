#pragma once
#include <cstdint>

namespace leaf {
void* RemoteBombAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x140719bd0
bool RemoteBombAbilityClass_Can_Target(void* self, void* source, void* target); // 0x140719e50
void* RepairAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14070c3f0
bool SabotagePoliticalControlAbilityClass_Can_Target(void* self, void* source, void* target); // 0x14070e0b0
void* SensorJammingAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x140718f40
std::uint32_t ServicedAISystemClass_Load(void* self, void* reader); // 0x14064c350
std::uint8_t ServicedAISystemClass_Save(void* self, void* writer); // 0x14064c420
bool ShieldFlareAbilityClass_Activate(void* self, void* source, void* target); // 0x14071c8c0
void* SignalDispatcherClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x140222500
std::uint8_t SpaceAmbushBlockStatus_Save(void* self, void* context, void* writer); // 0x14073ae90
std::uint8_t SpaceMovementBlockStatus_Save(void* self, void* context, void* writer); // 0x140739cd0
bool SpacePlayerPerceptualEvaluatorClass_Evaluate(void* self, void* context, double* value); // 0x1406d3550
void* SpaceShipPerceptualEvaluatorClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1406d1f80
void* SpawnAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14071da80
bool SpawnAbilityClass_Can_Target(void* self, void* source, void* target); // 0x14071e1d0
std::uint8_t SpawnSquadronDataPackClass_Save(void* self, void* writer); // 0x14055ca90
void* SpecialAbilityActionClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14071f220
void* SpecialAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14048ca90
void* StealthAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x140592650
std::uint8_t StoryEventClass_Save(void* self, void* writer); // 0x140462fd0
void* StoryEventConstructLevelClass_Clear(void* self); // 0x140467330
void* StoryEventDestroyClass_Clear(void* self); // 0x1404673b0

// Complete-object destructor exported by leaf_ab for the derived destructor.
void Destroy_GameObjectPerceptualEvaluator_LN_Entry(void* self); // 0x1406d7eb0
}
