#pragma once
// GarrisonEventClass (RTTI name): event type 52, sends a unit to garrison.
#include <cstdint>

#include "game/events/event.hpp"

class GarrisonEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086b7d0;
    static constexpr std::int32_t kEventType = 52;

    // Inlined into the factory in the original.
    GarrisonEventClass();
    // Slot 2: folded deleting destructor (0x1403af2c0, shared), declared with
    // no body; the inherited ScheduledEventClass destructor does the work.
    ~GarrisonEventClass() override = default;

    void Execute() override;                       // slot 4 (0x140440b10), not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1403af3a0)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1403af310)

    std::int32_t Object_ID;        // +0x48 the unit, 0x3fffff when none
    std::int32_t Destination_ID;   // +0x4c the destination, 0x3fffff when none
};

static_assert(sizeof(GarrisonEventClass) == 0x50);
static_assert(offsetof(GarrisonEventClass, Object_ID) == 0x48);
static_assert(offsetof(GarrisonEventClass, Destination_ID) == 0x4c);

namespace events {
EventClass* Create_Garrison_Event();
// Get_type 0x14017d2a0 is a folded constant stub shared by several events.
inline std::int32_t Garrison_Event_Type() { return GarrisonEventClass::kEventType; }
}  // namespace events
