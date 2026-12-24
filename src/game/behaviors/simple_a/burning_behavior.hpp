#pragma once
// BurningBehaviorClass (RTTI name): behavior type id 0x2d. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140624140); deleting
// destructor 0x1406240e0.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class BurningBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ae5f0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ae6c8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ae6f0;
    static constexpr std::int32_t kBehaviorType = 0x2d;

    BurningBehaviorClass();
    ~BurningBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140436050, folded "return 30" (shared with 11 behaviors).
    std::int32_t Get_Update_Period() override { return 30; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
};

static_assert(sizeof(BurningBehaviorClass) == 0x40);

namespace behaviors {
// 0x140624140: the factory registered for this behavior type.
BehaviorClass* Create_Burning_Behavior();
}  // namespace behaviors
