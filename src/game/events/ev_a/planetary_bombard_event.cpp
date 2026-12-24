#include "game/net/float_quantizer.hpp"
#include "game/events/ev_a/planetary_bombard_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"

PlanetaryBombardEventClass::PlanetaryBombardEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void PlanetaryBombardEventClass::Execute() {
    // Original 0x14052aff0: not recovered; forwarded to the original.
    leaf::Update_Bombardment_Position_YM(this);
}

// All three float writes run; the results are combined.
bool PlanetaryBombardEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_48, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_4C, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_50, 3));
    return ok;
}
REIMPL_METHOD(0x140524650, PlanetaryBombardEventClass, Pack);

// Availability is checked against the sum of the bit-count globals at
// 0x140b09c5c, 0x140b09c7c and 0x140b09c6c (meaning not recovered).
bool PlanetaryBombardEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t bits = net::Event_Quantizers()[1].Bits +
                              net::Event_Quantizers()[3].Bits +
                              net::Event_Quantizers()[2].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Float_48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Float_4C = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Float_50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    return true;
}
REIMPL_METHOD(0x140524590, PlanetaryBombardEventClass, Unpack);

namespace events {

EventClass* Create_Planetary_Bombard_Event() {
    EventClass* event = new PlanetaryBombardEventClass();
    return event;
}
REIMPL_REPLACE(0x14052af70, Create_Planetary_Bombard_Event);

std::int32_t Planetary_Bombard_Event_Type() {
    return PlanetaryBombardEventClass::kEventType;
}
REIMPL_REPLACE(0x14052afb0, Planetary_Bombard_Event_Type);

}  // namespace events
