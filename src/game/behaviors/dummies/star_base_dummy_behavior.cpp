#include "game/behaviors/dummies/star_base_dummy_behavior.hpp"

StarBaseDummyBehaviorClass::StarBaseDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* StarBaseDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2620, StarBaseDummyBehaviorClass, Get_Behavior_Interface);

const char* StarBaseDummyBehaviorClass::Get_Name() {
    return "StarBaseDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c26a0, StarBaseDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Star_Base_Dummy_Behavior() {
    return new StarBaseDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2640, behaviors::Create_Star_Base_Dummy_Behavior);
