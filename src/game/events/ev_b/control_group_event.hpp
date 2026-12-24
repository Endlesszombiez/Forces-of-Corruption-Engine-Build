#pragma once
// ControlGroupEventClass (RTTI name): event type 30. Fields: a 4-bit group id
// at +0x48, a flag at +0x4c that selects which helper Execute calls, and the
// byte argument at +0x4d (size 0x50).
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class ControlGroupEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086ac88;
    static constexpr std::int32_t kEventType = 30;

    // Inlined into the factory in the original.
    ControlGroupEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403af2c0: no own dtor.
    void Execute() override;                         // slot 4, recovered
    // Slot 5 (0x140436160): 4-bit +0x48, 1-bit +0x4c, then 1-bit +0x4d when +0x4c.
    bool Pack(BitStreamClass* stream) override;
    // Slot 6 (0x1404360a0): reads the same layout (header check 5 bits).
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Group_ID;      // +0x48 (4 bits packed)
    bool Use_Byte_Call;         // +0x4c (1 bit packed): selects 0x14027fbf0 or 0x140287ce0
    std::uint8_t Byte_Arg;      // +0x4d (1 bit packed, only when +0x4c)
};

static_assert(sizeof(ControlGroupEventClass) == 0x50);
static_assert(offsetof(ControlGroupEventClass, Group_ID) == 0x48);
static_assert(offsetof(ControlGroupEventClass, Use_Byte_Call) == 0x4c);
static_assert(offsetof(ControlGroupEventClass, Byte_Arg) == 0x4d);

namespace events {
// Factory 0x140436000; the type getter 0x140436050 is a shared folded stub.
EventClass* Create_Control_Group_Event();
std::int32_t Control_Group_Event_Type();
}  // namespace events
