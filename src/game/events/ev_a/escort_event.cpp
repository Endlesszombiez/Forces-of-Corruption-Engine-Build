#include "game/events/ev_a/escort_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"

EscortEventClass::EscortEventClass() {
    Escort_Field_48 = 0;
    Escort_Field_4C = 0;
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void EscortEventClass::Execute() {
    // Original 0x1403b0040: not recovered; forwarded to the original.
    leaf::Move_Group_To_Target_ZW(this);
}

// Both 32-bit writes run even when the base write fails.
bool EscortEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Escort_Field_48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Escort_Field_4C), 32);
    return ok;
}
REIMPL_METHOD(0x1403af3a0, EscortEventClass, Pack);

// The 64-bit availability check runs even when the base read failed; only
// the result of the base read is returned, and the fields are read anyway.
bool EscortEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(64)) return false;
    Escort_Field_48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Escort_Field_4C = static_cast<std::int32_t>(stream->Read_Bits(32));
    return ok;
}
REIMPL_METHOD(0x1403af310, EscortEventClass, Unpack);

namespace events {

EventClass* Create_Escort_Event() {
    EventClass* event = new EscortEventClass();
    return event;
}
REIMPL_REPLACE(0x1403affb0, Create_Escort_Event);

std::int32_t Escort_Event_Type() {
    return EscortEventClass::kEventType;
}
REIMPL_REPLACE(0x1403b0000, Escort_Event_Type);

}  // namespace events
