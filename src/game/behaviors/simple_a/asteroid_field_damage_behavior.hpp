#pragma once
// AsteroidFieldDamageBehaviorClass (RTTI name): behavior type id 0x2e. Adds
// one field to BehaviorClass (0x48 bytes). Allocated by its factory
// (0x1404370d0); deleting destructor 0x1404368c0.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class AsteroidFieldDamageBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086ad60;
    static constexpr std::uintptr_t kRefCountVTable = 0x14086ae38;
    static constexpr std::uintptr_t kListenerVTable = 0x14086ae60;
    static constexpr std::int32_t kBehaviorType = 0x2e;

    AsteroidFieldDamageBehaviorClass();
    ~AsteroidFieldDamageBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0, folded "return 1".
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x140437310, existing native leaf_aak implementation.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }

    // +0x40: pointer the first Update allocates (8 bytes, 0x1405387f0) and
    // hands to 0x1405d7c00 as a scan. The factory zeroes it; active scan
    // allocation/lifetime remains outside the native startup validation.
    void* Scan_Query;
};

static_assert(sizeof(AsteroidFieldDamageBehaviorClass) == 0x48);
static_assert(offsetof(AsteroidFieldDamageBehaviorClass, Scan_Query) == 0x40);

namespace behaviors {
// 0x1404370d0: the factory registered for this behavior type.
BehaviorClass* Create_AsteroidFieldDamage_Behavior();
}  // namespace behaviors
