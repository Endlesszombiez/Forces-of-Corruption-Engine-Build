#pragma once
// GravityControlFieldBehaviorClass (RTTI name): behavior type id 0x3a. No
// fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x14061bdc0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class GravityControlFieldBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408ad4b0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408ad588;
    static constexpr std::uintptr_t kListenerVTable = 0x1408ad5b0;
    static constexpr std::int32_t kBehaviorType = 0x3a;

    // Inlined into the factory in the original.
    GravityControlFieldBehaviorClass();
    ~GravityControlFieldBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14017d300 "return 60", linker-folded with other behaviors.
    std::int32_t Get_Update_Period() override { return 60; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a jmp to BehaviorClass::Attach_To_Object; folded.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }
    // Slot 15 (0x14061c8d0) takes an argument in the original; not declared.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16

    // 0x14061c590: releases the field's member list (see the .cpp).
    void Clear_Field_Members();
};

static_assert(sizeof(GravityControlFieldBehaviorClass) == 0x40);

namespace behaviors {
// 0x14061bdc0: the factory registered for this behavior type.
BehaviorClass* Create_GravityControlField_Behavior();
}  // namespace behaviors
