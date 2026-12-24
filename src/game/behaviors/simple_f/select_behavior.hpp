#pragma once
// SelectBehaviorClass (RTTI name): behavior type id 0x2. Fields after
// BehaviorClass (0x58 bytes). Allocated by its factory (0x1403c1c60).
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SelectBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140867768;
    static constexpr std::uintptr_t kRefCountVTable = 0x140867840;
    static constexpr std::uintptr_t kListenerVTable = 0x140867868;
    static constexpr std::int32_t kBehaviorType = 0x2;

    // Inlined into the factory in the original.
    SelectBehaviorClass();
    ~SelectBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 15 uses a native primary-table adapter taking the passed object;
    // do not call the base placeholder with its unrecovered no-argument signature.
    // Slot 22: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_22() override { return true; }  // slot 22

    // Fields, set by the factory after the vtables. 0x44/0x48/0x4c are float
    // (Update reads and writes them with SSE scalar ops); zero in the factory.
    bool Flag40;  // +0x40, zero; set by Update's helpers (0x1403c19c0 / 0x1403c1d80)
    float Field44;  // +0x44, zero; updated by Update
    float Field48;  // +0x48, zero; subtracted from Field44 in Update
    float Field4c;  // +0x4c, zero; updated by Update
    float Field50;  // +0x50, 0.075f (exact original bit pattern 0x3d99999a)
    float Field54;  // +0x54, 1.0f / 0.075f; scaled by 2.0 in Update
};

static_assert(sizeof(SelectBehaviorClass) == 0x58);
static_assert(offsetof(SelectBehaviorClass, Flag40) == 0x40);
static_assert(offsetof(SelectBehaviorClass, Field44) == 0x44);
static_assert(offsetof(SelectBehaviorClass, Field48) == 0x48);
static_assert(offsetof(SelectBehaviorClass, Field4c) == 0x4c);
static_assert(offsetof(SelectBehaviorClass, Field50) == 0x50);
static_assert(offsetof(SelectBehaviorClass, Field54) == 0x54);

namespace behaviors {
// 0x1403c1c60: the factory registered for this behavior type.
BehaviorClass* Create_Select_Behavior();
}  // namespace behaviors
