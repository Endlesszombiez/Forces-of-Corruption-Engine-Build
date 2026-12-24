#pragma once
// ConfuseBehaviorClass (RTTI name): behavior type id 0x53. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1406368f0); deleting
// destructor 0x140636480.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ConfuseBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b1908;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b19e0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b1a08;
    static constexpr std::int32_t kBehaviorType = 0x53;

    ConfuseBehaviorClass();
    ~ConfuseBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0, folded "return 1".
    std::int32_t Get_Update_Period() override { return 1; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
    // Slot 11: 0x1404ea570, passes the owner to the empty routine 0x14001fa90.
    // Nothing happens, so the override is empty.
    void Unknown_Slot_11(GameObjectClass*) override {}
};

static_assert(sizeof(ConfuseBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406368f0: the factory registered for this behavior type.
BehaviorClass* Create_Confuse_Behavior();
}  // namespace behaviors
