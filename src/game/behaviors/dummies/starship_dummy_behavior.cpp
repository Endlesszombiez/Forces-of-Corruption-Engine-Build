#include "game/behaviors/dummies/starship_dummy_behavior.hpp"

StarshipDummyBehaviorClass::StarshipDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* StarshipDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2e00, StarshipDummyBehaviorClass, Get_Behavior_Interface);

const char* StarshipDummyBehaviorClass::Get_Name() {
    return "StarshipDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2e80, StarshipDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Starship_Dummy_Behavior() {
    return new StarshipDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2e20, behaviors::Create_Starship_Dummy_Behavior);
