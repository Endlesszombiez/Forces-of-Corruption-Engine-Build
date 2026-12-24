#include "game/behaviors/dummies/ground_structure_dummy_behavior.hpp"

GroundStructureDummyBehaviorClass::GroundStructureDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* GroundStructureDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2910, GroundStructureDummyBehaviorClass, Get_Behavior_Interface);

const char* GroundStructureDummyBehaviorClass::Get_Name() {
    return "GroundStructureDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2990, GroundStructureDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Ground_Structure_Dummy_Behavior() {
    return new GroundStructureDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2930, behaviors::Create_Ground_Structure_Dummy_Behavior);
