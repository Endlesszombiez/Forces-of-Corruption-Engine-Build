#pragma once
// CashPointBehaviorClass (RTTI name): behavior type id 0x3c. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x140621300).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class CashPointBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408adb28;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408adc00;
    static constexpr std::uintptr_t kListenerVTable = 0x1408adc28;
    static constexpr std::int32_t kBehaviorType = 0x3c;

    // Inlined into the factory in the original.
    CashPointBehaviorClass();
    ~CashPointBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14001fc30 "return 4", folded; not registered.
    std::int32_t Get_Update_Period() override { return 4; }  // slot 5
    // Slot 6: 0x140621370, not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(CashPointBehaviorClass) == 0x40);

namespace behaviors {
// 0x140621300: the factory registered for this behavior type.
BehaviorClass* Create_CashPoint_Behavior();
}  // namespace behaviors
