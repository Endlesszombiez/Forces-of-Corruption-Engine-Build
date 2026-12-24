#pragma once
// AllyEventClass (RTTI name): event type 35, 0x50 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class AllyEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b57d8;
    static constexpr std::int32_t kEventType = 35;

    // Inlined into the factory in the original.
    AllyEventClass();

    void Execute() override;                       // slot 4, original 0x140689be0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x140689b80
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x140689b00

    std::int32_t Ally_Target;                // +0x48, -1 until set; the original Pack reads it
};

static_assert(sizeof(AllyEventClass) == 0x50);
static_assert(offsetof(AllyEventClass, Ally_Target) == 0x48);

namespace events {
// EventFactoryClass<AllyEventClass, 35>: slot 0 (0x140689a70) creates the event.
EventClass* Create_Ally_Event();
// Slot 1 (0x140689ac0) returns the type.
std::int32_t Ally_Event_Type();
}  // namespace events
