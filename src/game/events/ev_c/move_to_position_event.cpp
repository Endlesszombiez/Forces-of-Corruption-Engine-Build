#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/net/float_quantizer.hpp"
#include "game/events/ev_c/move_to_position_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

MoveToPositionEventClass::MoveToPositionEventClass() {
    Type = kEventType;
    Unknown_0x54 = 0;
    Unknown_0x58 = 0;
}

void MoveToPositionEventClass::Execute() {
    leaf::Execute_Position_Order_AAD(this);
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_MINIMAP_TEST") == "1") {
        std::fprintf(stderr, "Fork minimap executed: type=%d player=%d frame=%d target=%.3f,%.3f\n",
                     Type, PlayerID, ExecuteFrame, PosX, PosY);
        std::fflush(stderr);
    }
}

// Position as three quantized floats (tags 1 to 3), then an 8-bit and a 1-bit
// field. Every write runs; the results are combined.
bool MoveToPositionEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, PosX, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, PosY, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, PosZ, 3));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x54), 8);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x58), 1);
    return ok;
}
REIMPL_METHOD(0x1403ad050, MoveToPositionEventClass, Pack);

// The position's bit count is the sum of three globals plus 9. A failed base
// Unpack stops here; the rest is read only when the position block fits.
bool MoveToPositionEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t bits = net::Event_Quantizers()[2].Bits + 9 +
                              net::Event_Quantizers()[3].Bits +
                              net::Event_Quantizers()[1].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    PosX = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    PosY = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    PosZ = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Unknown_0x54 = static_cast<std::int32_t>(stream->Read_Bits(8));
    Unknown_0x58 = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    return true;
}
REIMPL_METHOD(0x1403acf70, MoveToPositionEventClass, Unpack);

namespace events {

EventClass* Create_Move_To_Position_Event() {
    return new MoveToPositionEventClass();
}
REIMPL_REPLACE(0x1403ace90, Create_Move_To_Position_Event);

// Type getter 0x14018ceb0 is folded (shared by 127 events): not registered.
std::int32_t Move_To_Position_Event_Type() {
    return MoveToPositionEventClass::kEventType;
}

}  // namespace events
