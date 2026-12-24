#include "game/foundation/memory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/ev_d/set_marker_id_event.hpp"
#include "game/net/bit_stream.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"

void* SetMarkerIDEventClass::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void SetMarkerIDEventClass::operator delete(void* p) noexcept {foundation::Deallocate_Sized(p,sizeof(SetMarkerIDEventClass));}

SetMarkerIDEventClass::SetMarkerIDEventClass() {
    Object_ID = -1;
    Marker_ID = -1;
    Type = kEventType;
}

// Runs only on the machine where the game object (0x140b15418) reports zero
// from its virtual slot 0xe0 (an owner or player test, not recovered). The
// object at +0x18 of the game object is searched by id (0x1402aca60) and its
// marker field at +0x3b0 is set to Marker_ID.
void SetMarkerIDEventClass::Execute() {
    auto* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    if (game == nullptr) return;
    using Test = std::int32_t (*)(void*);
    auto test = *reinterpret_cast<Test*>(*reinterpret_cast<std::uint8_t**>(game) + 0xe0);
    if (test(game) != 0) return;
    auto* object = static_cast<std::uint8_t*>(
        collision::Find_Object_By_Id(*reinterpret_cast<void**>(game + 0x18), static_cast<std::uint32_t>(Object_ID)));
    if (object == nullptr) return;
    *reinterpret_cast<std::int32_t*>(object + 0x3b0) = Marker_ID;
}
REIMPL_METHOD(0x1405b0660, SetMarkerIDEventClass, Execute);

// Same code as EscortEventClass::Pack (ev_a registers 0x1403af3a0, the same
// folded body). Written out here instead of forwarding to that address, which
// would run the replacement from inside itself.
bool SetMarkerIDEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Marker_ID), 0x20);
    return ok;
}

// Base-gated: the two values are read only when the base unpack succeeded and
// 64 bits fit.
bool SetMarkerIDEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!ok) return false;
    if (!stream->Can_Read_Bits(0x40)) return false;
    Object_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Marker_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    return true;
}
REIMPL_METHOD(0x1405b05d0, SetMarkerIDEventClass, Unpack);

namespace events {

EventClass* Create_Set_Marker_ID_Event() {
    return new SetMarkerIDEventClass();
}
REIMPL_REPLACE(0x1405b0540, Create_Set_Marker_ID_Event);

std::int32_t Set_Marker_ID_Event_Type() {
    return SetMarkerIDEventClass::kEventType;
}
REIMPL_REPLACE(0x1405b0590, Set_Marker_ID_Event_Type);

}  // namespace events
