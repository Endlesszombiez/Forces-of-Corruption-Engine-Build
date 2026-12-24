#include "game/simulation/frame_synchronizer.hpp"
#include "game/events/ev_a/frame_sync_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"

FrameSyncEventClass::FrameSyncEventClass() {
    Type = kEventType;
}

REIMPL_CONSTRUCTOR(0x1404c1d30, FrameSyncEventClass);

void FrameSyncEventClass::Execute() {
 engine::simulation::Dispatch_Frame_Sync(this);
}

// Nothing is written when the base write fails. The two bytes are sign
// extended (movsx) before their 8-bit writes.
bool FrameSyncEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    if (!ok) return false;
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(static_cast<std::int32_t>(Sync_Field_48)), 8);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(static_cast<std::int32_t>(Sync_Field_49)), 8);
    return ok;
}
REIMPL_METHOD(0x1404c1de0, FrameSyncEventClass, Pack);

// Quirk: when the 16 bits are not available the event still succeeds (true)
// and the two bytes are left unread.
bool FrameSyncEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!ok) return false;
    if (!stream->Can_Read_Bits(16)) return true;
    Sync_Field_48 = static_cast<std::int8_t>(stream->Read_Bits(8));
    Sync_Field_49 = static_cast<std::int8_t>(stream->Read_Bits(8));
    return true;
}
REIMPL_METHOD(0x1404c1d60, FrameSyncEventClass, Unpack);

namespace events {

EventClass* Create_Frame_Sync_Event() {
    EventClass* event = new FrameSyncEventClass();
    return event;
}
REIMPL_REPLACE(0x1404c1ce0, Create_Frame_Sync_Event);

std::int32_t Frame_Sync_Event_Type() {
    return FrameSyncEventClass::kEventType;
}
REIMPL_REPLACE(0x1404c1d20, Frame_Sync_Event_Type);

}  // namespace events
