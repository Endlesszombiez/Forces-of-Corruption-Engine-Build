#pragma once
// SpecialWeaponSourceDummyBehaviorClass (RTTI name): behavior type id 0x63. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c31d0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SpecialWeaponSourceDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878a90;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878b68;
    static constexpr std::uintptr_t kListenerVTable = 0x140878b90;
    static constexpr std::int32_t kBehaviorType = 0x63;

    // Inlined into the factory in the original.
    SpecialWeaponSourceDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(SpecialWeaponSourceDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c31d0: the factory registered for this behavior type.
BehaviorClass* Create_Special_Weapon_Source_Dummy_Behavior();
}  // namespace behaviors
