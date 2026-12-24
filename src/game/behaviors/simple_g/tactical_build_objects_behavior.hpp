#pragma once
// TacticalBuildObjectsBehaviorClass (RTTI name): behavior type id 0x29. No
// fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x14042db60).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TacticalBuildObjectsBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086a240;
    static constexpr std::uintptr_t kRefCountVTable = 0x14086a318;
    static constexpr std::uintptr_t kListenerVTable = 0x14086a340;
    static constexpr std::int32_t kBehaviorType = 0x29;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    TacticalBuildObjectsBehaviorClass();
    ~TacticalBuildObjectsBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x14042f140, the base Update plus "return 0x650000"; folded
    // with other behaviors, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        BehaviorClass::Update(object, frame);
        return kUpdateResult;
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a jmp to BehaviorClass::Attach_To_Object; folded.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
    // Slot 13 (0x14042df80) and slot 20 (0x14042e610) take arguments in the
    // original; installed as typed native entries in the primary table.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // Slot 22: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_22() override { return true; }
};

static_assert(sizeof(TacticalBuildObjectsBehaviorClass) == 0x40);

namespace behaviors {
// 0x14042db60: the factory registered for this behavior type.
BehaviorClass* Create_TacticalBuildObjects_Behavior();
}  // namespace behaviors
