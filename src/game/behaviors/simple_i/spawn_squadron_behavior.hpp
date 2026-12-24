#pragma once
// SpawnSquadronBehaviorClass (RTTI name): behavior type id 0x1a. No fields
// beyond BehaviorClass (0x40 bytes). Allocated by its factory (0x140593710),
// which calls the base constructor inline. Deleting destructor 0x1405932f0
// (secondary thunk 0x1405932d4).
#include <cstdint>

#include "game/behaviors/behavior.hpp"

class SpawnSquadronBehaviorClass : public BehaviorClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a33f8;
    static constexpr std::uintptr_t kRefCountVTable = 0x1408a34d0;
    static constexpr std::uintptr_t kListenerVTable = 0x1408a34f8;
    static constexpr std::int32_t kBehaviorType = 0x1a;

    // Inlined into the factory in the original.
    SpawnSquadronBehaviorClass();
    ~SpawnSquadronBehaviorClass() override;

    // Overridden slots, in vtable order. Slots 13 (0x140594400) and 18
    // (0x1405944b0) take an object argument, which the base placeholders do not
    // have. Their existing typed owners are installed by the constructor.
    void* Get_Behavior_Interface(std::int32_t id) override;  // slot 3
    // Slot 4: 0x14017dc70 "return true", folded; not registered.
    bool Unknown_Slot_4() override { return true; }  // slot 4
    // Slot 5: 0x140436050 "return 30", folded with other behaviors; not registered.
    std::int32_t Get_Update_Period() override { return 30; }  // slot 5
    // Slot 6 (0x140594880): the periodic state machine, recovered in the .cpp.
    std::uint32_t Update(GameObjectClass* object, std::int32_t frame) override;  // slot 6
    void Initialize_Object(GameObjectClass* object) override;  // slot 7
    const char* Get_Name() override;  // slot 8
    // Slot 9 (0x140594460): base attach, then the object's list at +0x118
    // is cleared (end = begin) when it holds any 0x18-byte entries.
    void Attach_To_Object(GameObjectClass* object) override;  // slot 9
    // Slot 16: removes the sender from the owner's squadron record (see Drop_Sender).
    void On_Signal_40(GameObjectClass* owner, void* sender) override;  // slot 16
    // Listener slot 1: 0x1405944f0, signal 10 override with native base fallback.
    void Receive_Signal(void* generator, std::int32_t signal, void* data) override;
    // 0x140593760: the work behind Slot 16 (see the .cpp).
    void Drop_Sender(GameObjectClass* owner, void* sender);
};

static_assert(sizeof(SpawnSquadronBehaviorClass) == 0x40);

namespace behaviors {
// 0x140593710: the factory registered for this behavior type.
BehaviorClass* Create_SpawnSquadron_Behavior();
}  // namespace behaviors
