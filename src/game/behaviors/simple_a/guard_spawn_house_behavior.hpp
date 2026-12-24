#pragma once
// GuardSpawnHouseBehaviorClass (RTTI name): behavior type id 0x22. No fields
// beyond BehaviorClass (0x40 bytes). Allocated by its factory (0x140632760);
// deleting destructor 0x140632700.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class GuardSpawnHouseBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b0ac8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b0ba0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b0bc8;
    static constexpr std::int32_t kBehaviorType = 0x22;

    GuardSpawnHouseBehaviorClass();
    ~GuardSpawnHouseBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x140621840, folded (shared with HuntBehaviorClass). Returns 1
    // when the owner's byte at +0x3a1 has bit 1 set, otherwise 30.
    std::int32_t Get_Update_Period() override {
        const auto* owner = static_cast<const std::uint8_t*>(static_cast<const void*>(Owner));
        if (owner != nullptr && (owner[0x3a1] & 0x2) != 0) return 1;
        return 30;
    }
    // Slot 6: 0x140632af0, not recovered (forwards to the original).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
};

static_assert(sizeof(GuardSpawnHouseBehaviorClass) == 0x40);

namespace behaviors {
// 0x140632760: the factory registered for this behavior type.
BehaviorClass* Create_Guard_Spawn_House_Behavior();
}  // namespace behaviors
