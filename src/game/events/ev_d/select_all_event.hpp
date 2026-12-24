#pragma once
// SelectAllEventClass (RTTI name): event type 37, selects all objects of the
// sending player. No fields beyond ScheduledEventClass (0x48 bytes).
#include <cstdint>

#include "game/events/event.hpp"

class SelectAllEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086b020;
    static constexpr std::int32_t kEventType = 37;

    // Inlined into the factory in the original.
    SelectAllEventClass();

    void Execute() override;   // slot 4 (0x140437fa0), not recovered
    // Slots 5/6 are 0x140437f90 / 0x140437f80, the shared null-check bodies
    // (events/shared_slots.cpp).
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;
};

static_assert(sizeof(SelectAllEventClass) == 0x48);

namespace events {
EventClass* Create_Select_All_Event();
std::int32_t Select_All_Event_Type();
}  // namespace events
