#pragma once
// DestroyAfterBombingRunDummyBehaviorClass (RTTI name): behavior type id 0x66. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c28a0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DestroyAfterBombingRunDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878050;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878128;
    static constexpr std::uintptr_t kListenerVTable = 0x140878150;
    static constexpr std::int32_t kBehaviorType = 0x66;

    // Inlined into the factory in the original.
    DestroyAfterBombingRunDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(DestroyAfterBombingRunDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c28a0: the factory registered for this behavior type.
BehaviorClass* Create_Destroy_After_Bombing_Run_Dummy_Behavior();
}  // namespace behaviors
