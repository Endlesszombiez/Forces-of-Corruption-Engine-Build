#include "game/behaviors/dummies/land_base_level_component_dummy_behavior.hpp"

LandBaseLevelComponentDummyBehaviorClass::LandBaseLevelComponentDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* LandBaseLevelComponentDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2a30, LandBaseLevelComponentDummyBehaviorClass, Get_Behavior_Interface);

const char* LandBaseLevelComponentDummyBehaviorClass::Get_Name() {
    return "LandBaseLevelComponentDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2ab0, LandBaseLevelComponentDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Land_Base_Level_Component_Dummy_Behavior() {
    return new LandBaseLevelComponentDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2a50, behaviors::Create_Land_Base_Level_Component_Dummy_Behavior);
