#include "game/events/ev_a/invade_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

InvadeEventClass::InvadeEventClass() {
    Field_244 = 0;
    Mask_248 = 0x3fffff;
    Flag_24c = 0;
    Type = kEventType;
}

void InvadeEventClass::Execute() {
    // Dispatch the recovered invasion execution body.
    leaf::Execute_Invasion_Event_AAE(this);
}

// Stops at the first failed write: the flag is written only when the mask,
// the count and every entry succeeded.
bool InvadeEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_248), 32);
    if (!ok) return false;
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_244), 7);
    if (!ok) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Entries_48[i]), 32);
        if (!ok) return false;
    }
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_24c), 1);
    return ok;
}
REIMPL_METHOD(0x14048fe70, InvadeEventClass, Pack);

// Quirk: an entry count of zero ends the read with success, so the flag bit
// that Pack writes is not consumed.
bool InvadeEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!ok) return false;
    if (!stream->Can_Read_Bits(32)) return false;
    Mask_248 = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (!stream->Can_Read_Bits(7)) return false;
    Field_244 = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (Field_244 == 0) return true;
    if (!stream->Can_Read_Bits(Field_244 * 32)) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        Entries_48[i] = static_cast<std::int32_t>(stream->Read_Bits(32));
    }
    if (!stream->Can_Read_Bits(1)) return false;
    Flag_24c = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    return true;
}
REIMPL_METHOD(0x14048fd30, InvadeEventClass, Unpack);

namespace events {

InvadeEventClass* Create_Single_Invasion(const GameObjectClass* unit, const GameObjectClass* planet) {
    if (!unit || !planet) return nullptr;
    auto* event = new InvadeEventClass();
    event->Entries_48[0] = unit->Unknown50;
    event->Field_244 = 1;
    event->Mask_248 = planet->Unknown50;
    event->Flag_24c = 1;
    return event;
}

EventClass* Create_Invade_Event() {
    EventClass* event = new InvadeEventClass();
    return event;
}
REIMPL_REPLACE(0x14048fc80, Create_Invade_Event);

std::int32_t Invade_Event_Type() {
    return InvadeEventClass::kEventType;
}
// Type getter 0x14006c540 is a folded shared constant stub: not registered.

}  // namespace events
