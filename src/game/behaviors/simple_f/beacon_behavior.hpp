#pragma once
// BeaconBehaviorClass (RTTI name): behavior type id 0x4d. Fields after
// BehaviorClass (0x48 bytes). Allocated by its factory (0x1404c2b90), which
// tail-jumps into the constructor body at 0x140647380.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class BeaconBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b3a40;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b3b18;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b3b40;
    static constexpr std::int32_t kBehaviorType = 0x4d;

    // Inlined into the factory in the original.
    BeaconBehaviorClass();
    ~BeaconBehaviorClass() override;

    // Overridden slots, in vtable order. Slot 20 (0x1406474d0) takes an object
    // argument, which the base placeholder does not have, so it is not declared
    // here (see the report).
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140647460, recovered (see the .cpp).
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 10: 0x1406474f0, recovered (see the .cpp).
    void Reattach_To_Object(GameObjectClass* object) override;  // slot 10

    // Field at +0x40, -1 from the constructor. Slots 9 and 10 use it.
    std::int32_t Field40;
    // +0x44 to +0x47: part of the 0x48-byte allocation; never initialized.
    std::int32_t Field44;
};

static_assert(sizeof(BeaconBehaviorClass) == 0x48);
static_assert(offsetof(BeaconBehaviorClass, Field40) == 0x40);
static_assert(offsetof(BeaconBehaviorClass, Field44) == 0x44);

namespace behaviors {
// 0x1404c2b90: the factory registered for this behavior type.
BehaviorClass* Create_Beacon_Behavior();
}  // namespace behaviors
