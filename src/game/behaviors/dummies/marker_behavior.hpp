#pragma once
// MarkerBehaviorClass (RTTI name): behavior type id 0x11. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2280).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class MarkerBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876da8;
    static constexpr std::uintptr_t kRefCountVTable = 0x140876e80;
    static constexpr std::uintptr_t kListenerVTable = 0x140876ea8;
    static constexpr std::int32_t kBehaviorType = 0x11;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    MarkerBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    void Initialize_Object(GameObjectClass* object) override;   // slot 7
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(MarkerBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2280: the factory registered for this behavior type.
BehaviorClass* Create_Marker_Behavior();
}  // namespace behaviors
