#pragma once
// TacticalUnderConstructionBehaviorClass (RTTI name): behavior type id 0x2a.
// No fields beyond BehaviorClass (0x40 bytes). Allocated by its factory
// (0x1405d6dd0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TacticalUnderConstructionBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a6658;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a6730;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a6758;
    static constexpr std::int32_t kBehaviorType = 0x2a;

    // Inlined into the factory in the original.
    TacticalUnderConstructionBehaviorClass();
    ~TacticalUnderConstructionBehaviorClass() override;
    static void operator delete(void*) noexcept;

    // Overridden slots, in vtable order. Slot 11 takes an object argument
    // (0x1405d6e40); the native primary-table overlay preserves its signature.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: linker-folded "return true" (0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: linker-folded "return 1" (0x14018ceb0); not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x1405d7350, not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    // Slot 9: 0x1405d70f0, recovered in the .cpp.
    void Attach_To_Object(GameObjectClass* object) override;
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(TacticalUnderConstructionBehaviorClass) == 0x40);

namespace behaviors {
// 0x1405d6dd0: the factory registered for this behavior type.
BehaviorClass* Create_TacticalUnderConstruction_Behavior();
}  // namespace behaviors
