#include "game/players/registry_access.hpp"
#include "game/events/event.hpp"

#include <cstdlib>
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"

namespace {

// The player list (0x140a16fd0); 0x140294a70 returns the local player's id,
// or -1 without a valid current player.
std::int32_t local_player_id() {
    return static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
}

}  // namespace

EventClass::EventClass() {
    Type = -1;
    Next = nullptr;
    Previous = nullptr;
    RefCount = 0;
    PlayerID = local_player_id();
}
REIMPL_CONSTRUCTOR(0x1405126c0, EventClass);

EventClass::~EventClass() {
    // Native base/member destruction owns the full base-event lifetime.
}
REIMPL_DELETING_DESTRUCTOR(0x140512700, EventClass);

// The original slot is _purecall.
void EventClass::Execute() {
    ::_purecall();
}

bool EventClass::Pack(BitStreamClass* stream) {
    return events::Pack_Event_Header(stream, Type, PlayerID);
}
REIMPL_METHOD(0x140512810, EventClass, Pack);

// The type is read by the dispatcher before the event is created; Unpack
// reads only the sender.
bool EventClass::Unpack(BitStreamClass* stream) {
    return events::Unpack_Event_Sender(stream, &PlayerID);
}
REIMPL_METHOD(0x140512730, EventClass, Unpack);

ScheduledEventClass::ScheduledEventClass() {
    ExecuteFrame = -1;
    Targets.IsAllocated = -1;
}
REIMPL_CONSTRUCTOR(0x140512c50, ScheduledEventClass);

ScheduledEventClass::~ScheduledEventClass() {
    // Targets releases its owned array through its native destructor.
}
REIMPL_DELETING_DESTRUCTOR(0x140427140, ScheduledEventClass);

bool ScheduledEventClass::Pack(BitStreamClass* stream) {
    bool ok = EventClass::Pack(stream);
    if (stream != nullptr && ok) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(ExecuteFrame), kExecuteFrameBits);
    }
    return ok;
}
REIMPL_METHOD(0x140512d00, ScheduledEventClass, Pack);

bool ScheduledEventClass::Unpack(BitStreamClass* stream) {
    if (!EventClass::Unpack(stream) || stream == nullptr) return false;
    if (!stream->Can_Read_Bits(kExecuteFrameBits)) return false;
    ExecuteFrame = static_cast<std::int32_t>(stream->Read_Bits(kExecuteFrameBits));
    return true;
}
REIMPL_METHOD(0x140512ca0, ScheduledEventClass, Unpack);
