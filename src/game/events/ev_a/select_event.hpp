#pragma once
// SelectEventClass (RTTI name): event type 5, 0x248 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class SelectEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408668d0;
    static constexpr std::int32_t kEventType = 5;

    // Inlined into the factory in the original.
    SelectEventClass();

    void Execute() override;                       // slot 4, original 0x1403acbf0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1403acb30
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1403aca60
    // Slot 9: folded return-false stub (0x14013b7d0), unlike the base's return-true.
    bool Unknown_Slot_9() override { return false; }

    std::int32_t Entries_48[127];            // +0x48, 32-bit entries; count in Field_244
    std::int32_t Field_244;                  // +0x244, entry count (7 bits), zeroed by the factory
};

static_assert(sizeof(SelectEventClass) == 0x248);
static_assert(offsetof(SelectEventClass, Entries_48) == 0x48);
static_assert(offsetof(SelectEventClass, Field_244) == 0x244);

namespace events {
// EventFactoryClass<SelectEventClass, 5>: slot 0 (0x1403ac940) creates the event.
EventClass* Create_Select_Event();
// Slot 1 (0x1401d6280) returns the type.
std::int32_t Select_Event_Type();
}  // namespace events
