#pragma once
// BaseShieldBehaviorClass (RTTI name): behavior type id 0x39. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14056abb0).
// Its update and attach logic works on the owner's shield record at owner+0x1c8
// (allocated by 0x1403902d0, see Initialize_Object); the record is not recovered.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class BaseShieldBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14089a130;
    static constexpr std::uintptr_t kRefCountVTable = 0x14089a208;
    static constexpr std::uintptr_t kListenerVTable = 0x14089a230;
    static constexpr std::int32_t kBehaviorType = 0x39;

    // Inlined into the factory in the original.
    BaseShieldBehaviorClass();
    ~BaseShieldBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: half the global at 0x140b0a340 (signed division by 2).
    std::int32_t Get_Update_Period() override;  // slot 5
    // Slot 6: base update, then 0x14056bb00 with false (not recovered).
    // Slot 6 (0x14056b290) is registered in base_shield_behavior.cpp.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    // Slot 7: allocates the owner's shield record through 0x1403902d0 if the object is set.
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: only for owners that already have a shield record (owner+0x1c8).
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 10: base reattach, then the shared refresh (0x14056ad00) and 0x14056bb00 with false.
    void Reattach_To_Object(GameObjectClass* object) override;  // slot 10

    void Unknown_Slot_11(GameObjectClass* object) override;
    // Slot15 takes an object,unlike the base placeholder;installed by a typed adapter.
};

static_assert(sizeof(BaseShieldBehaviorClass) == 0x40);

namespace behaviors {
// 0x14056abb0: the factory registered for this behavior type.
BehaviorClass* Create_BaseShield_Behavior();
}  // namespace behaviors
