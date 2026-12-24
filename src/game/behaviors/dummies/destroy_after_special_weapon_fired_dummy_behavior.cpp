#include "game/behaviors/dummies/destroy_after_special_weapon_fired_dummy_behavior.hpp"

DestroyAfterSpecialWeaponFiredDummyBehaviorClass::DestroyAfterSpecialWeaponFiredDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* DestroyAfterSpecialWeaponFiredDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c29a0, DestroyAfterSpecialWeaponFiredDummyBehaviorClass, Get_Behavior_Interface);

const char* DestroyAfterSpecialWeaponFiredDummyBehaviorClass::Get_Name() {
    return "DestroyAfterSpecialWeaponFiredDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2a20, DestroyAfterSpecialWeaponFiredDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Destroy_After_Special_Weapon_Fired_Dummy_Behavior() {
    return new DestroyAfterSpecialWeaponFiredDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c29c0, behaviors::Create_Destroy_After_Special_Weapon_Fired_Dummy_Behavior);
