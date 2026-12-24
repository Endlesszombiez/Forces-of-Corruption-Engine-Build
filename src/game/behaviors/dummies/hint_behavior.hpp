#pragma once
// HintBehaviorClass (RTTI name): behavior type id 0x4a. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c2c00).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class HintBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408786d0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408787a8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408787d0;
    static constexpr std::int32_t kBehaviorType = 0x4a;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    HintBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    void Initialize_Object(GameObjectClass* object) override;   // slot 7
    const char* Get_Name() override;   // slot 8
};

static_assert(sizeof(HintBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c2c00: the factory registered for this behavior type.
BehaviorClass* Create_Hint_Behavior();
}  // namespace behaviors
