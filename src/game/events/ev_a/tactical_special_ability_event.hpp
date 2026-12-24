#pragma once
// TacticalSpecialAbilityEventClass (RTTI name): event type 40, 0x258 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class TacticalSpecialAbilityEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869c90;
    static constexpr std::int32_t kEventType = 40;

    // Inlined into the factory in the original.
    TacticalSpecialAbilityEventClass();

    void Execute() override;                       // slot 4, 0x140429960
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x140429700
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x1404293c0

    std::int32_t Mask_48;                    // +0x48, bit mask (meaning unknown); 32 bits
    std::int32_t Count_4c;                   // +0x4c, entry count (7 bits)
    std::int32_t Entries_50[127];            // +0x50, 32-bit entries; count in Count_4c
    std::int32_t Field_24c;                  // +0x24c, 32 bits; meaning unknown
    std::int32_t Field_250;                  // +0x250, 7 bits; meaning unknown
    std::int32_t Field_254;                  // +0x254, 32 bits; meaning unknown
};

static_assert(sizeof(TacticalSpecialAbilityEventClass) == 0x258);
static_assert(offsetof(TacticalSpecialAbilityEventClass, Mask_48) == 0x48);
static_assert(offsetof(TacticalSpecialAbilityEventClass, Count_4c) == 0x4c);
static_assert(offsetof(TacticalSpecialAbilityEventClass, Entries_50) == 0x50);
static_assert(offsetof(TacticalSpecialAbilityEventClass, Field_24c) == 0x24c);
static_assert(offsetof(TacticalSpecialAbilityEventClass, Field_254) == 0x254);

namespace events {
// EventFactoryClass<TacticalSpecialAbilityEventClass, 40>: slot 0 (0x1404291f0) creates the event.
EventClass* Create_Tactical_Special_Ability_Event();
// Slot 1 (0x140429250) returns the type.
std::int32_t Tactical_Special_Ability_Event_Type();
}  // namespace events
