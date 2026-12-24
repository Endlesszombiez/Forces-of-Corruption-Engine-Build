#include "game/net/float_quantizer.hpp"
#include "game/events/ev_c/reinforce_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

ReinforceEventClass::ReinforceEventClass() {
    Type = kEventType;
    Unknown_0x48 = 0x3fffff;
}

void ReinforceEventClass::Execute() {
    leaf::ReinforcementEvent_Execute_AAU(this);
}

// Object id (32 bits), then three quantized floats (tags 1 to 3). Every write runs.
bool ReinforceEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x4c, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x50, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x54, 3));
    return ok;
}
REIMPL_METHOD(0x140403c10, ReinforceEventClass, Pack);

// The three floats share one bit count: the sum of three globals.
bool ReinforceEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x20)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    const std::int32_t bits = net::Event_Quantizers()[3].Bits +
                              net::Event_Quantizers()[1].Bits +
                              net::Event_Quantizers()[2].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Unknown_0x4c = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Unknown_0x50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Unknown_0x54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    return true;
}
REIMPL_METHOD(0x140403b30, ReinforceEventClass, Unpack);

namespace events {

EventClass* Create_Reinforce_Event() {
    return new ReinforceEventClass();
}
REIMPL_REPLACE(0x140403a60, Create_Reinforce_Event);

// Type getter 0x1401f44b0 is folded (shared by three events): not registered.
std::int32_t Reinforce_Event_Type() {
    return ReinforceEventClass::kEventType;
}

}  // namespace events
