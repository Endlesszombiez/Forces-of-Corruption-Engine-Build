#pragma once
// PlanetaryBehaviorClass (RTTI name): behavior type id 0x3. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x1403f7550).
// Its state lives in the owner's planet data at owner+0xb8, which is not
// recovered; the byte offsets used here follow the original.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class PlanetaryBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140868468;
    static constexpr std::uintptr_t kRefCountVTable = 0x140868540;
    static constexpr std::uintptr_t kListenerVTable = 0x140868568;
    static constexpr std::int32_t kBehaviorType = 0x3;

    // Inlined into the factory in the original.
    PlanetaryBehaviorClass();
    // The body (0x1403f3340) releases the owner's planet lists and listeners;
    // the deleting form 0x1403f37f0 calls it and frees 0x40 bytes.
    ~PlanetaryBehaviorClass() override;

    // Overridden slots, in vtable order.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6: 0x1403fe1b0, not recovered yet; forwards to the original, not registered.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 10: 0x1403fb000, shared with 5 behaviors and registered once in shared_slots.cpp.
    void Reattach_To_Object(GameObjectClass* object) override {  // slot 10
        BehaviorClass::Reattach_To_Object(object);
    }
    // Slot 16 (0x1403f7950): recovered in planetary_behavior.cpp.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // 0x1403fd9e0: removes a listed sender from the planet's signal link (see the .cpp).
    void Detach_Listed_Sender(void* sender);

    // Slots 11 (0x1403f8100), 13 (0x1403f7b70), 14 (0x1403f7490), 15 (0x1403fec30),
    // 20 (0x1403fa490) and 21 (0x1403fd930) take arguments that the base
    // placeholders (no arguments) do not have, so they are not declared here.
    // See the report.
};

static_assert(sizeof(PlanetaryBehaviorClass) == 0x40);

namespace behaviors {
// 0x1403f7550: the factory registered for this behavior type.
BehaviorClass* Create_Planetary_Behavior();
}  // namespace behaviors
