#pragma once
// WeaponBehaviorClass (RTTI name): behavior type id 0x0a. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14054aba0), which
// calls the base constructor inline. Deleting destructor 0x140549e20 (secondary
// thunk 0x140549dfc).
//
// Most of the weapon logic works on the owner's weapon record at owner+0xf0,
// which is not recovered yet. The large overrides are forwarded and not
// registered.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class WeaponBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408995d8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408996b0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408996d8;
    static constexpr std::int32_t kBehaviorType = 0x0a;

    // Inlined into the factory in the original.
    WeaponBehaviorClass();
    ~WeaponBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6 (0x14054d090): large, not recovered yet. Forwarded, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9 (0x14054c210): recovered in weapon_behavior.cpp.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 10 (0x14054ceb0): recovered in weapon_behavior.cpp.
    void Reattach_To_Object(GameObjectClass* object) override;  // slot 10
    // Slot 16 (0x14054abf0): recovered in weapon_behavior.cpp.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // Slot 24 (0x14054ac30): recovered in weapon_behavior.cpp.
    void Count_Up() override;  // slot 24
};

static_assert(sizeof(WeaponBehaviorClass) == 0x40);

namespace behaviors {
// 0x14054aba0: the factory registered for this behavior type.
BehaviorClass* Create_Weapon_Behavior();
}  // namespace behaviors
