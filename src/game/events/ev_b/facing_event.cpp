#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/net/float_quantizer.hpp"
#include "game/events/ev_b/facing_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"

FacingEventClass::FacingEventClass() {
    Type = kEventType;
    Field_0x48 = 0.0f;
    Target_Count = 0;
}

void FacingEventClass::Execute() {
    leaf::Execute_Group_Move_Order_ZS(this);
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_FACING_TEST") == "1") {
        std::fprintf(stderr, "Fork rotate executed: type=%d player=%d frame=%d angle=%.5f\n",
                     Type, PlayerID, ExecuteFrame, Field_0x48);
        std::fflush(stderr);
    }
}

// Field_0x48 goes through the table-driven quantizer 0x140204bd0 with table
// entry 6 (6 bits). The quantizer ignores the rdx value the original leaves
// in the register, so it is not passed.
bool FacingEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x48, 6));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_Count), 0x20);
    if (ok) {
        for (std::int32_t i = 0; i < Target_Count; ++i) {
            ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_List[i]), 0x20);
            if (!ok) break;
        }
    }
    return ok;
}
REIMPL_METHOD(0x140409c60, FacingEventClass, Pack);

// The original checks that (the global at 0x140b09cac + 32) bits remain before
// reading the quantized value. That global is not named yet (it is a different
// variable from events::Player_Id_Bits at 0x140a16fb4); it is read as it is at
// this point. Reads stop early when the base unpack fails or the count does
// not fit.
bool FacingEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!ok) return false;
    if (!stream->Can_Read_Bits(net::Event_Quantizers()[6].Bits + 0x20)) return false;
    Field_0x48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 6));
    Target_Count = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    // Zero or negative counts read nothing and do not check the stream.
    if (Target_Count <= 0) return ok;
    const auto bits = static_cast<std::int32_t>(static_cast<std::uint32_t>(Target_Count) << 5);
    if (!stream->Can_Read_Bits(bits)) return false;
    for (std::int32_t i = 0; i < Target_Count; ++i) {
        Target_List[i] = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    }
    return ok;
}
REIMPL_METHOD(0x140409b80, FacingEventClass, Unpack);

namespace events {

EventClass* Create_Facing_Event() {
    return new FacingEventClass();
}
REIMPL_REPLACE(0x140409ad0, Create_Facing_Event);

std::int32_t Facing_Event_Type() {
    return FacingEventClass::kEventType;
}
REIMPL_REPLACE(0x140409b30, Facing_Event_Type);

}  // namespace events
