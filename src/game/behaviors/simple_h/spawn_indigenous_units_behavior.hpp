#pragma once
// SpawnIndigenousUnitsBehaviorClass (RTTI name): behavior type id 0x1b. No
// fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x140531450).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SpawnIndigenousUnitsBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140890d98;
    static constexpr std::uintptr_t kRefCountVTable = 0x140890e70;
    static constexpr std::uintptr_t kListenerVTable = 0x140890e98;
    static constexpr std::int32_t kBehaviorType = 0x1b;

    // Inlined into the factory in the original.
    SpawnIndigenousUnitsBehaviorClass();
    ~SpawnIndigenousUnitsBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140436050, "return 30", shared with 10 other behaviors; not registered.
    std::int32_t Get_Update_Period() override { return 30; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;
    void Unknown_Slot_11(GameObjectClass* object) override;
    void Unknown_Slot_15() override;
    void On_Signal_40(GameObjectClass* owner,void* sender) override;
};

static_assert(sizeof(SpawnIndigenousUnitsBehaviorClass) == 0x40);

namespace behaviors {
// 0x140531450: the factory registered for this behavior type.
BehaviorClass* Create_SpawnIndigenousUnits_Behavior();
}  // namespace behaviors
