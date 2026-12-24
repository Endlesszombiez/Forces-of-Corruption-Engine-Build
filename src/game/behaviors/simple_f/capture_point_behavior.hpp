#pragma once
// CapturePointBehaviorClass (RTTI name): behavior type id 0x3d. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1405009b0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class CapturePointBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087b5d0;
    static constexpr std::uintptr_t kRefCountVTable = 0x14087b6a8;
    static constexpr std::uintptr_t kListenerVTable = 0x14087b6d0;
    static constexpr std::int32_t kBehaviorType = 0x3d;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    CapturePointBehaviorClass();
    ~CapturePointBehaviorClass() override;

    // Overridden slots, in vtable order. Slot 11 (0x1405011c0) takes an object
    // argument, which the base placeholder does not have, so it is not declared
    // here (see the report).
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14001fc30 "return 4", folded with other behaviors; not registered.
    std::int32_t Get_Update_Period() override { return 4; }  // slot 5
    // Slot 6: existing recovered capture update (0x140501980).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x1405016f0, base attach then the 0x140501710 helper (see the .cpp).
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(CapturePointBehaviorClass) == 0x40);

namespace behaviors {
// 0x1405009b0: the factory registered for this behavior type.
BehaviorClass* Create_CapturePoint_Behavior();
}  // namespace behaviors
