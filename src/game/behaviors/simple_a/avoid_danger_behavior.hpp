#pragma once
// AvoidDangerBehaviorClass (RTTI name): behavior type id 0x42. No fields
// beyond BehaviorClass (0x40 bytes). Allocated by its factory (0x14058e300).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class AvoidDangerBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2af0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a2bc8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a2bf0;
    static constexpr std::int32_t kBehaviorType = 0x42;

    AvoidDangerBehaviorClass();
    ~AvoidDangerBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140436050, folded "return 30" (shared with 11 behaviors).
    std::int32_t Get_Update_Period() override { return 30; }
    // Slot 6: 0x14058e8e0, not recovered (forwards to the original).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
};

static_assert(sizeof(AvoidDangerBehaviorClass) == 0x40);

namespace behaviors {
// 0x14058e300: the factory registered for this behavior type.
BehaviorClass* Create_Avoid_Danger_Behavior();
}  // namespace behaviors
