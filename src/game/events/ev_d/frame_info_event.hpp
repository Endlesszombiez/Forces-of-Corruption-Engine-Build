#pragma once
// FrameInfoEventClass (RTTI name): event type 0. EventClass (0x28 bytes)
// plus three 32-bit values (0x38 bytes). Pack/Unpack write them with bit
// widths 26 (+0x28), 22 (+0x2c) and 16 (+0x30).
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class FrameInfoEventClass : public EventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876b28;
    static constexpr std::int32_t kEventType = 0;

    // Inlined into the factory in the original; the three values are not
    // initialized there.
    FrameInfoEventClass();
    // Slot 2: folded deleting destructor (0x1404c1b30, shared), declared with
    // no body; it has no members to destroy.
    ~FrameInfoEventClass() override = default;

    void Execute() override;                       // slot 4 (0x1404c1c80)
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1404c1c00)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1404c1b60)

    // Names unknown: the frame information sent with the event.
    std::int32_t Field_28;   // +0x28, 26 bits in the stream
    std::int32_t Field_2C;   // +0x2c, 22 bits
    std::int32_t Field_30;   // +0x30, 16 bits
};

static_assert(sizeof(FrameInfoEventClass) == 0x38);
static_assert(offsetof(FrameInfoEventClass, Field_28) == 0x28);
static_assert(offsetof(FrameInfoEventClass, Field_2C) == 0x2c);
static_assert(offsetof(FrameInfoEventClass, Field_30) == 0x30);

namespace events {
EventClass* Create_Frame_Info_Event();
// Get_type 0x14017d070 is a folded constant stub shared by many events.
inline std::int32_t Frame_Info_Event_Type() { return FrameInfoEventClass::kEventType; }
}  // namespace events
