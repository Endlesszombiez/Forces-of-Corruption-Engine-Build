#include "game/application/tactical_controls.hpp"
#include "game/modes/manager.hpp"
#include "game/events/ev_b/retreat_event.hpp"

namespace collision {
// Owner check (0x1403400b0), recovered in collision/owner_services.cpp: true when
// the session's id at +0x1c is not -1.
bool Session_Has_Owner(void* session);
}  // namespace collision

RetreatEventClass::RetreatEventClass() {
    Type = kEventType;
    Mode = 0;
    PlayerID = -1;
}

// The global at 0x140b15418 is the game object; its +0x30 member is the owner
// manager (not recovered). The owner is used through its vtable (slots 14 and
// 15, byte offset 0x1c holds its player id) with no declared class.
void RetreatEventClass::Execute() {
    std::uint8_t* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    std::uint8_t* owner = *reinterpret_cast<std::uint8_t**>(game + 0x30);
    if (owner == nullptr) return;
    if (Mode == 1) {
        if (*reinterpret_cast<std::int32_t*>(owner + 0x1c) != PlayerID) return;
        void** vtable = *reinterpret_cast<void***>(owner);
        reinterpret_cast<void (*)(void*, std::int32_t, bool)>(vtable[15])(owner, PlayerID, true);
        return;
    }
    if (Mode != 0) return;
    // 0x1403400b0 is true when the owner's +0x1c is not -1.
    if (collision::Session_Has_Owner(owner)) return;
    void** vtable = *reinterpret_cast<void***>(owner);
    reinterpret_cast<void (*)(void*, std::int32_t)>(vtable[14])(owner, PlayerID);
    engine::application::Observe_Space_Player_Retreat(PlayerID,owner);
}
REIMPL_METHOD(0x1405325b0, RetreatEventClass, Execute);

// Shared body (identical in five events): null stream check, then the base.
bool RetreatEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool RetreatEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

EventClass* Create_Retreat_Event() {
    return new RetreatEventClass();
}
REIMPL_REPLACE(0x140532510, Create_Retreat_Event);

std::int32_t Retreat_Event_Type() {
    return RetreatEventClass::kEventType;
}
REIMPL_REPLACE(0x140532560, Retreat_Event_Type);

}  // namespace events
