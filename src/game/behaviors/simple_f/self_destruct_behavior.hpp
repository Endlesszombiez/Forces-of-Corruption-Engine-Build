#pragma once
// SelfDestructBehaviorClass (RTTI name): behavior type id 0x43. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1406306f0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SelfDestructBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0300;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b03d8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b0400;
    static constexpr std::int32_t kBehaviorType = 0x43;

    // Inlined into the factory in the original.
    SelfDestructBehaviorClass();
    ~SelfDestructBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140628800, folded "BehaviorClass::Attach_To_Object, then this->Count_Up()"
    // (a tail jump through the vtable's slot 24); shared with other classes, not registered.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 23: 0x140630950, existing native Activate_Self_Destruct_AAH owner.
    void Count_Down() override;  // slot 23
    // Slot 24: 0x140630840, recovered (see the .cpp).
    void Count_Up() override;  // slot 24
};

static_assert(sizeof(SelfDestructBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406306f0: the factory registered for this behavior type.
BehaviorClass* Create_SelfDestruct_Behavior();
}  // namespace behaviors
