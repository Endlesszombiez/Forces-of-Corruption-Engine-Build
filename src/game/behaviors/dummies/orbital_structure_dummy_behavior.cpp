#include "game/behaviors/dummies/orbital_structure_dummy_behavior.hpp"

OrbitalStructureDummyBehaviorClass::OrbitalStructureDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* OrbitalStructureDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c27f0, OrbitalStructureDummyBehaviorClass, Get_Behavior_Interface);

const char* OrbitalStructureDummyBehaviorClass::Get_Name() {
    return "OrbitalStructureDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2870, OrbitalStructureDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Orbital_Structure_Dummy_Behavior() {
    return new OrbitalStructureDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2810, behaviors::Create_Orbital_Structure_Dummy_Behavior);
