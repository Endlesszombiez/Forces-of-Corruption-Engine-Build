#pragma once
// ReinforcementPointBehaviorClass (RTTI name): behavior type id 0x49. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2ae0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ReinforcementPointBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878590;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878668;
    static constexpr std::uintptr_t kListenerVTable = 0x140878690;
    static constexpr std::int32_t kBehaviorType = 0x49;

    // Inlined into the factory in the original.
    ReinforcementPointBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70), not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0), not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x14053d860): recovered in reinforcement_point_behavior.cpp.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;   // slot 6
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(ReinforcementPointBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2ae0: the factory registered for this behavior type.
BehaviorClass* Create_Reinforcement_Point_Behavior();
}  // namespace behaviors
