#include "game/events/ev_b/galactic_sell_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"

GalacticSellEventClass::GalacticSellEventClass() {
    Type = kEventType;
    Target_ID = kNoTarget;
}
REIMPL_CONSTRUCTOR(0x140532690, GalacticSellEventClass);

void GalacticSellEventClass::Execute() {
    leaf::Destroy_Object_And_Refund_ZT(this);
}

// A sell with no target (kNoTarget) is not sent: Pack fails before the base runs.
bool GalacticSellEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr || Target_ID == kNoTarget) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_ID), 0x20);
    return ok;
}
REIMPL_METHOD(0x140532740, GalacticSellEventClass, Pack);

bool GalacticSellEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x20)) return false;
    Target_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    return true;
}
REIMPL_METHOD(0x1405326c0, GalacticSellEventClass, Unpack);

namespace events {

EventClass* Create_Galactic_Sell_Event() {
    return new GalacticSellEventClass();
}
REIMPL_REPLACE(0x140532630, Create_Galactic_Sell_Event);

std::int32_t Galactic_Sell_Event_Type() {
    return GalacticSellEventClass::kEventType;
}
REIMPL_REPLACE(0x140532680, Galactic_Sell_Event_Type);

}  // namespace events
