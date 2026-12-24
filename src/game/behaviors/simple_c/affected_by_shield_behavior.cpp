#include "game/behaviors/simple_c/affected_by_shield_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"

AffectedByShieldBehaviorClass::AffectedByShieldBehaviorClass() = default;

AffectedByShieldBehaviorClass::~AffectedByShieldBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1405025a0, AffectedByShieldBehaviorClass);

void* AffectedByShieldBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1405026d0, AffectedByShieldBehaviorClass, Get_Behavior_Interface);

std::uint32_t AffectedByShieldBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwards to the original 0x140502f70. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Surface_Effects_ABD(this, object, frame));
}

void AffectedByShieldBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Affected_By_Shield_Data(object);
}
REIMPL_METHOD(0x140502600, AffectedByShieldBehaviorClass, Initialize_Object);

const char* AffectedByShieldBehaviorClass::Get_Name() {
    return "AffectedByShieldBehaviorClass";
}
REIMPL_METHOD(0x1405026c0, AffectedByShieldBehaviorClass, Get_Name);

void AffectedByShieldBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_AffectedByShield_Behavior() {
    return new AffectedByShieldBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140502610, behaviors::Create_AffectedByShield_Behavior);
