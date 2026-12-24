#pragma once
// AmbientSFXBehaviorClass (RTTI name): behavior type id 0x27. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x14062a990).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class AmbientSFXBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408af438;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af510;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af538;
    static constexpr std::int32_t kBehaviorType = 0x27;

    // Inlined into the factory in the original.
    AmbientSFXBehaviorClass();
    ~AmbientSFXBehaviorClass() override;

    // Overridden slots, in vtable order.
    // Slot 3.
    void* Get_Behavior_Interface(std::int32_t id) override;
    // Slot 4 (folded return true, 0x14017dc70); not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5 (folded return 30, 0x140436050); not registered.
    std::int32_t Get_Update_Period() override { return 30; }
    // Slot 6.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7.
    void Initialize_Object(GameObjectClass* object) override;
    // Slot 8.
    const char* Get_Name() override;
    // Slot 9.
    void Attach_To_Object(GameObjectClass* object) override;
};

static_assert(sizeof(AmbientSFXBehaviorClass) == 0x40);

namespace behaviors {
// 0x14062a990: the factory registered for this behavior type.
BehaviorClass* Create_AmbientSFX_Behavior();
}  // namespace behaviors
