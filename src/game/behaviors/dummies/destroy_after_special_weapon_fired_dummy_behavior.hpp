#pragma once
// DestroyAfterSpecialWeaponFiredDummyBehaviorClass (RTTI name): behavior type id 0x67. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c29c0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DestroyAfterSpecialWeaponFiredDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408782e8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408783c0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408783e8;
    static constexpr std::int32_t kBehaviorType = 0x67;

    // Inlined into the factory in the original.
    DestroyAfterSpecialWeaponFiredDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(DestroyAfterSpecialWeaponFiredDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c29c0: the factory registered for this behavior type.
BehaviorClass* Create_Destroy_After_Special_Weapon_Fired_Dummy_Behavior();
}  // namespace behaviors
