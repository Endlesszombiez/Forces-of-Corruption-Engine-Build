#pragma once
// WindDisturbanceBehaviorClass (RTTI name): behavior type id 0xe. No fields beyond BehaviorClass (0x40 bytes).
// Allocated by its factory (0x140624770); deleting destructor 0x140624710.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class WindDisturbanceBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ae878;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ae950;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ae978;
    static constexpr std::int32_t kBehaviorType = 0xe;

    // Inlined into the factory in the original.
    WindDisturbanceBehaviorClass();
    ~WindDisturbanceBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x1406247e0): not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0 jumps to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(WindDisturbanceBehaviorClass) == 0x40);

namespace behaviors {
// 0x140624770: the factory registered for this behavior type.
BehaviorClass* Create_Wind_Disturbance_Behavior();
}  // namespace behaviors
