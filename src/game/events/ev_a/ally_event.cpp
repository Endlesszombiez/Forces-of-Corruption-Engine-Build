#include "game/events/ev_a/ally_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"

AllyEventClass::AllyEventClass() {
    Ally_Target = -1;
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void AllyEventClass::Execute() {
    // Original 0x140689be0: not recovered; forwarded to the original.
    leaf::Toggle_Player_Allegiance_WG(this);
}

// An unset target is not sent: Pack fails before the base runs.
bool AllyEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr || Ally_Target == -1) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Ally_Target), events::Player_Id_Bits());
    return ok;
}
REIMPL_METHOD(0x140689b80, AllyEventClass, Pack);

bool AllyEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t bits = events::Player_Id_Bits();
    if (!stream->Can_Read_Bits(bits)) return false;
    Ally_Target = static_cast<std::int32_t>(stream->Read_Bits(bits));
    return true;
}
REIMPL_METHOD(0x140689b00, AllyEventClass, Unpack);

namespace events {

EventClass* Create_Ally_Event() {
    EventClass* event = new AllyEventClass();
    return event;
}
REIMPL_REPLACE(0x140689a70, Create_Ally_Event);

std::int32_t Ally_Event_Type() {
    return AllyEventClass::kEventType;
}
REIMPL_REPLACE(0x140689ac0, Ally_Event_Type);

}  // namespace events
