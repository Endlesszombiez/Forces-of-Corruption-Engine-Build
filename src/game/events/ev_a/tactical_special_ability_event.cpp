#include "game/events/ev_a/tactical_special_ability_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"

TacticalSpecialAbilityEventClass::TacticalSpecialAbilityEventClass() {
    Mask_48 = 0x3fffff;
    Count_4c = 0;
    Field_24c = 0;
    Field_250 = 0;
    Field_254 = 0;
    Type = kEventType;
}

void TacticalSpecialAbilityEventClass::Execute() {
    leaf::Execute_Group_Attack_ZS(this);
}

// Every write runs (the entry loop included); the results are combined.
bool TacticalSpecialAbilityEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Count_4c), 7);
    for (std::int32_t i = 0; i < Count_4c; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Entries_50[i]), 32);
    }
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_24c), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_250), 7);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_254), 32);
    return ok;
}
REIMPL_METHOD(0x140429700, TacticalSpecialAbilityEventClass, Pack);

// Quirk: a zero entry count returns success straight away, so Mask_48,
// Field_24c, Field_250 and Field_254 are not read even though Pack writes them.
bool TacticalSpecialAbilityEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(7)) return false;
    Count_4c = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (Count_4c == 0) return true;
    if (!stream->Can_Read_Bits(Count_4c * 32)) return false;
    for (std::int32_t i = 0; i < Count_4c; ++i) {
        Entries_50[i] = static_cast<std::int32_t>(stream->Read_Bits(32));
    }
    if (!stream->Can_Read_Bits(32)) return false;
    Mask_48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (!stream->Can_Read_Bits(32)) return false;
    Field_24c = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (!stream->Can_Read_Bits(7)) return false;
    Field_250 = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (!stream->Can_Read_Bits(32)) return false;
    Field_254 = static_cast<std::int32_t>(stream->Read_Bits(32));
    return true;
}
REIMPL_METHOD(0x1404293c0, TacticalSpecialAbilityEventClass, Unpack);

namespace events {

EventClass* Create_Tactical_Special_Ability_Event() {
    EventClass* event = new TacticalSpecialAbilityEventClass();
    return event;
}
REIMPL_REPLACE(0x1404291f0, Create_Tactical_Special_Ability_Event);

std::int32_t Tactical_Special_Ability_Event_Type() {
    return TacticalSpecialAbilityEventClass::kEventType;
}
REIMPL_REPLACE(0x140429250, Tactical_Special_Ability_Event_Type);

}  // namespace events
