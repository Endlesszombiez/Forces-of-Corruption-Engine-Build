#pragma once
// FacingEventClass (RTTI name): event type 20. Fields: a float at +0x48 that is
// packed as a 6-bit quantized value (table entry 6), a fixed array of 32-bit
// ids at +0x4c and the count at +0x248 (size 0x250). The original names of
// these fields are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class FacingEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869758;
    static constexpr std::int32_t kEventType = 20;

    // Inlined into the factory in the original.
    FacingEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403aee90: no own dtor.
    // Slots 4/5/6 (0x140409d30, 0x140409c60, 0x140409b80): forwarded.
    void Execute() override;
    // Pack: 6-bit quantized float +0x48, 32-bit count +0x248, then count 32-bit
    // ids at +0x4c.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    float Field_0x48;                // +0x48 (6-bit quantized float); meaning not recovered
    std::int32_t Target_List[0x7f];  // +0x4c 32-bit ids (up to +0x248)
    std::int32_t Target_Count;       // +0x248
};

static_assert(sizeof(FacingEventClass) == 0x250);
static_assert(offsetof(FacingEventClass, Field_0x48) == 0x48);
static_assert(offsetof(FacingEventClass, Target_List) == 0x4c);
static_assert(offsetof(FacingEventClass, Target_Count) == 0x248);

namespace events {
// Factory 0x140409ad0; type getter 0x140409b30 (own, registered in the .cpp).
EventClass* Create_Facing_Event();
std::int32_t Facing_Event_Type();
}  // namespace events
