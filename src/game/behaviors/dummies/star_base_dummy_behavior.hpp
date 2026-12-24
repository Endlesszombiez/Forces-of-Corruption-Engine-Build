#pragma once
// StarBaseDummyBehaviorClass (RTTI name): behavior type id 0x5c. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2640).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class StarBaseDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140877b48;
    static constexpr std::uintptr_t kRefCountVTable = 0x140877c20;
    static constexpr std::uintptr_t kListenerVTable = 0x140877c48;
    static constexpr std::int32_t kBehaviorType = 0x5c;

    // Inlined into the factory in the original.
    StarBaseDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(StarBaseDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2640: the factory registered for this behavior type.
BehaviorClass* Create_Star_Base_Dummy_Behavior();
}  // namespace behaviors
