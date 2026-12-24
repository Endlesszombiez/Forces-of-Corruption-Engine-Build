#pragma once
// TransportBehaviorClass (RTTI name): behavior type id 0x05. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1404f39d0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TransportBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087ae48;
    static constexpr std::uintptr_t kRefCountVTable = 0x14087af20;
    static constexpr std::uintptr_t kListenerVTable = 0x14087af48;
    static constexpr std::int32_t kBehaviorType = 0x05;

    // Inlined into the factory in the original.
    TransportBehaviorClass();
    ~TransportBehaviorClass() override;

    static void operator delete(void*) noexcept;

    // Overridden slots, in vtable order. Slot 4 inherits the native base.
    // The constructor installs the exact owner-taking slot 15 adapter.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: 0x14042f140, the base update only (Shared_Base_Update in
    // shared_slots.cpp, registered once there).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    // Slot 7: 0x1404f39b0 (Shared_Initialize_Object_C in shared_slots.cpp, registered once there).
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 16: 0x1404f3ad0, the signal handler for generator signal 0x28
    // (recovered in transport_behavior.cpp).
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(TransportBehaviorClass) == 0x40);

namespace behaviors {
// 0x1404f39d0: the factory registered for this behavior type.
BehaviorClass* Create_Transport_Behavior();
}  // namespace behaviors
