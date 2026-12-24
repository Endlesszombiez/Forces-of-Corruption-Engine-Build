#include "game/behaviors/dummies/upgrade_dummy_behavior.hpp"

UpgradeDummyBehaviorClass::UpgradeDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* UpgradeDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2350, UpgradeDummyBehaviorClass, Get_Behavior_Interface);

const char* UpgradeDummyBehaviorClass::Get_Name() {
    return "UpgradeDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c23d0, UpgradeDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Upgrade_Dummy_Behavior() {
    return new UpgradeDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2370, behaviors::Create_Upgrade_Dummy_Behavior);
