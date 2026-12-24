#include "game/events/ev_b/look_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"

LookEventClass::LookEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

// Both floats are written even after a failed write (AND chain). The float
// quantizer 0x140204bd0 takes table entry 4 (4 bits).
bool LookEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x48, 4));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_0x4c, 4));
    return ok;
}
REIMPL_METHOD(0x140689740, LookEventClass, Pack);

// The 0x40-bit check covers both 4-bit quantized reads; they are not re-checked.
bool LookEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x40)) return false;
    Field_0x48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 4));
    Field_0x4c = static_cast<float>(leaf::Read_Quantized_Field(stream, 4));
    return true;
}
REIMPL_METHOD(0x1406896a0, LookEventClass, Unpack);

namespace events {

EventClass* Create_Look_Event() {
    return new LookEventClass();
}
REIMPL_REPLACE(0x140689630, Create_Look_Event);

std::int32_t Look_Event_Type() {
    return LookEventClass::kEventType;
}

}  // namespace events
