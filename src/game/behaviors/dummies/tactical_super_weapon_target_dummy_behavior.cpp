#include "game/behaviors/dummies/tactical_super_weapon_target_dummy_behavior.hpp"

TacticalSuperWeaponTargetDummyBehaviorClass::TacticalSuperWeaponTargetDummyBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

void* TacticalSuperWeaponTargetDummyBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2190, TacticalSuperWeaponTargetDummyBehaviorClass, Get_Behavior_Interface);

const char* TacticalSuperWeaponTargetDummyBehaviorClass::Get_Name() {
    return "TacticalSuperWeaponTargetDummyBehaviorClass";
}
REIMPL_METHOD(0x1404c2210, TacticalSuperWeaponTargetDummyBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Tactical_Super_Weapon_Target_Dummy_Behavior() {
    return new TacticalSuperWeaponTargetDummyBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c21b0, behaviors::Create_Tactical_Super_Weapon_Target_Dummy_Behavior);
