#pragma once
// TurretBehaviorClass (RTTI name): behavior type id 0x0b. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140631d90).
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"

class TurretBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0850;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b0928;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b0950;
    static constexpr std::int32_t kBehaviorType = 0x0b;

    // Inlined into the factory in the original.
    static void operator delete(void* p) noexcept;
    TurretBehaviorClass();
    ~TurretBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: existing native target-aiming update, 0x140632270.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        return static_cast<std::uint32_t>(leaf::Update_Target_Aiming_YK(this, object, frame));
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;    // slot 9
    void Reattach_To_Object(GameObjectClass* object) override;  // slot 10
};

static_assert(sizeof(TurretBehaviorClass) == 0x40);

namespace behaviors {
// 0x140631d90: the factory registered for this behavior type.
BehaviorClass* Create_Turret_Behavior();
}  // namespace behaviors
