#pragma once
// LandObstacleBehaviorClass (RTTI name): behavior type id 0x14. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404f87b0), which
// calls the base constructor inline. Deleting destructor 0x1404f8740 (secondary
// thunk 0x1404f8720).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class LandObstacleBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087b358;
    static constexpr std::uintptr_t kRefCountVTable = 0x14087b430;
    static constexpr std::uintptr_t kListenerVTable = 0x14087b458;
    static constexpr std::int32_t kBehaviorType = 0x14;

    // Inlined into the factory in the original.
    LandObstacleBehaviorClass();
    ~LandObstacleBehaviorClass() override;

    // Overridden slots, in vtable order. Slots 13 (0x1404f8800) and 15
    // (0x1404f90f0) take an object argument, which the base placeholders do
    // not have, so they are not declared here (see the report).
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5 (0x1404f8840): 0 when the owner's +0x208 record has a nonzero byte
    // at +8, else 1.
    std::int32_t Get_Update_Period() override;  // slot 5
    // Slot 6 (0x1404f90c0): does not call the base Update and ignores its
    // arguments. It reads the owner itself; when the owner's +0x208 record has
    // a zero byte at +8 it calls 0x1404f88b0 with (this, owner). Returns 0.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    // Slot 7 (0x1404f87a0): a non-null object is passed to 0x140390a20.
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9 (0x1404f8880): a non-null object runs the base attach.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 25 (0x14001fc30): "return 4", folded with other behaviors; not registered.
    std::int32_t Unknown_Slot_25() override { return 4; }  // slot 25
};

static_assert(sizeof(LandObstacleBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404f87b0: the factory registered for this behavior type.
BehaviorClass* Create_LandObstacle_Behavior();
}  // namespace behaviors
