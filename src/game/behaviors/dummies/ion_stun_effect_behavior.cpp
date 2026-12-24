#include "game/behaviors/dummies/ion_stun_effect_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"

IonStunEffectBehaviorClass::IonStunEffectBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

void* IonStunEffectBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2520, IonStunEffectBehaviorClass, Get_Behavior_Interface);

std::uint32_t IonStunEffectBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // Field +0x2a0 of the object (not recovered) goes to 0x140265ae0 as
    // (field, 2, 0) when set. Count_Up follows in every case.
    void* field = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x2a0);
    if (field != nullptr) leaf::Set_Visibility_State_VS(field, std::int32_t{2}, std::int32_t{0});
    Count_Up();
    return kUpdateResult;
}
REIMPL_METHOD(0x14062bba0, IonStunEffectBehaviorClass, Update);

const char* IonStunEffectBehaviorClass::Get_Name() {
    return "IonStunEffectBehaviorClass";
}
REIMPL_METHOD(0x1404c2540, IonStunEffectBehaviorClass, Get_Name);

void IonStunEffectBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // Same field and helper call as Update, then Count_Up.
    void* field = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x2a0);
    if (field != nullptr) leaf::Set_Visibility_State_VS(field, std::int32_t{2}, std::int32_t{0});
    Count_Up();
}
REIMPL_METHOD(0x14062b8d0, IonStunEffectBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_Ion_Stun_Effect_Behavior() {
    return new IonStunEffectBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c24c0, behaviors::Create_Ion_Stun_Effect_Behavior);
