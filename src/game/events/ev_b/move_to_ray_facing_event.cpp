#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/net/float_quantizer.hpp"
#include "game/events/ev_b/move_to_ray_facing_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

MoveToRayFacingEventClass::MoveToRayFacingEventClass() {
    Type = kEventType;
    Field_0x48 = 0.0f;
    Field_0x4c = 0.0f;
    Field_0x50 = 0.0f;
    Field_0x54 = 0.0f;
    Field_0x58 = 0.0f;
    Field_0x5c = 0.0f;
    Field_0x60 = 0.0f;
    Field_0x64 = 0;
}

void MoveToRayFacingEventClass::Execute() {
    leaf::Execute_Facing_Order_AAD(this);
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_FACING_TEST") == "1") {
        std::fprintf(stderr, "Fork facing executed: type=%d player=%d frame=%d target=%.2f,%.2f angle=%.5f\n",
                     Type, PlayerID, ExecuteFrame, Field_0x54, Field_0x58, Field_0x60);
        std::fflush(stderr);
    }
}

// Every write runs (AND chain) even after a failed one. The quantizer 0x140204bd0
// takes the table entry as its last argument: 1, 2, 3, 1, 2, 3, 6 bits.
bool MoveToRayFacingEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x48, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x4c, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x50, 3));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x54, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x58, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x5c, 3));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x60, 6));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x64), 8);
    return ok;
}
REIMPL_METHOD(0x1403aeac0, MoveToRayFacingEventClass, Pack);

// The check covers the whole packed event: (global 0x140b09cac + 8) plus twice
// the sum of the globals 0x140b09c5c, 0x140b09c6c and 0x140b09c7c. These
// globals are not named yet. Reads happen after a check only; the 8-bit field
// is read last.
bool MoveToRayFacingEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    const std::uint32_t sum = static_cast<std::uint32_t>(net::Event_Quantizers()[6].Bits) + 8u;
    const std::uint32_t tail = static_cast<std::uint32_t>(net::Event_Quantizers()[1].Bits) +
                               static_cast<std::uint32_t>(net::Event_Quantizers()[2].Bits) +
                               static_cast<std::uint32_t>(net::Event_Quantizers()[3].Bits);
    const auto bits = static_cast<std::int32_t>(sum + tail * 2u);
    if (!stream->Can_Read_Bits(bits)) return false;
    Field_0x48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Field_0x4c = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Field_0x50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_0x54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Field_0x58 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Field_0x5c = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_0x60 = static_cast<float>(leaf::Read_Quantized_Field(stream, 6));
    Field_0x64 = static_cast<std::int32_t>(stream->Read_Bits(8));
    return true;
}
REIMPL_METHOD(0x1403ae990, MoveToRayFacingEventClass, Unpack);

namespace events {

EventClass* Create_Move_To_Ray_Facing_Event() {
    return new MoveToRayFacingEventClass();
}
REIMPL_REPLACE(0x1403ae8e0, Create_Move_To_Ray_Facing_Event);

std::int32_t Move_To_Ray_Facing_Event_Type() {
    return MoveToRayFacingEventClass::kEventType;
}
REIMPL_REPLACE(0x1403ae940, Move_To_Ray_Facing_Event_Type);

}  // namespace events
