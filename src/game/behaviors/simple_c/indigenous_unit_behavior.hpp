#pragma once
// IndigenousUnitBehaviorClass (RTTI name): behavior type id 0x20. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x1406217e0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class IndigenousUnitBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408adc60;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408add38;
    static constexpr std::uintptr_t kListenerVTable = 0x1408add60;
    static constexpr std::int32_t kBehaviorType = 0x20;

    // Inlined into the factory in the original.
    IndigenousUnitBehaviorClass();
    ~IndigenousUnitBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3 (0x140621860) has the same shape as the own slots (id == 0x20 ? this : null)
    // but is folded with another class in the original; not registered.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x140621840, folded with two other behaviors; not registered.
    std::int32_t Get_Update_Period() override;  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    void Unknown_Slot_15() override;  // slot 15, unregister owner
};

static_assert(sizeof(IndigenousUnitBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406217e0: the factory registered for this behavior type.
BehaviorClass* Create_IndigenousUnit_Behavior();
}  // namespace behaviors
