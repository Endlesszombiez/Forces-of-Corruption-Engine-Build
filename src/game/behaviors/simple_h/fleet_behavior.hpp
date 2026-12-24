#pragma once
// FleetBehaviorClass (RTTI name): behavior type id 4. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140431810).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class FleetBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086a958;
    static constexpr std::uintptr_t kRefCountVTable = 0x14086aa30;
    static constexpr std::uintptr_t kListenerVTable = 0x14086aa58;
    static constexpr std::int32_t kBehaviorType = 4;

    // Inlined into the factory in the original.
    FleetBehaviorClass();
    ~FleetBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x1404352f0, not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    // Slot 9: 0x140401da0, shared with other behaviors (registered in
    // shared_slots.cpp); not registered here.
    void Attach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(FleetBehaviorClass) == 0x40);

namespace behaviors {
// 0x140431810: the factory registered for this behavior type.
BehaviorClass* Create_Fleet_Behavior();
}  // namespace behaviors
