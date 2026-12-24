#pragma once
// LandingBehaviorClass (RTTI name): behavior type id 0x1e. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x140630f40).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class LandingBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0718;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b07f0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b0818;
    static constexpr std::int32_t kBehaviorType = 0x1e;

    // Inlined into the factory in the original.
    LandingBehaviorClass();
    ~LandingBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3.
    void* Get_Behavior_Interface(std::int32_t id) override;
    // Slot 4 (folded return true, 0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5 (folded return 1, 0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 8.
    const char* Get_Name() override;
    // Slot 9 (shared with 3 behaviors, 0x14058f870); not registered.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
        BehaviorClass::Count_Up();
    }
    // Slot 23 (tail jump to BehaviorClass::Count_Down).
    void Count_Down() override;
    // Slot 24 (tail jump to BehaviorClass::Count_Up).
    void Count_Up() override;
};

static_assert(sizeof(LandingBehaviorClass) == 0x40);

namespace behaviors {
// 0x140630f40: the factory registered for this behavior type.
BehaviorClass* Create_Landing_Behavior();
}  // namespace behaviors
