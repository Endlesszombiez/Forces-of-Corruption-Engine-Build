#pragma once
// DebrisBehaviorClass (RTTI name): behavior type id 0x28. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14062ac10).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DebrisBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408af578;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af650;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af678;
    static constexpr std::int32_t kBehaviorType = 0x28;

    // Inlined into the factory in the original.
    DebrisBehaviorClass();
    ~DebrisBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
};

static_assert(sizeof(DebrisBehaviorClass) == 0x40);

namespace behaviors {
// 0x14062ac10: the factory registered for this behavior type.
BehaviorClass* Create_Debris_Behavior();
}  // namespace behaviors
