#pragma once
// ResumeGameEventClass (RTTI name): event type 51, 0x50 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class ResumeGameEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408760a0;
    static constexpr std::int32_t kEventType = 51;

    // Inlined into the factory in the original.
    ResumeGameEventClass();

    void Execute() override;                       // slot 4, original 0x1404ae0d0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1404ae070
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1404ae000

    std::uint8_t Flag_48;                    // +0x48, 1 bit; not written by the factory
    std::uint8_t Unset_49[7];                // +0x49, not written by the factory
};

static_assert(sizeof(ResumeGameEventClass) == 0x50);
static_assert(offsetof(ResumeGameEventClass, Flag_48) == 0x48);

namespace events {
// EventFactoryClass<ResumeGameEventClass, 51>: slot 0 (0x1404adf80) creates the event.
EventClass* Create_Resume_Game_Event();
// Slot 1 (0x1404adfc0) returns the type.
std::int32_t Resume_Game_Event_Type();
}  // namespace events
