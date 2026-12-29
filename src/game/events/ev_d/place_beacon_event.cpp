#include "game/foundation/memory.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/events/ev_d/place_beacon_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"

void* PlaceBeaconEventClass::operator new(std::size_t bytes) {
    return foundation::Allocate(bytes);
}

void PlaceBeaconEventClass::operator delete(void* object) noexcept {
    foundation::Deallocate_Sized(object, sizeof(PlaceBeaconEventClass));
}

PlaceBeaconEventClass::PlaceBeaconEventClass() {
    Object_ID = -1;
    Field_4C = 0;
    Field_50 = 0;
    Field_54 = 0;
    Field_58 = 0;
    Field_5C = 0;
    Field_60 = 0;
    Field_64 = -1;
    Type = kEventType;
}

void PlaceBeaconEventClass::Execute() {
    leaf::Spawn_Command_Object_ZT(this);
}

// Scheduled base, Object_ID (16 bits), six quantized floats (table entries 1,
// 2, 3, 9, 10, 11) and Field_64 (Player_Id_Bits). The quantizer 0x140204bd0
// ignores the rdx value the original leaves in the register. Every write runs.
bool PlaceBeaconEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_ID), 0x10);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_4C, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_50, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_54, 3));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_58, 9));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_5C, 0xa));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Field_60, 0xb));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_64), events::Player_Id_Bits());
    return ok;
}
REIMPL_METHOD(0x140436450, PlaceBeaconEventClass, Pack);

// Base-gated. The room check needs 16 + Player_Id_Bits + the widths of table
// entries 1, 2, 3, 9, 10 and 11. Entries are 0x10 bytes from 0x140b09c40 with
// the width at +0xc, so entry n is at 0x140b09c40 + n * 0x10 + 0xc.
bool PlaceBeaconEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!ok) return false;
    const std::int32_t bits = 0x10 + events::Player_Id_Bits() +
                              net::Event_Quantizers()[1].Bits +
                              net::Event_Quantizers()[2].Bits +
                              net::Event_Quantizers()[3].Bits +
                              net::Event_Quantizers()[9].Bits +
                              net::Event_Quantizers()[10].Bits +
                              net::Event_Quantizers()[11].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Object_ID = static_cast<std::int32_t>(stream->Read_Bits(0x10));
    Field_4C = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Field_50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Field_54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Field_58 = static_cast<float>(leaf::Read_Quantized_Field(stream, 9));
    Field_5C = static_cast<float>(leaf::Read_Quantized_Field(stream, 0xa));
    Field_60 = static_cast<float>(leaf::Read_Quantized_Field(stream, 0xb));
    Field_64 = static_cast<std::int32_t>(stream->Read_Bits(events::Player_Id_Bits()));
    return true;
}
REIMPL_METHOD(0x140436310, PlaceBeaconEventClass, Unpack);

namespace events {

EventClass* Create_Place_Beacon_Event() {
    return new PlaceBeaconEventClass();
}
REIMPL_REPLACE(0x140436250, Create_Place_Beacon_Event);

std::int32_t Place_Beacon_Event_Type() {
    return PlaceBeaconEventClass::kEventType;
}
REIMPL_REPLACE(0x1404362b0, Place_Beacon_Event_Type);

}  // namespace events
