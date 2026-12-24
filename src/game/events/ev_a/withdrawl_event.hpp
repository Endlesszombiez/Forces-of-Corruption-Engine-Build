#pragma once
// WithdrawlEventClass (RTTI name): event type 49, 0x48 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class WithdrawlEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876030;
    static constexpr std::int32_t kEventType = 49;

    // Inlined into the factory in the original.
    WithdrawlEventClass();

    void Execute() override;                       // slot 4, original 0x1404adf40, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1404adf20
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1404adf00

};

static_assert(sizeof(WithdrawlEventClass) == 0x48);

namespace events {
// EventFactoryClass<WithdrawlEventClass, 49>: slot 0 (0x1404ade80) creates the event.
EventClass* Create_Withdrawl_Event();
// Slot 1 (0x1404adec0) returns the type.
std::int32_t Withdrawl_Event_Type();
}  // namespace events
