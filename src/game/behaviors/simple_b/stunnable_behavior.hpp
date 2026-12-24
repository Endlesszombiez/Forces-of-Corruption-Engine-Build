#pragma once
// StunnableBehaviorClass (RTTI name): behavior type id 0x38. No fields beyond BehaviorClass (0x40 bytes).
// Allocated by its factory (0x140647100); deleting destructor 0x1406470a0.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class StunnableBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b3908;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b39e0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b3a08;
    static constexpr std::int32_t kBehaviorType = 0x38;

    // Inlined into the factory in the original.
    StunnableBehaviorClass();
    ~StunnableBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x140647200): BehaviorClass::Update, then the stun countdown.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0 jumps to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 11: 0x1404ea570 loads Owner and tail-calls a bare ret; empty, not registered.
    void Unknown_Slot_11(GameObjectClass*) override {}
};

static_assert(sizeof(StunnableBehaviorClass) == 0x40);

namespace behaviors {
// 0x140647100: the factory registered for this behavior type.
BehaviorClass* Create_Stunnable_Behavior();
}  // namespace behaviors
