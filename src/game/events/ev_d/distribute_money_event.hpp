#pragma once
// DistributeMoneyEventClass (RTTI name): event type 42. No fields beyond
// ScheduledEventClass (0x48 bytes).
#include <cstdint>

#include "game/events/event.hpp"

class DistributeMoneyEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140875a28;
    static constexpr std::int32_t kEventType = 42;

    // Inlined into the factory in the original.
    DistributeMoneyEventClass();

    void Execute() override;   // slot 4 (0x140498cd0)
    // Slots 5/6 are 0x140437f90 / 0x140437f80, the shared null-check bodies
    // (events/shared_slots.cpp).
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;
};

static_assert(sizeof(DistributeMoneyEventClass) == 0x48);

namespace events {
EventClass* Create_Distribute_Money_Event();
std::int32_t Distribute_Money_Event_Type();
}  // namespace events
