#pragma once
// TacticalSuperWeaponBehaviorClass (RTTI name): behavior type id 0x2c. No
// fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x14042a0d0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"

class TacticalSuperWeaponBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869d58;
    static constexpr std::uintptr_t kRefCountVTable = 0x140869e30;
    static constexpr std::uintptr_t kListenerVTable = 0x140869e58;
    static constexpr std::int32_t kBehaviorType = 0x2c;

    // Inlined into the factory in the original.
    TacticalSuperWeaponBehaviorClass();
    ~TacticalSuperWeaponBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x14042a7b0, not recovered yet; forwards to the original.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        return static_cast<std::uint32_t>(leaf::Update_Tactical_Superweapon_ABI(this, object, frame));
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 11 (0x14042a4c0, a jmp to 0x14001fa90) takes an argument in the
    // original; not declared.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(TacticalSuperWeaponBehaviorClass) == 0x40);

namespace behaviors {
// 0x14042a0d0: the factory registered for this behavior type.
BehaviorClass* Create_TacticalSuperWeapon_Behavior();
}  // namespace behaviors
