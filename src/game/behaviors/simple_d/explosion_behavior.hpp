#pragma once
// ExplosionBehaviorClass (RTTI name): behavior type id 0x20 (shared with one
// other behavior; see the slot 3 note). No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x1406223e0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ExplosionBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ae118;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ae1f0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ae218;
    static constexpr std::int32_t kBehaviorType = 0x20;

    // Inlined into the factory in the original.
    ExplosionBehaviorClass();
    ~ExplosionBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3: 0x140621860, shared with one other behavior of type 0x20; the
    // body is Shared_Interface_0x20 in shared_slots.cpp (registered there).
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 6: 0x140622470 "return kUpdateResult" without the base update;
    // Shared_Idle_Update in shared_slots.cpp (registered there).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(ExplosionBehaviorClass) == 0x40);

namespace behaviors {
// 0x1406223e0: the factory registered for this behavior type.
BehaviorClass* Create_Explosion_Behavior();
}  // namespace behaviors
