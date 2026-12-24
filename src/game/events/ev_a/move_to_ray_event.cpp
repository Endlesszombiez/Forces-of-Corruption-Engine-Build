#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/net/float_quantizer.hpp"
#include "game/events/ev_a/move_to_ray_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

MoveToRayEventClass::MoveToRayEventClass() {
    Float_48 = 0;
    Float_4C = 0;
    Float_50 = 0;
    Float_54 = 0;
    Float_58 = 0;
    Float_5C = 0;
    Field_60 = 0;
    Type = kEventType;

}

void MoveToRayEventClass::Execute() {
    // Recovered movement dispatch retains the normal selected-unit eligibility path.
    leaf::Execute_Move_Event_AAE(this);
    static const bool trace = engine::development::Background() &&
                              engine::development::Environment("EAW_FORK_SPACE_CLEARANCE") == "1";
    if (trace) {
        std::fprintf(stderr, "Fork space click executed: type=%d player=%d frame=%d target=%.3f,%.3f,%.3f\n",
                     Type, PlayerID, ExecuteFrame, Float_54, Float_58, Float_5C);
        std::fflush(stderr);
    }
}

// Every write runs; the results are combined. Floats use the quantizing
// writer 0x140204bd0 (stream, value, bits).
bool MoveToRayEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_48, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_4C, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_50, 3));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_54, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_58, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_5C, 3));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_60), 8);
    return ok;
}
REIMPL_METHOD(0x1403ae5f0, MoveToRayEventClass, Pack);

// The availability check is 2 * (sum of three bit-count globals) + 8 bits,
// with the globals at 0x140b09c6c, 0x140b09c5c and 0x140b09c7c (meaning not
// recovered).
bool MoveToRayEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t sum = net::Event_Quantizers()[2].Bits +
                             net::Event_Quantizers()[1].Bits +
                             net::Event_Quantizers()[3].Bits;
    if (!stream->Can_Read_Bits(sum * 2 + 8)) return false;
    Float_48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Float_4C = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Float_50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Float_54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Float_58 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Float_5C = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_60 = static_cast<std::int32_t>(stream->Read_Bits(8));
    return true;
}
REIMPL_METHOD(0x1403ae4e0, MoveToRayEventClass, Unpack);

namespace events {

EventClass* Create_Move_To_Ray_Event() {
    EventClass* event = new MoveToRayEventClass();
    return event;
}
REIMPL_REPLACE(0x1403ae440, Create_Move_To_Ray_Event);

std::int32_t Move_To_Ray_Event_Type() {
    return MoveToRayEventClass::kEventType;
}
// Type getter 0x1401e03e0 is a folded shared constant stub: not registered.

}  // namespace events
