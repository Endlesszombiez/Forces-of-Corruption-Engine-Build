#pragma once
// GroundStructureDummyBehaviorClass (RTTI name): behavior type id 0x5f. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2930).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class GroundStructureDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408781a0;
    static constexpr std::uintptr_t kRefCountVTable = 0x140878278;
    static constexpr std::uintptr_t kListenerVTable = 0x1408782a0;
    static constexpr std::int32_t kBehaviorType = 0x5f;

    // Inlined into the factory in the original.
    GroundStructureDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(GroundStructureDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2930: the factory registered for this behavior type.
BehaviorClass* Create_Ground_Structure_Dummy_Behavior();
}  // namespace behaviors
