#pragma once
// RetreatEventClass (RTTI name): event type 22 (size 0x50). The factory sets
// PlayerID to -1 after the base constructor and clears Mode. Pack and Unpack
// are the shared null-check bodies (slots 5/6 at 0x1404ae070 / 0x1404ae000),
// defined in retreat_event.cpp.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class RetreatEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140890ef8;
    static constexpr std::int32_t kEventType = 22;

    // Inlined into the factory in the original.
    RetreatEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403af2c0: no own dtor.
    void Execute() override;  // slot 4, recovered
    // Slots 5/6 (0x1404ae070, 0x1404ae000): the shared null-check bodies.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    // +0x48: 1 selects the branch that calls the owner's slot 15 with
    // (PlayerID, true) when the owner's +0x1c equals PlayerID; 0 selects the
    // branch that calls slot 14 with PlayerID when the owner's +0x1c is -1.
    std::uint8_t Mode;
};

static_assert(sizeof(RetreatEventClass) == 0x50);
static_assert(offsetof(RetreatEventClass, Mode) == 0x48);

namespace events {
// Factory 0x140532510; type getter 0x140532560 (own, registered in the .cpp).
EventClass* Create_Retreat_Event();
std::int32_t Retreat_Event_Type();
}  // namespace events
