#pragma once
// LandBaseLevelComponentDummyBehaviorClass (RTTI name): behavior type id 0x62. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2a50).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class LandBaseLevelComponentDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878408;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408784e0;
    static constexpr std::uintptr_t kListenerVTable = 0x140878540;
    static constexpr std::int32_t kBehaviorType = 0x62;

    // Inlined into the factory in the original.
    LandBaseLevelComponentDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(LandBaseLevelComponentDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2a50: the factory registered for this behavior type.
BehaviorClass* Create_Land_Base_Level_Component_Dummy_Behavior();
}  // namespace behaviors
