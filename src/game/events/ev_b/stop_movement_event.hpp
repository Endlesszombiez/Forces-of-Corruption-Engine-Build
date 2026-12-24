#pragma once
// StopMovementEventClass (RTTI name): event type 29. No fields beyond
// ScheduledEventClass (0x48 bytes). It overrides only Execute; Pack and Unpack
// are the ScheduledEventClass versions.
#include <cstdint>

#include "game/events/event.hpp"

class StopMovementEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408699b8;
    static constexpr std::int32_t kEventType = 29;

    // Inlined into the factory in the original.
    StopMovementEventClass();

    // Slot 4 (0x140427190) cancels the sender's selected orders.
    void Execute() override;
};

static_assert(sizeof(StopMovementEventClass) == 0x48);

namespace events {
// Factory 0x1404270c0; type getter 0x140427100 (own, registered in the .cpp).
EventClass* Create_Stop_Movement_Event();
std::int32_t Stop_Movement_Event_Type();
}  // namespace events
