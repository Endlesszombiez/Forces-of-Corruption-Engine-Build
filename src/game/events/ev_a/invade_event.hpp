#pragma once
// InvadeEventClass (RTTI name): event type 9, 0x250 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class GameObjectClass;

class InvadeEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140875408;
    static constexpr std::int32_t kEventType = 9;

    // Inlined into the factory in the original.
    InvadeEventClass();

    void Execute() override;                       // slot 4, original 0x14048ff50, recovered in AAE
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x14048fe70
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x14048fd30

    std::int32_t Entries_48[127];            // +0x48, 32-bit entries; count in Field_244 (7 bits)
    std::int32_t Field_244;                  // +0x244, entry count, zeroed by the factory
    std::int32_t Mask_248;                   // +0x248, bit mask (meaning unknown)
    std::uint8_t Flag_24c;                   // +0x24c, zeroed by the factory; 1 bit
    std::uint8_t Unset_24d[3];               // +0x24d, not written by the factory
};

static_assert(sizeof(InvadeEventClass) == 0x250);
static_assert(offsetof(InvadeEventClass, Entries_48) == 0x48);
static_assert(offsetof(InvadeEventClass, Field_244) == 0x244);
static_assert(offsetof(InvadeEventClass, Mask_248) == 0x248);
static_assert(offsetof(InvadeEventClass, Flag_24c) == 0x24c);

namespace events {
// EventFactoryClass<InvadeEventClass, 9>: slot 0 (0x14048fc80) creates the event.
EventClass* Create_Invade_Event();
// Dialog, story and drag orders use the local sender and the same single target flag.
InvadeEventClass* Create_Single_Invasion(const GameObjectClass* unit, const GameObjectClass* planet);
// Slot 1 (0x14006c540) returns the type.
std::int32_t Invade_Event_Type();
}  // namespace events
