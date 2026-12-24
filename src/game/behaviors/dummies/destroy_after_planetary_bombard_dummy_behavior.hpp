#pragma once
// DestroyAfterPlanetaryBombardDummyBehaviorClass (RTTI name): behavior type id 0x69. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2400).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DestroyAfterPlanetaryBombardDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140877000;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408770d8;
    static constexpr std::uintptr_t kListenerVTable = 0x140877100;
    static constexpr std::int32_t kBehaviorType = 0x69;

    // Inlined into the factory in the original.
    DestroyAfterPlanetaryBombardDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(DestroyAfterPlanetaryBombardDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2400: the factory registered for this behavior type.
BehaviorClass* Create_Destroy_After_Planetary_Bombard_Dummy_Behavior();
}  // namespace behaviors
