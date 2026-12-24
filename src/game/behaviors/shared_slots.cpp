// Behavior slot bodies the linker folded into one copy shared by several
// BehaviorClass-derived classes (identical code in each class's source).
// Each class declares its own override; the shared copy is replaced once
// here, calling the BehaviorClass methods non-virtually where the original
// calls or jumps to them directly.
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

namespace behaviors {

// Slot 9 of 40 behaviors: a jump to BehaviorClass::Attach_To_Object.
void Shared_Attach(BehaviorClass* self, GameObjectClass* object) {
    self->BehaviorClass::Attach_To_Object(object);
}
REIMPL_REPLACE(0x140401da0, Shared_Attach);

// Slot 9 of 3 behaviors: attach, then the base Count_Up called directly.
void Shared_Attach_Count_Up(BehaviorClass* self, GameObjectClass* object) {
    self->BehaviorClass::Attach_To_Object(object);
    self->BehaviorClass::Count_Up();
}
REIMPL_REPLACE(0x14058f870, Shared_Attach_Count_Up);

// Slot 9 of 3 behaviors: attach, then Count_Up through the vtable.
void Shared_Attach_Virtual_Count_Up(BehaviorClass* self, GameObjectClass* object) {
    self->BehaviorClass::Attach_To_Object(object);
    self->Count_Up();
}
REIMPL_REPLACE(0x140628800, Shared_Attach_Virtual_Count_Up);

// Slot 10 of 5 behaviors: a jump to BehaviorClass::Reattach_To_Object.
void Shared_Reattach(BehaviorClass* self, GameObjectClass* object) {
    self->BehaviorClass::Reattach_To_Object(object);
}
REIMPL_REPLACE(0x1403fb000, Shared_Reattach);

// Slot 11 of 3 behaviors: a jump to the empty _guard_check_icall stub.
void Shared_Empty_Slot_11(BehaviorClass* self) {
    (void)self;
}
REIMPL_REPLACE(0x14042a4c0, Shared_Empty_Slot_11);

// Slot 11 of 3 other behaviors: loads Owner into rdx, then jumps to the
// empty stub; no effect.
void Shared_Empty_Slot_11_Owner(BehaviorClass* self) {
    (void)self;
}
REIMPL_REPLACE(0x1404ea570, Shared_Empty_Slot_11_Owner);

// Slot 6 of 4 behaviors: the base update only.
std::uint32_t Shared_Base_Update(BehaviorClass* self, GameObjectClass* object, std::int32_t frame) {
    self->BehaviorClass::Update(object, frame);
    return BehaviorClass::kUpdateResult;
}
REIMPL_REPLACE(0x14042f140, Shared_Base_Update);

// Slot 6 of 5 behaviors: does nothing, not even the base scheduling.
std::uint32_t Shared_Idle_Update(BehaviorClass* self, GameObjectClass* object, std::int32_t frame) {
    (void)self;
    (void)object;
    (void)frame;
    return BehaviorClass::kUpdateResult;
}
REIMPL_REPLACE(0x140622470, Shared_Idle_Update);

// Slot 5 of 3 behaviors: every frame while the owner's flag byte +0x3a1
// has bit 1 set, else every 30 frames. The owner's type is not recovered.
std::int32_t Shared_Owner_Flag_Period(BehaviorClass* self) {
    auto* owner = reinterpret_cast<std::uint8_t*>(self->Owner);
    if (owner != nullptr && (owner[0x3a1] & 2) != 0) return 1;
    return 0x1e;
}
REIMPL_REPLACE(0x140621840, Shared_Owner_Flag_Period);

// Slot 3 of 2 behaviors sharing type id 0x20.
void* Shared_Interface_0x20(BehaviorClass* self, std::int32_t id) {
    return id == 0x20 ? self : nullptr;
}
REIMPL_REPLACE(0x140621860, Shared_Interface_0x20);

// Slot 7 of 4 behaviors: forwards a non-null object to 0x140390830 (not
// recovered).
void Shared_Initialize_Object_A(BehaviorClass* self, GameObjectClass* object) {
    (void)self;
    if (object != nullptr) gameobject::Create_Garrison_Data(object);
}
REIMPL_REPLACE(0x140443690, Shared_Initialize_Object_A);

// Slot 7 of 2 behaviors: forwards a non-null object to 0x140390ed0.
void Shared_Initialize_Object_B(BehaviorClass* self, GameObjectClass* object) {
    (void)self;
    if (object != nullptr) gameobject::Create_Special_Weapon_Data(object);
}
REIMPL_REPLACE(0x140491c70, Shared_Initialize_Object_B);

// Slot 7 of 2 behaviors: forwards a non-null object whose +0xc8 pointer is
// null to 0x1403911a0.
void Shared_Initialize_Object_C(BehaviorClass* self, GameObjectClass* object) {
    (void)self;
    if (object == nullptr) return;
    if (*reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xc8) != nullptr) return;
    gameobject::Create_Transport_Data(object);
}
REIMPL_REPLACE(0x1404f39b0, Shared_Initialize_Object_C);

}  // namespace behaviors
