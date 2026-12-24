#pragma once
// LookEventClass (RTTI name): event type 4. Two floats at +0x48 and +0x4c,
// each packed as a 4-bit quantized value (size 0x50). Execute is the folded
// empty body (0x14001fa90), so it is declared inline here, not registered.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class LookEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b5670;
    static constexpr std::int32_t kEventType = 4;

    // Inlined into the factory in the original (the factory sets no fields).
    LookEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403af2c0: no own dtor.
    void Execute() override {}  // slot 4: folded empty body (0x14001fa90)
    // Slot 5 (0x140689740) and slot 6 (0x1406896a0): forwarded.
    // Pack: quantized float +0x48, then quantized float +0x4c (4 bits each).
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    float Field_0x48;   // +0x48 (4-bit quantized float); meaning not recovered
    float Field_0x4c;   // +0x4c (4-bit quantized float); meaning not recovered
};

static_assert(sizeof(LookEventClass) == 0x50);
static_assert(offsetof(LookEventClass, Field_0x48) == 0x48);
static_assert(offsetof(LookEventClass, Field_0x4c) == 0x4c);

namespace events {
// Factory 0x140689630; the type getter 0x14001fc30 is a shared folded stub.
EventClass* Create_Look_Event();
std::int32_t Look_Event_Type();
}  // namespace events
