#pragma once
// ShieldBehaviorClass (RTTI name): behavior type id 0x10. Fields after
// BehaviorClass (0x48 bytes). Allocated by its factory (0x140549200).
#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class ShieldBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899458;
    static constexpr std::uintptr_t kRefCountVTable = 0x140899530;
    static constexpr std::uintptr_t kListenerVTable = 0x140899558;
    static constexpr std::int32_t kBehaviorType = 0x10;

    // Inlined into the factory in the original; the factory does not
    // initialize the field below.
    ShieldBehaviorClass();
    ~ShieldBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    std::int32_t Get_Update_Period() override;  // slot 5
    // Slot 6: delegates to native leaf::Update_Ion_Storm_ZZ (0x1405495e0).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7.
    void Initialize_Object(GameObjectClass* object) override;
    const char* Get_Name() override;                           // slot 8
    void Attach_To_Object(GameObjectClass* object) override;   // slot 9
    void Reattach_To_Object(GameObjectClass* object) override; // slot 10

    // Field at +0x40, cleared by Attach_To_Object. Never initialized by the
    // factory or the constructor.
    std::int32_t Field40;
    // +0x44 to +0x47: part of the 0x48-byte allocation; never initialized.
    std::int32_t Field44;
};

static_assert(sizeof(ShieldBehaviorClass) == 0x48);
static_assert(offsetof(ShieldBehaviorClass, Field40) == 0x40);
static_assert(offsetof(ShieldBehaviorClass, Field44) == 0x44);

namespace behaviors {
// 0x140549200: the factory registered for this behavior type.
BehaviorClass* Create_Shield_Behavior();
// Existing native 0x140549cd0 shared by attachment and state changes.
void Refresh_Shield_Record(void* unused, GameObjectClass* object);
}  // namespace behaviors
