#pragma once
// MoveToObjectEventClass (RTTI name): event type 2, a move order to an object.
// Fields: a 32-bit id at +0x48, a fixed array of 32-bit ids at +0x4c and the
// count at +0x248 (size 0x250). The original names are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class MoveToObjectEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866ba0;
    static constexpr std::int32_t kEventType = 2;

    // Inlined into the factory in the original.
    MoveToObjectEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403aee90: no own dtor.
    // Slots 4/5/6 (0x1403af090, 0x1403aefc0, 0x1403aeee0): forwarded.
    void Execute() override;
    // Pack: 32-bit +0x48, 32-bit count +0x248, then count 32-bit ids at +0x4c.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Target_ID;          // +0x48 (32 bits packed); meaning not recovered
    std::int32_t Target_List[0x7f];  // +0x4c 32-bit ids (up to +0x248)
    std::int32_t Target_Count;       // +0x248
};

static_assert(sizeof(MoveToObjectEventClass) == 0x250);
static_assert(offsetof(MoveToObjectEventClass, Target_ID) == 0x48);
static_assert(offsetof(MoveToObjectEventClass, Target_List) == 0x4c);
static_assert(offsetof(MoveToObjectEventClass, Target_Count) == 0x248);

namespace events {
// Factory 0x1403aee00; the type getter 0x14018cec0 is a shared folded stub.
EventClass* Create_Move_To_Object_Event();
std::int32_t Move_To_Object_Event_Type();
}  // namespace events
