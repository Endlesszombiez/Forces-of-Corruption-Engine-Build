#pragma once
// LobbingSuperweaponBehaviorClass (RTTI name): behavior type id 0x37. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x1404ea520).
#include <cstdint>
#include "game/gameobject/behavior_data.hpp"

#include "game/behaviors/behavior.hpp"

class LobbingSuperweaponBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140879e98;
    static constexpr std::uintptr_t kRefCountVTable = 0x140879f70;
    static constexpr std::uintptr_t kListenerVTable = 0x140879f98;
    static constexpr std::int32_t kBehaviorType = 0x37;

    // Inlined into the factory in the original.
    LobbingSuperweaponBehaviorClass();
    ~LobbingSuperweaponBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3.
    void* Get_Behavior_Interface(std::int32_t id) override;
    // Slot 4 (folded return true, 0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5 (folded return 1, 0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7 (shared with 2 behaviors, 0x140491c70 (registered in shared_slots.cpp)); not registered.
    void Initialize_Object(GameObjectClass* object) override { if (object != nullptr) gameobject::Create_Special_Weapon_Data(object); }
    // Slot 8.
    const char* Get_Name() override;
    // Slot 9.
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 10.
    void Reattach_To_Object(GameObjectClass* object) override;
    // Slot 11 (shared with 3 behaviors, 0x1404ea570 (registered in shared_slots.cpp)); not registered.
    void Unknown_Slot_11(GameObjectClass*) override {}
};

static_assert(sizeof(LobbingSuperweaponBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404ea520: the factory registered for this behavior type.
BehaviorClass* Create_LobbingSuperweapon_Behavior();
}  // namespace behaviors
