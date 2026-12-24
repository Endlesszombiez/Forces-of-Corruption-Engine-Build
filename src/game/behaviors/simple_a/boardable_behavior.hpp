#pragma once
// BoardableBehaviorClass (RTTI name): behavior type id 0x59. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140637ee0). It has
// no destructor of its own: its +8 thunk reaches a deleting destructor
// (0x140637e90) that writes no vtables and is not registered here.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class BoardableBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b1f58;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b2030;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b2058;
    static constexpr std::int32_t kBehaviorType = 0x59;

    // Inlined into the factory in the original.
    BoardableBehaviorClass();

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0, folded "return 1".
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x140622470, folded "return kUpdateResult" (shared with 5
    // behaviors); the base Update is not called.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        (void)object;
        (void)frame;
        return kUpdateResult;
    }
    // Slot 7: 0x140637ed0, tail-calls 0x140390320 with the object (no null check).
    void Initialize_Object(GameObjectClass* object) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x14001fa90, the empty routine (folded "ret 0"). Attaching
    // does nothing: not even the owner is stored.
    void Attach_To_Object(GameObjectClass* object) override { (void)object; }
};

static_assert(sizeof(BoardableBehaviorClass) == 0x40);

namespace behaviors {
// 0x140637ee0: the factory registered for this behavior type.
BehaviorClass* Create_Boardable_Behavior();
}  // namespace behaviors
