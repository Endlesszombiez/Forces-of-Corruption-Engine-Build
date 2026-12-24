#pragma once
// UpgradeDummyBehaviorClass (RTTI name): behavior type id 0x65. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2370).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class UpgradeDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876ee0;
    static constexpr std::uintptr_t kRefCountVTable = 0x140876fb8;
    static constexpr std::uintptr_t kListenerVTable = 0x140876fe0;
    static constexpr std::int32_t kBehaviorType = 0x65;

    // Inlined into the factory in the original.
    UpgradeDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(UpgradeDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2370: the factory registered for this behavior type.
BehaviorClass* Create_Upgrade_Dummy_Behavior();
}  // namespace behaviors
