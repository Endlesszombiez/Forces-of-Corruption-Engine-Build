#include "game/events/ev_d/garrison_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"

GarrisonEventClass::GarrisonEventClass() {
    Object_ID = 0x3fffff;
    Destination_ID = 0x3fffff;
    Type = kEventType;
}

void GarrisonEventClass::Execute() {
    leaf::Eject_Requested_Garrison_AAL(this);
}

// Scheduled base, then Object_ID and Destination_ID (32 bits each).
bool GarrisonEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Destination_ID), 0x20);
    return ok;
}
// Not registered: 0x1403af3a0 is the same code as EscortEventClass::Pack (ev_a),
// which registers it.

// Unlike most events here, the base result does not gate the reads: the two
// values are read whenever 64 bits fit, and the return value is the base result.
bool GarrisonEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x40)) return false;
    Object_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Destination_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    return ok;
}
// Not registered: 0x1403af310 is the same code as EscortEventClass::Unpack (ev_a),
// which registers it.

namespace events {

EventClass* Create_Garrison_Event() {
    return new GarrisonEventClass();
}
REIMPL_REPLACE(0x140440a80, Create_Garrison_Event);

}  // namespace events
