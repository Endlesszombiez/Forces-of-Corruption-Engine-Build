#pragma once
// HolsterWeaponBehaviorClass (RTTI name): behavior type id 0x4e. 0x58 bytes:
// BehaviorClass plus four fields. Allocated by its factory (0x140635110).
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class HolsterWeaponBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0f78;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b1050;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b1078;
    static constexpr std::int32_t kBehaviorType = 0x4e;

    // Inlined into the factory in the original.
    HolsterWeaponBehaviorClass();
    ~HolsterWeaponBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slots 11 (0x140635590) and 13 (0x140635180) take an argument in the
    // original, not the placeholder's no-argument signature; not declared.

    // Fields. The factory writes -1 to +0x40 and zeroes the rest. Slot 13
    // stores a result of 0x14012d2a0 into +0x40.
    std::int32_t Unknown40;   // +0x40, initialized to -1
    std::int32_t Unknown44;   // +0x44 (the factory zeroes an 8-byte slot here)
    std::int32_t Unknown48;   // +0x48
    std::int32_t Unknown4C;   // +0x4c
    bool Unknown50;           // +0x50
};

static_assert(sizeof(HolsterWeaponBehaviorClass) == 0x58);
static_assert(offsetof(HolsterWeaponBehaviorClass, Unknown40) == 0x40);
static_assert(offsetof(HolsterWeaponBehaviorClass, Unknown44) == 0x44);
static_assert(offsetof(HolsterWeaponBehaviorClass, Unknown48) == 0x48);
static_assert(offsetof(HolsterWeaponBehaviorClass, Unknown4C) == 0x4c);
static_assert(offsetof(HolsterWeaponBehaviorClass, Unknown50) == 0x50);

namespace behaviors {
// 0x140635110: the factory registered for this behavior type.
BehaviorClass* Create_HolsterWeapon_Behavior();
}  // namespace behaviors
