#include "game/net/float_quantizer.hpp"
#include "game/events/ev_a/move_to_garrison_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

MoveToGarrisonEventClass::MoveToGarrisonEventClass() {
    Field_54 = 0;
    Mask_58 = 0x3fffff;
    Type = kEventType;
}

void MoveToGarrisonEventClass::Execute() {
    leaf::Execute_Garrison_Event_AAC(this);
}

// Every write runs; the results are combined. Floats go through the
// quantizing writer 0x140204bd0 (stream, value, bits).
bool MoveToGarrisonEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_48, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_4C, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_50, 3));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_54), 8);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_58), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_5C), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_60), 32);
    return ok;
}
REIMPL_METHOD(0x1403ad550, MoveToGarrisonEventClass, Pack);

// The availability check uses bit-count globals 0x140b09c6c, 0x140b09c7c and
// 0x140b09c5c (meaning not recovered) plus the 0x68 constant. Nothing is read
// when the base read or the availability check fails.
bool MoveToGarrisonEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t bits = net::Event_Quantizers()[2].Bits + 0x68 +
                              net::Event_Quantizers()[3].Bits +
                              net::Event_Quantizers()[1].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Float_48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Float_4C = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Float_50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_54 = static_cast<std::int32_t>(stream->Read_Bits(8));
    Mask_58 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Field_5C = static_cast<std::int32_t>(stream->Read_Bits(32));
    Field_60 = static_cast<std::int32_t>(stream->Read_Bits(32));
    return true;
}
REIMPL_METHOD(0x1403ad440, MoveToGarrisonEventClass, Unpack);

namespace events {

EventClass* Create_Move_To_Garrison_Event() {
    EventClass* event = new MoveToGarrisonEventClass();
    return event;
}
REIMPL_REPLACE(0x1403ad350, Create_Move_To_Garrison_Event);

std::int32_t Move_To_Garrison_Event_Type() {
    return MoveToGarrisonEventClass::kEventType;
}
REIMPL_REPLACE(0x1403ad3a0, Move_To_Garrison_Event_Type);

}  // namespace events
