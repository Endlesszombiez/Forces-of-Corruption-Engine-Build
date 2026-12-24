#include "game/net/float_quantizer.hpp"
#include "game/events/ev_c/bombing_run_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"

BombingRunEventClass::BombingRunEventClass() {
    // The factory leaves 0x48-0x57 untouched.
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void BombingRunEventClass::Execute() {
    leaf::Execute_Bombing_Run_Event_AAH(this);
}

// Three quantized floats with tags 1 to 3. Every write runs; the results are combined.
bool BombingRunEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x48, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x4c, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Unknown_0x50, 3));
    return ok;
}
// Not registered: 0x140524650 is the same code as PlanetaryBombardEventClass::Pack
// (ev_a), which registers it.

// The three floats share one bit count: the sum of three globals.
bool BombingRunEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    const std::int32_t bits = net::Event_Quantizers()[1].Bits +
                              net::Event_Quantizers()[2].Bits +
                              net::Event_Quantizers()[3].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Unknown_0x48 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Unknown_0x4c = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Unknown_0x50 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    return true;
}
// Not registered: 0x140524590 is the same code as PlanetaryBombardEventClass::Unpack
// (ev_a), which registers it.

namespace events {

EventClass* Create_Bombing_Run_Event() {
    return new BombingRunEventClass();
}
REIMPL_REPLACE(0x140524510, Create_Bombing_Run_Event);

// Type getter 0x140524550 is owned by this class.
std::int32_t Bombing_Run_Event_Type() {
    return BombingRunEventClass::kEventType;
}
REIMPL_REPLACE(0x140524550, Bombing_Run_Event_Type);

}  // namespace events
