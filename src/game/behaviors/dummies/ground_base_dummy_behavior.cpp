#include "game/behaviors/dummies/ground_base_dummy_behavior.hpp"

GroundBaseDummyBehaviorClass::GroundBaseDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* GroundBaseDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2590, GroundBaseDummyBehaviorClass, Get_Behavior_Interface);

const char* GroundBaseDummyBehaviorClass::Get_Name() {
    return "GroundBaseDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2610, GroundBaseDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Ground_Base_Dummy_Behavior() {
    return new GroundBaseDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c25b0, behaviors::Create_Ground_Base_Dummy_Behavior);
