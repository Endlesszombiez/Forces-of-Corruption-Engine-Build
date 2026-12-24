#include "game/behaviors/simple_b/special_weapon_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

SpecialWeaponBehaviorClass::SpecialWeaponBehaviorClass() = default;

SpecialWeaponBehaviorClass::~SpecialWeaponBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140491ae0, SpecialWeaponBehaviorClass);

void* SpecialWeaponBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140491f50, SpecialWeaponBehaviorClass, Get_Behavior_Interface);

std::uint32_t SpecialWeaponBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: runs the original body (not registered).
    return static_cast<std::uint32_t>(leaf::Update_Sequence_Behavior_AAE(this, object, frame));
}

void SpecialWeaponBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // 0x140491c70: a null object returns; otherwise tail-calls 0x140390ed0 with it.
    if (object != nullptr) gameobject::Create_Special_Weapon_Data(object);
}

const char* SpecialWeaponBehaviorClass::Get_Name() {
    return "SpecialWeaponBehaviorClass";
}
REIMPL_METHOD(0x140491f20, SpecialWeaponBehaviorClass, Get_Name);

void SpecialWeaponBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

void SpecialWeaponBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Special_Weapon_Behavior() {
    return new SpecialWeaponBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140491c80, behaviors::Create_Special_Weapon_Behavior);
