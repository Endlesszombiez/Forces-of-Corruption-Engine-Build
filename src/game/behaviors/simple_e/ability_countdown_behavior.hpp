#pragma once
// AbilityCountdownBehaviorClass (RTTI name): behavior type id 0x46. No fields
// of its own (0x40 bytes). Allocated by its factory (0x14042f640). Its state
// lives on the owner at +0x1e8 (see the .cpp).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class AbilityCountdownBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086a6b0;
    static constexpr std::uintptr_t kRefCountVTable = 0x14086a788;
    static constexpr std::uintptr_t kListenerVTable = 0x14086a7b0;
    static constexpr std::int32_t kBehaviorType = 0x46;

    // Inlined into the factory in the original.
    AbilityCountdownBehaviorClass();
    ~AbilityCountdownBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: 0x14042f910. Countdown timers of the owner's ability state.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    void Attach_To_Object(GameObjectClass* object) override;   // slot 9
};

static_assert(sizeof(AbilityCountdownBehaviorClass) == 0x40);

namespace behaviors {
// 0x14042f640: the factory registered for this behavior type.
BehaviorClass* Create_AbilityCountdown_Behavior();
}  // namespace behaviors
