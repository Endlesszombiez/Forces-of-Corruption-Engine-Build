#pragma once
// TooltipDummyBehaviorClass (RTTI name): behavior type id 0x68. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2cf0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TooltipDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878808;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408788e0;
    static constexpr std::uintptr_t kListenerVTable = 0x140878908;
    static constexpr std::int32_t kBehaviorType = 0x68;

    // Inlined into the factory in the original.
    TooltipDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
    // Slot 22: linker-folded "return true" (0x14017dc70), not registered.
    bool Unknown_Slot_22() override { return true; }
};

static_assert(sizeof(TooltipDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2cf0: the factory registered for this behavior type.
BehaviorClass* Create_Tooltip_Dummy_Behavior();
}  // namespace behaviors
