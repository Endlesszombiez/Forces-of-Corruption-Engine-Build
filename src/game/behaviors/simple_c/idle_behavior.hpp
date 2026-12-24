#pragma once
// IdleBehaviorClass (RTTI name): behavior type id 0x7. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x14062dd90).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class IdleBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408afc58;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408afd30;
    static constexpr std::uintptr_t kListenerVTable = 0x1408afd58;
    static constexpr std::int32_t kBehaviorType = 0x7;

    // Inlined into the factory in the original.
    IdleBehaviorClass();
    ~IdleBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: existing native leaf YL owner at 0x14062e570.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(IdleBehaviorClass) == 0x40);

namespace behaviors {
// 0x14062dd90: the factory registered for this behavior type.
BehaviorClass* Create_Idle_Behavior();
}  // namespace behaviors
