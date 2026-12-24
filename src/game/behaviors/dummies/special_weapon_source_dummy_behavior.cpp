#include "game/behaviors/dummies/special_weapon_source_dummy_behavior.hpp"

SpecialWeaponSourceDummyBehaviorClass::SpecialWeaponSourceDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* SpecialWeaponSourceDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c31b0, SpecialWeaponSourceDummyBehaviorClass, Get_Behavior_Interface);

const char* SpecialWeaponSourceDummyBehaviorClass::Get_Name() {
    return "SpecialWeaponSourceDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c3230, SpecialWeaponSourceDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Special_Weapon_Source_Dummy_Behavior() {
    return new SpecialWeaponSourceDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c31d0, behaviors::Create_Special_Weapon_Source_Dummy_Behavior);
