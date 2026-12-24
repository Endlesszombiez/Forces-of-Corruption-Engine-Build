#include "game/behaviors/dummies/destroy_after_planetary_bombard_dummy_behavior.hpp"

DestroyAfterPlanetaryBombardDummyBehaviorClass::DestroyAfterPlanetaryBombardDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* DestroyAfterPlanetaryBombardDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c23e0, DestroyAfterPlanetaryBombardDummyBehaviorClass, Get_Behavior_Interface);

const char* DestroyAfterPlanetaryBombardDummyBehaviorClass::Get_Name() {
    return "DestroyAfterPlanetaryBombardDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2460, DestroyAfterPlanetaryBombardDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Destroy_After_Planetary_Bombard_Dummy_Behavior() {
    return new DestroyAfterPlanetaryBombardDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2400, behaviors::Create_Destroy_After_Planetary_Bombard_Dummy_Behavior);
