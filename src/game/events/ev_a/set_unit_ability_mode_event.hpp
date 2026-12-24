#pragma once
// SetUnitAbilityModeEventClass (RTTI name): event type 43, 0x268 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class SetUnitAbilityModeEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086a880;
    static constexpr std::int32_t kEventType = 43;

    // Inlined into the factory in the original.
    SetUnitAbilityModeEventClass();

    void Execute() override;                       // slot 4, original 0x140430270, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x1404300f0
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x14042ff50

    std::int32_t Entries_48[127];            // +0x48, 32-bit entries; count in Field_244
    std::int32_t Field_244;                  // +0x244, entry count (7 bits)
    std::int32_t Field_248;                  // +0x248, 7 bits; meaning unknown
    std::uint8_t Flag_24c;                   // +0x24c, 1 bit; meaning unknown
    std::uint8_t Unset_24d[3];               // +0x24d, not written by the factory
    float Float_250;                         // +0x250, quantized float (1 bit)
    float Float_254;                         // +0x254, quantized float (2 bits)
    float Float_258;                         // +0x258, quantized float (3 bits)
    std::uint8_t Flag_25c;                   // +0x25c, 1 bit; meaning unknown
    std::uint8_t Flag_25d;                   // +0x25d, 1 bit; meaning unknown
    std::uint8_t Unset_25e[2];               // +0x25e, not written by the factory
    std::int32_t Mask_260;                   // +0x260, bit mask (meaning unknown); 32 bits
    std::uint8_t Unset_264[4];               // +0x264, not written by the factory
};

static_assert(sizeof(SetUnitAbilityModeEventClass) == 0x268);
static_assert(offsetof(SetUnitAbilityModeEventClass, Entries_48) == 0x48);
static_assert(offsetof(SetUnitAbilityModeEventClass, Field_244) == 0x244);
static_assert(offsetof(SetUnitAbilityModeEventClass, Field_248) == 0x248);
static_assert(offsetof(SetUnitAbilityModeEventClass, Flag_24c) == 0x24c);
static_assert(offsetof(SetUnitAbilityModeEventClass, Float_250) == 0x250);
static_assert(offsetof(SetUnitAbilityModeEventClass, Float_258) == 0x258);
static_assert(offsetof(SetUnitAbilityModeEventClass, Flag_25c) == 0x25c);
static_assert(offsetof(SetUnitAbilityModeEventClass, Flag_25d) == 0x25d);
static_assert(offsetof(SetUnitAbilityModeEventClass, Mask_260) == 0x260);

namespace events {
// EventFactoryClass<SetUnitAbilityModeEventClass, 43>: slot 0 (0x14042fe60) creates the event.
EventClass* Create_Set_Unit_Ability_Mode_Event();
// Slot 1 (0x14042fed0) returns the type.
std::int32_t Set_Unit_Ability_Mode_Event_Type();
}  // namespace events
