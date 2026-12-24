#pragma once
// ProductionBehaviorClass (RTTI name): behavior type id 0x6. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140401610).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ProductionBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140868be0;
    static constexpr std::uintptr_t kRefCountVTable = 0x140868cb8;
    static constexpr std::uintptr_t kListenerVTable = 0x140868ce0;
    static constexpr std::int32_t kBehaviorType = 0x6;

    // Inlined into the factory in the original.
    ProductionBehaviorClass();
    ~ProductionBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: 0x140402840, not recovered yet (large); forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a jmp to BehaviorClass::Attach_To_Object; not registered.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(ProductionBehaviorClass) == 0x40);

namespace behaviors {
// 0x140401610: the factory registered for this behavior type.
BehaviorClass* Create_Production_Behavior();
}  // namespace behaviors
