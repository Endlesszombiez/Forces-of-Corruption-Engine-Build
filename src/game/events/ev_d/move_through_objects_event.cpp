#include "game/events/ev_d/move_through_objects_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"

MoveThroughObjectsEventClass::MoveThroughObjectsEventClass() {
    Field_60 = 0x3fffff;
    Type = kEventType;
}

MoveThroughObjectsEventClass::~MoveThroughObjectsEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x1403c4200, MoveThroughObjectsEventClass);

void MoveThroughObjectsEventClass::Execute() {
    leaf::Send_Player_Fleets_ABA(this);
}

// The count excludes the optional raid destination. Truncating a longer
// route to eight bits would make a waypoint decode as that destination.
bool MoveThroughObjectsEventClass::Pack(BitStreamClass* stream) {
    if (!stream || Object_IDs.size() > 255 || !ScheduledEventClass::Pack(stream)) return false;
    if (!stream->Write_Bits(static_cast<std::uint32_t>(Object_IDs.size()), 8)) return false;
    for (auto id : Object_IDs) {
        if (!stream->Write_Bits(static_cast<std::uint32_t>(id), 32)) return false;
    }
    return stream->Write_Bits(static_cast<std::uint32_t>(Field_60), 32);
}
REIMPL_METHOD(0x1403c4390, MoveThroughObjectsEventClass, Pack);

bool MoveThroughObjectsEventClass::Unpack(BitStreamClass* stream) {
    if (!stream || !ScheduledEventClass::Unpack(stream) || !stream->Can_Read_Bits(8)) return false;
    const auto count = stream->Read_Bits(8);
    // Validate the entire route and trailing destination before replacing
    // either field on an event reused by the dispatcher.
    if (!stream->Can_Read_Bits(static_cast<int>((count + 1) * 32))) return false;
    Object_IDs.resize(count);
    for (auto& id : Object_IDs) id = static_cast<std::int32_t>(stream->Read_Bits(32));
    Field_60 = static_cast<std::int32_t>(stream->Read_Bits(32));
    return true;
}
REIMPL_METHOD(0x1403c42a0, MoveThroughObjectsEventClass, Unpack);

namespace events {

EventClass* Create_Move_Through_Objects_Event() {
    return new MoveThroughObjectsEventClass();
}
REIMPL_REPLACE(0x1403c4160, Create_Move_Through_Objects_Event);

}  // namespace events
