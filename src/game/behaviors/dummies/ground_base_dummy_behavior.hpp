#pragma once
// GroundBaseDummyBehaviorClass (RTTI name): behavior type id 0x5b. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c25b0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class GroundBaseDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140877a08;
    static constexpr std::uintptr_t kRefCountVTable = 0x140877ae0;
    static constexpr std::uintptr_t kListenerVTable = 0x140877b08;
    static constexpr std::int32_t kBehaviorType = 0x5b;

    // Inlined into the factory in the original.
    GroundBaseDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(GroundBaseDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c25b0: the factory registered for this behavior type.
BehaviorClass* Create_Ground_Base_Dummy_Behavior();
}  // namespace behaviors
