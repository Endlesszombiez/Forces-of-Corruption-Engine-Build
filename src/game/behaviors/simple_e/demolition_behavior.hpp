#pragma once
// DemolitionBehaviorClass (RTTI name): behavior type id 0x33. No fields beyond BehaviorClass
// (0x40 bytes). Allocated by its factory (0x14063ff80).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class DemolitionBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b2d40;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408b2e18;
    static constexpr std::uintptr_t kListenerVTable = 0x1408b2e40;
    static constexpr std::int32_t kBehaviorType = 0x33;

    // Inlined into the factory in the original.
    DemolitionBehaviorClass();
    ~DemolitionBehaviorClass() override;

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
    // Slot 9 (shared with 40 behaviors, 0x140401da0); not registered.
    void Attach_To_Object(GameObjectClass* object) override { BehaviorClass::Attach_To_Object(object); }
    // Slot 16.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;

    // 0x1406403f0 (Update, record type 1 branch): sets record type 2 and stores a
    // rate in record+0xc. Always returns true; Update ignores it.
    bool Start_Type_2_Phase(GameObjectClass* object, std::uint8_t* record);
};

static_assert(sizeof(DemolitionBehaviorClass) == 0x40);

namespace behaviors {
// 0x14063ff80: the factory registered for this behavior type.
BehaviorClass* Create_Demolition_Behavior();
}  // namespace behaviors
