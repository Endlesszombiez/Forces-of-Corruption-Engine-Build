#include "game/events/ev_c/tactical_build_event.hpp"

#include "game/foundation/memory.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

void* TacticalBuildEventClass::operator new(std::size_t bytes) {
    return foundation::Allocate(bytes);
}

void TacticalBuildEventClass::operator delete(void* object) noexcept {
    foundation::Deallocate_Sized(object, sizeof(TacticalBuildEventClass));
}

TacticalBuildEventClass::TacticalBuildEventClass() {
    Type = kEventType;
    Unknown_0x48 = 0x3fffff;
    // The factory stores a 64-bit -1 over 0x4c-0x53.
    Unknown_0x4c = -1;
    Unknown_0x50 = -1;
}

void TacticalBuildEventClass::Execute() {
    leaf::Start_Event_Construction_AAF(this);
}

// The last field is packed with the player id width (events::Player_Id_Bits).
bool TacticalBuildEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 16);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x50), events::Player_Id_Bits());
    return ok;
}
REIMPL_METHOD(0x1405d7820, TacticalBuildEventClass, Pack);

// The base result does not stop the reads: the block is checked after the base
// runs, and the reads happen when the check passes. The base result is returned.
bool TacticalBuildEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    const std::int32_t id_bits = events::Player_Id_Bits();
    if (!stream->Can_Read_Bits(id_bits + 0x30)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(16));
    Unknown_0x50 = static_cast<std::int32_t>(stream->Read_Bits(id_bits));
    return ok;
}
REIMPL_METHOD(0x1405d7780, TacticalBuildEventClass, Unpack);

namespace events {

EventClass* Create_Tactical_Build_Event() {
    return new TacticalBuildEventClass();
}
REIMPL_REPLACE(0x1405d76e0, Create_Tactical_Build_Event);

std::int32_t Tactical_Build_Event_Type() {
    return TacticalBuildEventClass::kEventType;
}
REIMPL_REPLACE(0x1405d7730, Tactical_Build_Event_Type);

}  // namespace events
