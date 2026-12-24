#include "game/behaviors/dummies/tooltip_dummy_behavior.hpp"

TooltipDummyBehaviorClass::TooltipDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* TooltipDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2cd0, TooltipDummyBehaviorClass, Get_Behavior_Interface);

const char* TooltipDummyBehaviorClass::Get_Name() {
    return "TooltipDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2d50, TooltipDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Tooltip_Dummy_Behavior() {
    return new TooltipDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2cf0, behaviors::Create_Tooltip_Dummy_Behavior);
