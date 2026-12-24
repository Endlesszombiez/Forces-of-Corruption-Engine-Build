#include "game/behaviors/simple_g/tactical_super_weapon_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"

TacticalSuperWeaponBehaviorClass::TacticalSuperWeaponBehaviorClass() = default;

TacticalSuperWeaponBehaviorClass::~TacticalSuperWeaponBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140429f50, TacticalSuperWeaponBehaviorClass);

void* TacticalSuperWeaponBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14042a4e0, TacticalSuperWeaponBehaviorClass, Get_Behavior_Interface);

const char* TacticalSuperWeaponBehaviorClass::Get_Name() {
    return "TacticalSuperWeaponBehaviorClass";
}
REIMPL_METHOD(0x14042a4d0, TacticalSuperWeaponBehaviorClass, Get_Name);

void TacticalSuperWeaponBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Tactical_Super_Weapon_Data(object);
    // 0x140390ad0 (not recovered) is also run on the object.
    leaf::Ensure_Sub_A8(object);
}
REIMPL_METHOD(0x14042a0a0, TacticalSuperWeaponBehaviorClass, Initialize_Object);

void TacticalSuperWeaponBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // Resets the object's +0x148 record: the pointers at +0x10 and +0x18 and
    // the dword at +0x20. No null check on the record, as in the original.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x148);
    *reinterpret_cast<void**>(record + 0x10) = nullptr;
    *reinterpret_cast<void**>(record + 0x18) = nullptr;
    *reinterpret_cast<std::int32_t*>(record + 0x20) = 0;
}
REIMPL_METHOD(0x14042a680, TacticalSuperWeaponBehaviorClass, Attach_To_Object);

void TacticalSuperWeaponBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // Clears the owner's +0x148 record when its +0x10 pointer is `sender`:
    // the pointer and the dword at +0x20 are zeroed. No null check on the
    // +0x148 record, as in the original.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x148);
    if (*reinterpret_cast<void**>(record + 0x10) == sender) {
        *reinterpret_cast<void**>(record + 0x10) = nullptr;
        *reinterpret_cast<std::int32_t*>(record + 0x20) = 0;
    }
}
REIMPL_METHOD(0x14042a120, TacticalSuperWeaponBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_TacticalSuperWeapon_Behavior() {
    return new TacticalSuperWeaponBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14042a0d0, behaviors::Create_TacticalSuperWeapon_Behavior);
