#pragma once
// WallBehaviorClass (RTTI name): behavior type id 0x17. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140628dc0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class WallBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408af078;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af150;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af178;
    static constexpr std::int32_t kBehaviorType = 0x17;

    // Inlined into the factory in the original.
    WallBehaviorClass();
    ~WallBehaviorClass() override;

    // Overridden slots, in vtable order. Slots 13 and 15 are not overridden:
    // both take an extra argument in the original (not the placeholder's
    // no-argument form), so they are left to the base and reported.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 6: 0x14017d070 "return 0", folded; not registered. Returns without
    // the base update.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 25: 0x14007c040 "return 16", folded (Return_16 in folded_stubs.cpp).
    std::int32_t Unknown_Slot_25() override { return 16; }  // slot 25
};

static_assert(sizeof(WallBehaviorClass) == 0x40);

namespace behaviors {
// 0x140628dc0: the factory registered for this behavior type.
BehaviorClass* Create_Wall_Behavior();
}  // namespace behaviors
