#pragma once
// EscortEventClass (RTTI name): event type 21, 0x50 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class EscortEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866d08;
    static constexpr std::int32_t kEventType = 21;

    // Inlined into the factory in the original.
    EscortEventClass();

    void Execute() override;                       // slot 4, original 0x1403b0040, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1403af3a0
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1403af310

    std::int32_t Escort_Field_48;            // +0x48, 32 bits; meaning unknown
    std::int32_t Escort_Field_4C;            // +0x4c, 32 bits; meaning unknown
};

static_assert(sizeof(EscortEventClass) == 0x50);
static_assert(offsetof(EscortEventClass, Escort_Field_48) == 0x48);
static_assert(offsetof(EscortEventClass, Escort_Field_4C) == 0x4c);

namespace events {
// EventFactoryClass<EscortEventClass, 21>: slot 0 (0x1403affb0) creates the event.
EventClass* Create_Escort_Event();
// Slot 1 (0x1403b0000) returns the type.
std::int32_t Escort_Event_Type();
}  // namespace events
