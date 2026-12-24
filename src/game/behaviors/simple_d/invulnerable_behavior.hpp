#pragma once
// InvulnerableBehaviorClass (RTTI name): behavior type id 0x4b. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140630dc0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class InvulnerableBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b05a0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b0678;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b06a0;
    static constexpr std::int32_t kBehaviorType = 0x4b;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    InvulnerableBehaviorClass();
    ~InvulnerableBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x140436050 "return 30", folded with 10 other behaviors; not registered.
    std::int32_t Get_Update_Period() override { return 30; }  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(InvulnerableBehaviorClass) == 0x40);

namespace behaviors {
// 0x140630dc0: the factory registered for this behavior type.
BehaviorClass* Create_Invulnerable_Behavior();
}  // namespace behaviors
