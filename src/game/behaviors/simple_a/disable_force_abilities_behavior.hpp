#pragma once
// DisableForceAbilitiesBehaviorClass (RTTI name): behavior type id 0x52. No
// fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x1406361f0); deleting destructor 0x140636190.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DisableForceAbilitiesBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b17c0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b1898;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b18c0;
    static constexpr std::int32_t kBehaviorType = 0x52;

    DisableForceAbilitiesBehaviorClass();
    ~DisableForceAbilitiesBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0, folded "return 1".
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x140636260, not recovered (forwards to the original).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
};

static_assert(sizeof(DisableForceAbilitiesBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406361f0: the factory registered for this behavior type.
BehaviorClass* Create_Disable_Force_Abilities_Behavior();
}  // namespace behaviors
