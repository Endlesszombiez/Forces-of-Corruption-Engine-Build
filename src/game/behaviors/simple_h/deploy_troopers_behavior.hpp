#pragma once
// DeployTroopersBehaviorClass (RTTI name): behavior type id 0x1c. No fields
// beyond BehaviorClass (0x40 bytes). Allocated by its factory (0x14058f4f0),
// whose body is the constructor below (inlined in the original).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DeployTroopersBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2d68;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a2e40;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a2e68;
    static constexpr std::int32_t kBehaviorType = 0x1c;

    // Installs the vtables, then runs BehaviorClass::Count_Up and the
    // owner's deactivate step (the original factory body, in that order).
    DeployTroopersBehaviorClass();
    ~DeployTroopersBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x140591a90, not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    // Slot 9: 0x14058f870 (shared with 2 other behaviors, registered in
    // shared_slots.cpp); not registered here.
    void Attach_To_Object(GameObjectClass* object) override;
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // Slot 23: 0x14058f6a0, not recovered yet; forwards to the original, not registered.
    void Count_Down() override;
    void Count_Up() override;  // slot 24
};

static_assert(sizeof(DeployTroopersBehaviorClass) == 0x40);

namespace behaviors {
// 0x14058f4f0: the factory registered for this behavior type.
BehaviorClass* Create_DeployTroopers_Behavior();
}  // namespace behaviors
