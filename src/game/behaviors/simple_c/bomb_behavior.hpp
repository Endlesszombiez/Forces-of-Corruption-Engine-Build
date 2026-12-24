#pragma once
// BombBehaviorClass (RTTI name): behavior type id 0x34. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x14058f1a0).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class BombBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2c30;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a2d08;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a2d30;
    static constexpr std::int32_t kBehaviorType = 0x34;

    // Inlined into the factory in the original.
    BombBehaviorClass();
    ~BombBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded with other behaviors; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: implemented by leaf::Update_Death_Behavior_AAE.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
};

static_assert(sizeof(BombBehaviorClass) == 0x40);

namespace behaviors {
// 0x14058f1a0: the factory registered for this behavior type.
BehaviorClass* Create_Bomb_Behavior();
}  // namespace behaviors
