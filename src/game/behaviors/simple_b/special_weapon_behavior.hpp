#pragma once
// SpecialWeaponBehaviorClass (RTTI name): behavior type id 0x2f. No fields beyond BehaviorClass (0x40 bytes).
// Allocated by its factory (0x140491c80); deleting destructor 0x140491ae0.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SpecialWeaponBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408756e0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408757b8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408757e0;
    static constexpr std::int32_t kBehaviorType = 0x2f;

    // Inlined into the factory in the original.
    SpecialWeaponBehaviorClass();
    ~SpecialWeaponBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6 (0x140492010): not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7: 0x140491c70, linker-folded with one other class; not registered.
    void Initialize_Object(GameObjectClass* object) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0 jumps to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 10: 0x1403fb000 jumps to BehaviorClass::Reattach_To_Object; not registered.
    void Reattach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(SpecialWeaponBehaviorClass) == 0x40);

namespace behaviors {
// 0x140491c80: the factory registered for this behavior type.
BehaviorClass* Create_Special_Weapon_Behavior();
}  // namespace behaviors
