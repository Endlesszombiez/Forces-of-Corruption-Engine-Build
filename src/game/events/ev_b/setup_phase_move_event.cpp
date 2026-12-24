#include "game/net/float_quantizer.hpp"
#include "game/events/ev_b/setup_phase_move_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"

SetupPhaseMoveEventClass::SetupPhaseMoveEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
    Target_ID = -1;
}

void SetupPhaseMoveEventClass::Execute() {
    leaf::Apply_Quantized_Position_WG(this);
}

// Nothing is packed while Target_ID is -1 (the pack fails before the base runs).
bool SetupPhaseMoveEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr || Target_ID == -1) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_ID), 0x20);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x4c, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x50, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x54, 3));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x58, 6));
    return ok;
}
REIMPL_METHOD(0x1405aebb0, SetupPhaseMoveEventClass, Pack);

// The check covers the id and the float fields: the globals 0x140b09cac,
// 0x140b09c5c, 0x140b09c6c and 0x140b09c7c (not named yet) give
// (0x140b09c7c + 0x20) + (0x140b09cac + 0x140b09c5c + 0x140b09c6c) bits.
bool SetupPhaseMoveEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    const std::uint32_t tail = static_cast<std::uint32_t>(net::Event_Quantizers()[6].Bits) +
                               static_cast<std::uint32_t>(net::Event_Quantizers()[1].Bits) +
                               static_cast<std::uint32_t>(net::Event_Quantizers()[2].Bits);
    const auto bits = static_cast<std::int32_t>(static_cast<std::uint32_t>(net::Event_Quantizers()[3].Bits) + 0x20u + tail);
    if (!stream->Can_Read_Bits(bits)) return false;
    Target_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Field_0x4c = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Field_0x50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Field_0x54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_0x58 = static_cast<float>(leaf::Read_Quantized_Field(stream, 6));
    return true;
}
REIMPL_METHOD(0x1405aeac0, SetupPhaseMoveEventClass, Unpack);

namespace events {

EventClass* Create_Setup_Phase_Move_Event() {
    return new SetupPhaseMoveEventClass();
}
REIMPL_REPLACE(0x1405aea30, Create_Setup_Phase_Move_Event);

std::int32_t Setup_Phase_Move_Event_Type() {
    return SetupPhaseMoveEventClass::kEventType;
}
REIMPL_REPLACE(0x1405aea80, Setup_Phase_Move_Event_Type);

}  // namespace events
