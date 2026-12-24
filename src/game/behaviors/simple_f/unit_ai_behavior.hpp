#pragma once
// UnitAIBehaviorClass (RTTI name): behavior type id 0x12. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404f5300).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class UnitAIBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087af98;
    static constexpr std::uintptr_t kRefCountVTable = 0x14087b070;
    static constexpr std::uintptr_t kListenerVTable = 0x14087b098;
    static constexpr std::int32_t kBehaviorType = 0x12;

    // Inlined into the factory in the original.
    UnitAIBehaviorClass();
    ~UnitAIBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: 0x1404f6070, native AAF perception-grid implementation.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a jmp to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(UnitAIBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404f5300: the factory registered for this behavior type.
BehaviorClass* Create_UnitAI_Behavior();
}  // namespace behaviors
