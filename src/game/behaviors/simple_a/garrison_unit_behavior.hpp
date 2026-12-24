#pragma once
// GarrisonUnitBehaviorClass (RTTI name): behavior type id 0x51. Adds two
// pointer fields to BehaviorClass (0x50 bytes). Allocated by its factory
// (0x1404436a0); deleting destructor 0x140443270.
#include <cstddef>
#include "game/gameobject/behavior_data.hpp"
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class GarrisonUnitBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086b860;
    static constexpr std::uintptr_t kRefCountVTable = 0x14086b938;
    static constexpr std::uintptr_t kListenerVTable = 0x14086b960;
    static constexpr std::int32_t kBehaviorType = 0x51;

    GarrisonUnitBehaviorClass();
    ~GarrisonUnitBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70, folded "return true".
    bool Unknown_Slot_4() override { return true; }
    // Slot 5: 0x14018ceb0, folded "return 1".
    std::int32_t Get_Update_Period() override { return 1; }
    // Slot 6: 0x140443ff0, not recovered (forwards to the original).
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;
    // Slot 7: 0x140443690, folded: calls 0x140390830 with the object when it
    // is not null.
    void Initialize_Object(GameObjectClass* object) override {
        if (object != nullptr) gameobject::Create_Garrison_Data(object);
    }
    const char* Get_Name() override;  // slot 8
    // Slot 9: 0x140401da0, a folded tail jump to BehaviorClass::Attach_To_Object.
    void Attach_To_Object(GameObjectClass* object) override {
        BehaviorClass::Attach_To_Object(object);
    }

    // +0x40 and +0x48: zeroed by the factory. Their meaning is not recovered.
    void* Unknown40;
    void* Unknown48;
};

static_assert(sizeof(GarrisonUnitBehaviorClass) == 0x50);
static_assert(offsetof(GarrisonUnitBehaviorClass, Unknown40) == 0x40);
static_assert(offsetof(GarrisonUnitBehaviorClass, Unknown48) == 0x48);

namespace behaviors {
// 0x1404436a0: the factory registered for this behavior type.
BehaviorClass* Create_Garrison_Unit_Behavior();
}  // namespace behaviors
