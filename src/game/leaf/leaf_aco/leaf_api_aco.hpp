#pragma once
#include <cstdint>

namespace leaf {
void Drag_Fleet_Unit_Callback_ACO(void* source, void* destination, void* context); // 0x140347ac0
void Update_Command_Cost_Callback_ACO(void* button); // 0x140346d80
void Scale_Child_Particles_ACO(void* self, float scale, std::uint32_t flags); // 0x14013c200
void TaskForce_Receive_Signal_ACO(void* self, void* generator, std::int32_t signal, void* data); // 0x1405fe5d0
void SpaceTaskForce_Receive_Signal_ACO(void* self, void* generator, std::int32_t signal, void* data); // 0x1406e8370
void GalacticTaskForce_Receive_Signal_ACO(void* self, void* generator, std::int32_t signal, void* data); // 0x1406cf810
void LandTaskForce_Receive_Signal_ACO(void* self, void* generator, std::int32_t signal, void* data); // 0x1406ed230
std::uint8_t Load_Ability_Micro_Chunks_ACO(void* self, void* reader); // 0x14055e7c0
std::uint8_t SpecialAbilityDataPack_Load_ACO(void* self, void* reader); // 0x14055e380
std::uint32_t ProjectileBehavior_Update_ACO(void* self, void* object, std::uint32_t frame); // 0x1404ce6a0
}
