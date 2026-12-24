#include "game/behaviors/dummies/squadron_dummy_behavior.hpp"

SquadronDummyBehaviorClass::SquadronDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* SquadronDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c26c0, SquadronDummyBehaviorClass, Get_Behavior_Interface);

const char* SquadronDummyBehaviorClass::Get_Name() {
    return "SquadronDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2740, SquadronDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Squadron_Dummy_Behavior() {
    return new SquadronDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c26e0, behaviors::Create_Squadron_Dummy_Behavior);
