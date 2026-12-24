#pragma once
// TacticalSellBehaviorClass (RTTI name): behavior type id 0x2b. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140524840).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TacticalSellBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408902c0;
    static constexpr std::uintptr_t kRefCountVTable = 0x140890398;
    static constexpr std::uintptr_t kListenerVTable = 0x1408903c0;
    static constexpr std::int32_t kBehaviorType = 0x2b;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    TacticalSellBehaviorClass();
    ~TacticalSellBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 6: 0x14042f140, folded (shared with other behaviors): calls
    // BehaviorClass::Update and returns kUpdateResult. Not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        BehaviorClass::Update(object, frame);
        return kUpdateResult;
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 16: 0x140524890. Compares the sender with the pointer at
    // owner->+0x140 ->+8 and clears it on a match.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(TacticalSellBehaviorClass) == 0x40);

namespace behaviors {
// 0x140524840: the factory registered for this behavior type.
BehaviorClass* Create_TacticalSell_Behavior();
}  // namespace behaviors
