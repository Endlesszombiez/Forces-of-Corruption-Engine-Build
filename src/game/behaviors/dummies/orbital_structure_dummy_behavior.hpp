#pragma once
// OrbitalStructureDummyBehaviorClass (RTTI name): behavior type id 0x60. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2810).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class OrbitalStructureDummyBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140877f08;
    static constexpr std::uintptr_t kRefCountVTable = 0x140877fe0;
    static constexpr std::uintptr_t kListenerVTable = 0x140878008;
    static constexpr std::int32_t kBehaviorType = 0x60;

    // Inlined into the factory in the original.
    OrbitalStructureDummyBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(OrbitalStructureDummyBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2810: the factory registered for this behavior type.
BehaviorClass* Create_Orbital_Structure_Dummy_Behavior();
}  // namespace behaviors
