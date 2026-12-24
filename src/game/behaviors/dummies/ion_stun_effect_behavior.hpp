#pragma once
// IonStunEffectBehaviorClass (RTTI name): behavior type id 0x45. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404c24c0).
// No destructor of its own: the base deleting destructor frees the object.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class IonStunEffectBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408778c8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408779a0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408779c8;
    static constexpr std::int32_t kBehaviorType = 0x45;

    // Inlined into the factory in the original.
    IonStunEffectBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;   // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70), not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0), not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;   // slot 6
    const char* Get_Name() override;   // slot 8
    void Attach_To_Object(GameObjectClass* object) override;   // slot 9
};

static_assert(sizeof(IonStunEffectBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404c24c0: the factory registered for this behavior type.
BehaviorClass* Create_Ion_Stun_Effect_Behavior();
}  // namespace behaviors
