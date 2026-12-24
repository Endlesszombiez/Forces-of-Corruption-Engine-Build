#pragma once
// DynamicTransformBehaviorClass (RTTI name): behavior type id 0x5a. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x140637fe0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DynamicTransformBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b2090;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b2168;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b2190;
    static constexpr std::int32_t kBehaviorType = 0x5a;

    // Inlined into the factory in the original.
    DynamicTransformBehaviorClass();
    ~DynamicTransformBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3.
    void* Get_Behavior_Interface(std::int32_t id) override;
    // Slot 4 (folded return true, 0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5 (folded return 1, 0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7.
    void Initialize_Object(GameObjectClass* object) override;
    // Slot 8.
    const char* Get_Name() override;
    // Slot 9.
    void Attach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(DynamicTransformBehaviorClass) == 0x40);

namespace behaviors {
// 0x140637fe0: the factory registered for this behavior type.
BehaviorClass* Create_DynamicTransform_Behavior();
}  // namespace behaviors
