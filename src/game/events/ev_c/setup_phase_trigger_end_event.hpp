#pragma once
// SetupPhaseTriggerEndEventClass (RTTI name): event type 32, parent
// ScheduledEventClass. Has no fields of its own.
#include <cstdint>

#include "game/events/event.hpp"

class SetupPhaseTriggerEndEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a3a40;
    static constexpr std::int32_t kEventType = 32;

    // Inlined into the factory in the original.
    SetupPhaseTriggerEndEventClass();

    // Slot 4 (0x1405aef60): sets the local player's flag at +0x184 and calls
    // 0x1403bed70 on the object 0x14035e4c0 returns.
    void Execute() override;
    // Slots 5/6 (0x140437f90 / 0x140437f80): the shared null-check pair
    // (events/shared_slots.cpp registers the bodies).
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;
};

static_assert(sizeof(SetupPhaseTriggerEndEventClass) == 0x48);

namespace events {
// EventFactoryClass<SetupPhaseTriggerEndEventClass, 32>: slot 0 (0x1405aeef0)
// creates the event; slot 1 (0x14007c060, folded) returns the type.
EventClass* Create_Setup_Phase_Trigger_End_Event();
std::int32_t Setup_Phase_Trigger_End_Event_Type();
}  // namespace events
