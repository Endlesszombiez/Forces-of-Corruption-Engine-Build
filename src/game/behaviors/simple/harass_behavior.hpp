#pragma once
// HarassBehaviorClass (RTTI name): behavior type id 0x41. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14058d8c0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class HarassBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a29b8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a2a90;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a2ab8;
    static constexpr std::int32_t kBehaviorType = 0x41;

    // Inlined into the factory in the original.
    HarassBehaviorClass();
    ~HarassBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    // Slot 5: 0x140436050 "return 30", linker-folded with 10 other behaviors;
    // not registered.
    std::int32_t Get_Update_Period() override { return 30; }
    // Slot 6: 0x14058dd10, not recovered yet.
    const char* Get_Name() override;                           // slot 8
};

static_assert(sizeof(HarassBehaviorClass) == 0x40);

namespace behaviors {
// 0x14058d8c0: the factory registered for this behavior type.
BehaviorClass* Create_Harass_Behavior();
}  // namespace behaviors
