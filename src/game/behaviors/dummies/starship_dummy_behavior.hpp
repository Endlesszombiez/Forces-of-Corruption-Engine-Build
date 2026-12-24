#pragma once
// StarshipDummyBehaviorClass (RTTI name): behavior type id 0x61. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2e20).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class StarshipDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878948;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878a20;
    static constexpr std::uintptr_t kListenerVTable = 0x140878a48;
    static constexpr std::int32_t kBehaviorType = 0x61;

    // Inlined into the factory in the original.
    StarshipDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(StarshipDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2e20: the factory registered for this behavior type.
BehaviorClass* Create_Starship_Dummy_Behavior();
}  // namespace behaviors
