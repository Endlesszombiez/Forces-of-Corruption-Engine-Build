#pragma once
// EnergyPoolBehaviorClass (RTTI name): behavior type id 0xf. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x14056bdd0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class EnergyPoolBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14089a270;
    static constexpr std::uintptr_t kRefCountVTable = 0x14089a348;
    static constexpr std::uintptr_t kListenerVTable = 0x14089a370;
    static constexpr std::int32_t kBehaviorType = 0xf;

    // Inlined into the factory in the original.
    EnergyPoolBehaviorClass();
    ~EnergyPoolBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3.
    void* Get_Behavior_Interface(std::int32_t id) override;
    // Slot 4 (folded return true, 0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5.
    std::int32_t Get_Update_Period() override;
    // Slot 6.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7.
    void Initialize_Object(GameObjectClass* object) override;
    // Slot 8.
    const char* Get_Name() override;
    // Slot 9 (shared with 40 behaviors, 0x140401da0); not registered.
    void Attach_To_Object(GameObjectClass* object) override { BehaviorClass::Attach_To_Object(object); }
    // Slot 10 (shared with 5 behaviors, 0x1403fb000); not registered.
    void Reattach_To_Object(GameObjectClass* object) override { BehaviorClass::Reattach_To_Object(object); }
};

static_assert(sizeof(EnergyPoolBehaviorClass) == 0x40);

namespace behaviors {
// 0x14056bdd0: the factory registered for this behavior type.
BehaviorClass* Create_EnergyPool_Behavior();
}  // namespace behaviors

namespace behaviors {
// Existing projectile cost check;nonzero flag checks only,zero consumes/clamps.
// Receiver is retained for ABI compatibility and is not read.
bool Check_Projectile_Energy(std::uintptr_t receiver,void* object,void* projectile,std::uint8_t check_only);
}
