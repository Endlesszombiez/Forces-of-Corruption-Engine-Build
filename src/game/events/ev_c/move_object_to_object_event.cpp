#include "game/foundation/memory.hpp"
#include <new>
#include "game/modes/manager.hpp"
#include "game/events/ev_c/move_object_to_object_event.hpp"

#include <cstdint>

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

namespace collision {
// Object lookup by id (0x1402aca60), recovered in collision/object_lookup.cpp.
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision

void* MoveObjectToObjectEventClass::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void MoveObjectToObjectEventClass::operator delete(void* p) noexcept{foundation::Deallocate_Sized(p,sizeof(MoveObjectToObjectEventClass));}

MoveObjectToObjectEventClass::MoveObjectToObjectEventClass() {
    Type = kEventType;

}

// Looks up the object at game->+0x18 with id Unknown_0x48 (0x1402aca60); if it
// exists, moves it with id Unknown_0x4c (0x14039f580, last two arguments 0).
void MoveObjectToObjectEventClass::Execute() {
    auto* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    void* object = collision::Find_Object_By_Id(*reinterpret_cast<void**>(game + 0x18), static_cast<std::uint32_t>(Unknown_0x48));
    if (object == nullptr) return;
    leaf::Start_Hyperspace_AAU(object, Unknown_0x4c, 0);
}
REIMPL_METHOD(0x1403af410, MoveObjectToObjectEventClass, Execute);

// Both 32-bit writes run after the base; the results are combined.
bool MoveObjectToObjectEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 32);
    return ok;
}
// Not registered: 0x1403af3a0 is the same code as EscortEventClass::Pack (ev_a),
// which registers it.

// Quirk: the 64-bit check and both reads run even when the base Unpack failed;
// the base result is returned at the end.
bool MoveObjectToObjectEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x40)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(32));
    return ok;
}
// Not registered: 0x1403af310 is the same code as EscortEventClass::Unpack (ev_a),
// which registers it.

namespace events {

void* Construct_Move_Object_To_Object_Event(void* self){return ::new(self) MoveObjectToObjectEventClass();}

EventClass* Create_Move_Object_To_Object_Event() {
    return new MoveObjectToObjectEventClass();
}
REIMPL_REPLACE(0x1403af250, Create_Move_Object_To_Object_Event);

// Type getter 0x14018ced0 is folded (shared by eight events): not registered.
std::int32_t Move_Object_To_Object_Event_Type() {
    return MoveObjectToObjectEventClass::kEventType;
}

}  // namespace events
