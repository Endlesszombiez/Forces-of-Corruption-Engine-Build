#pragma once
// TeamBehaviorClass (RTTI name): behavior type id 0x16. No fields beyond
// BehaviorClass (0x40 bytes). Allocated by its factory (0x140404700), which
// calls the base constructor inline. Deleting destructor 0x140404130 (secondary
// thunk 0x140404118).
//
// The overrides below work on the owner's record at owner+0x110, accessed
// through byte offsets because its type is not recovered.
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class TeamBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869488;
    static constexpr std::uintptr_t kRefCountVTable = 0x140869560;
    static constexpr std::uintptr_t kListenerVTable = 0x140869588;
    static constexpr std::int32_t kBehaviorType = 0x16;

    // Inlined into the factory in the original.
    TeamBehaviorClass();
    ~TeamBehaviorClass() override;

    // Overridden slots, in vtable order. Slot 15 is declared with no
    // arguments, as the base placeholder. Slot 13 is not in the list.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x14018ceb0 "return 1", folded; not registered.
    std::int32_t Get_Update_Period() override { return 1; }  // slot 5
    // Slot 6 (0x140405b10): existing native leaf_pk bounds-update owner.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9 (0x140405410): base attach, then six float fields of the owner
    // record are set to 0x5d5e0b6b and the object's 0x2b8 record is handled by
    // 0x14029bc60.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 11 (0x1404047d0): recovered in team_behavior.cpp. Name unknown.
    void Unknown_Slot_11(GameObjectClass* object) override;  // slot 11
    // Slot 15 (0x1404064f0): clears the owner record's count at +0x18 when it
    // is positive.
    void Unknown_Slot_15() override;  // slot 15
    // Slot 16 (0x140404750): when `sender` is in the owner record's list at
    // +0x10 (count at +0x18), calls Remove_Team_Member; then clears the
    // record's +0x30 link if it equals `sender`.
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // 0x1404058c0: removes `sender` from this behavior's owner team (see the .cpp).
    void Remove_Team_Member(void* sender);
};

static_assert(sizeof(TeamBehaviorClass) == 0x40);

namespace behaviors {
// 0x140404700: the factory registered for this behavior type.
BehaviorClass* Create_Team_Behavior();
}  // namespace behaviors
