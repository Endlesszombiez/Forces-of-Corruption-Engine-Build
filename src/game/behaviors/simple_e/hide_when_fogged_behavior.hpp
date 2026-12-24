#pragma once
// HideWhenFoggedBehaviorClass (RTTI name): behavior type id 0x19. Adds
// fields to BehaviorClass: 0x60 bytes in total. The native factory at
// 0x14053da00 uses this constructor and the matching global-new lifetime.
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class HideWhenFoggedBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408916e0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408917b8;
    static constexpr std::uintptr_t kListenerVTable = 0x1408917e0;
    static constexpr std::int32_t kBehaviorType = 0x19;

    HideWhenFoggedBehaviorClass();
    ~HideWhenFoggedBehaviorClass() override;

    // Fields, as the factory initializes them. Names are not known yet.
    float Field40;          // +0x40: 1.0
    float Field44;          // +0x44: 1.0
    std::uint32_t Field48;  // +0x48: 0
    float Field4C;          // +0x4c: 0.25
    float Field50;          // +0x50: a computed float (0x1407ffaf8 / 0x1408054d0 in the factory)
    std::uint8_t Field54;   // +0x54: 0
    std::uint8_t Field55;   // +0x55: 1 (the factory stores 0x100 at +0x54)
    std::uint8_t Field56;   // +0x56: 0
    void* Field58;          // +0x58: 0, then passed to 0x1404ad380

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: folded "return 1" (0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x14053ddc0, native ZG update.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x14053dc30, recovered (see the .cpp).
    void Attach_To_Object(GameObjectClass* object) override;
    // Slot 11: 0x14053daa0, native ZD tint update.
    void Unknown_Slot_11(GameObjectClass* object) override;
};

static_assert(sizeof(HideWhenFoggedBehaviorClass) == 0x60);
static_assert(offsetof(HideWhenFoggedBehaviorClass, Field40) == 0x40);
static_assert(offsetof(HideWhenFoggedBehaviorClass, Field50) == 0x50);
static_assert(offsetof(HideWhenFoggedBehaviorClass, Field54) == 0x54);
static_assert(offsetof(HideWhenFoggedBehaviorClass, Field58) == 0x58);
