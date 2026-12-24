#pragma once
#include <cstdint>

namespace leaf {
float MovingVsMovingCollisionClass_Get_Speed(void* self, void* object, std::uint8_t* flag); // 0x140680d00
void* NeutralizeHeroAbilityClass_Delete(void* self, std::uint32_t flags); // 0x140615c50
void* PacketClass_Assign(void* self, void* source); // 0x14023be40
void PlanInstantiationMarshallerClass_Check_Requirements(void* self, void* plan); // 0x14072a060
void* PlanetAITargetLocationClass_Get_Name(void* self, void* out); // 0x140665690
bool PlanetDestructionAbilityClass_Can_Target(void* self, void* source, void* target); // 0x1407079c0
bool PlanetEnemyForcePerceptualEvaluatorClass_Contains_Force(void* self, void* forces, void* player); // 0x1406de230
bool PlanetFriendlyForcePerceptualEvaluatorClass_Contains_Force(void* self, void* forces, void* player); // 0x1406de2d0
void* PlanetIncomeBonusAbilityClass_Delete(void* self, std::uint32_t flags); // 0x140707ac0
bool PlanetIncomeBonusAbilityClass_Remove(void* self, void* source, void* target); // 0x140708020
bool PlanetIncomeGamblingAbilityClass_Remove(void* self, void* source, void* target); // 0x140708330
void* PlanetReachabilityClass_Delete(void* self, std::uint32_t flags); // 0x140663720
void PlanetaryBehaviorClass_Remove_Duplicate_Keys(void* self, void* object); // 0x1403f7b70
void* PlayerPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags); // 0x1406dfc80
std::uint32_t PlayerWrapper_Load(void* self, void* context, void* reader); // 0x140602580
std::uint32_t PositionWrapper_Load(void* self, void* context, void* reader); // 0x14060f090
void PotentialPlanClass_Receive_Signal(void* self, void* generator, std::int32_t signal); // 0x1406c2280
bool ProduceObjectClass_Load(void* self, void* context, void* reader); // 0x1406965d0
bool ProductionInstantiationMarshallerClass_Update_Counters(void* self, std::int32_t index, void* plan); // 0x140726390
std::uint8_t ProjectileDataPackClass_Save(void* self, void* writer); // 0x14055b980
void* RadioactiveContaminateAbilityClass_Delete(void* self, std::uint32_t flags); // 0x1407124e0
float ReinforcementInstantiationMarshallerClass_Evaluate(void* self, std::int32_t index, void* plan); // 0x1407276a0
std::int32_t Index_Result_Minus_Clamped_Entry(void* self, std::int32_t index); // 0x1402acb10
}
