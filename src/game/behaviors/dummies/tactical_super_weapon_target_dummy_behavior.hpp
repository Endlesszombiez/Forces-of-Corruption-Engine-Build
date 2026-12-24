#pragma once
// TacticalSuperWeaponTargetDummyBehaviorClass (RTTI name): behavior type id 0x64. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c21b0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TacticalSuperWeaponTargetDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876c58;
    static constexpr std::uintptr_t kRefCountVTable = 0x140876d30;
    static constexpr std::uintptr_t kListenerVTable = 0x140876d58;
    static constexpr std::int32_t kBehaviorType = 0x64;

    // Inlined into the factory in the original.
    TacticalSuperWeaponTargetDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(TacticalSuperWeaponTargetDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c21b0: the factory registered for this behavior type.
BehaviorClass* Create_Tactical_Super_Weapon_Target_Dummy_Behavior();
}  // namespace behaviors
