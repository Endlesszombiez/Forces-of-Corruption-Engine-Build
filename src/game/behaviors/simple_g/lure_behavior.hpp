#pragma once
// LureBehaviorClass (RTTI name): behavior type id 0x23. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x14062b020).
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

class LureBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408af6b0;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408af788;
    static constexpr std::uintptr_t kListenerVTable = 0x1408af7b0;
    static constexpr std::int32_t kBehaviorType = 0x23;

    // Inlined into the factory in the original.
    LureBehaviorClass();
    ~LureBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", linker-folded; not registered.
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0 "return 1", linker-folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x14062b4c0, not recovered yet; forwards to the original.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override {
        return static_cast<std::uint32_t>(leaf::Update_Proximity_Attacks_AAA(this, object, frame));
    }
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;                           // slot 8
    // Slot 9: base attach, then Count_Up through the concrete virtual table.
    void Attach_To_Object(GameObjectClass* object) override;
    void Count_Down() override;  // slot 23
    void Count_Up() override;    // slot 24

    // 0x14062af80: creates the pending lure entry (LURE data+0x18) for the owner.
    void Create_Lure_Entry();
};

static_assert(sizeof(LureBehaviorClass) == 0x40);

namespace behaviors {
// 0x14062b020: the factory registered for this behavior type.
BehaviorClass* Create_Lure_Behavior();
}  // namespace behaviors
