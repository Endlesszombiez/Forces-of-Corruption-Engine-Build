#include "game/players/deferred_players.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/quit_game_event.hpp"

#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"

QuitGameEventClass::QuitGameEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void QuitGameEventClass::Execute() {
    // Player lookup in the player list (0x140a16fd0). The quit notification
    // (0x140488190 on the object 0x14004fd50 returns) is not recovered.
    auto* player = static_cast<std::uint8_t*>(
        collision::Find_Owner_By_Index(::players::Primary_Field<void>(), PlayerID));
    player[0x63] = 1;   // the player's "has quit" flag; the player class is not recovered
    leaf::Send_Player_Quit_Event_ZB(statics::Quit_Handler_Singleton(), player);

    ::players::Append_Deferred_Player(PlayerID);
}
REIMPL_METHOD(0x140499420, QuitGameEventClass, Execute);

bool QuitGameEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool QuitGameEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

EventClass* Create_Quit_Game_Event() {
    return new QuitGameEventClass();
}
REIMPL_REPLACE(0x1404993a0, Create_Quit_Game_Event);

std::int32_t Quit_Game_Event_Type() {
    return QuitGameEventClass::kEventType;
}
REIMPL_REPLACE(0x1404993e0, Quit_Game_Event_Type);

}  // namespace events
