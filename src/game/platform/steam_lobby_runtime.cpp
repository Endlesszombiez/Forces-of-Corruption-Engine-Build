#include "game/platform/steam_lobby.hpp"
namespace engine::steam {
namespace {
void Acquire(){Acquire_Lobby_Lease(Shared_Lease(),Shared_Context(),Shared_Lifecycle_Api(),&Warning_Message);}
}
const Lobby_Runtime& Lobby_Services(){static const Lobby_Runtime value{Acquire,Release_API};return value;}
Callback_Service& Lobby_Registration(){return Callbacks();}
}
