#include "game/events/ev_c/fleet_management_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

FleetManagementEventClass::FleetManagementEventClass() {
    Type = kEventType;
    Unknown_0x48 = 0x3fffff;
    Unknown_0x4c = 0x3fffff;
    Unknown_0x50 = 0x3fffff;
    Unknown_0x54 = 0x3fffff;
    Unknown_0x5c = -2;
}

void FleetManagementEventClass::Execute() {
    leaf::FleetManagementEvent_Execute_AAU(this);
}

// Every write runs; the results are combined. The write order is 0x50, 0x48,
// 0x4c, 0x60 (4 bits), 0x5c (6 bits), 0x54, 0x58.
bool FleetManagementEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x50), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Operation), 4);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x5c), 6);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x54), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x58), 32);
    return ok;
}
REIMPL_METHOD(0x1405af190, FleetManagementEventClass, Pack);

// The first 96 bits are all-or-nothing. The 4-bit and 6-bit fields each clear the
// result when the stream is short, but the reads after them still run.
bool FleetManagementEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x60)) return false;
    Unknown_0x50 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(32));
    bool ok = true;
    if (stream->Can_Read_Bits(4)) {
        Operation = static_cast<std::int32_t>(stream->Read_Bits(4));
    } else {
        ok = false;
    }
    if (stream->Can_Read_Bits(6)) {
        Unknown_0x5c = static_cast<std::int32_t>(stream->Read_Bits(6));
    } else {
        ok = false;
    }
    Unknown_0x54 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x58 = static_cast<std::int32_t>(stream->Read_Bits(32));
    return ok;
}
REIMPL_METHOD(0x1405af070, FleetManagementEventClass, Unpack);

namespace events {

EventClass* Create_Fleet_Management_Event() {
    return new FleetManagementEventClass();
}
REIMPL_REPLACE(0x1405aefb0, Create_Fleet_Management_Event);

// Type getter 0x14006c530 is folded (shared by thirteen events): not registered.
std::int32_t Fleet_Management_Event_Type() {
    return FleetManagementEventClass::kEventType;
}

}  // namespace events
