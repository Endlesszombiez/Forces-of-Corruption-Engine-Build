#pragma once
#include "game/platform/lobby_storage.hpp"
#include "game/platform/steam_call_result.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_workshop.hpp"
#include "game/net/internet_player.hpp"
#include "game/config/multiplayer.hpp"
namespace engine::steam {
struct Lobby_Callback {
    const void* Table;
    std::uint8_t Flags,Padding[3];
    std::int32_t Id;
    void* Owner;
    Result_Function Function;
};
static_assert(sizeof(Lobby_Callback)==0x20 && offsetof(Lobby_Callback,Function)==0x18);
struct Lobby {
    Lobby_Callback Callbacks[6];
    Call_Result Results[4];
    Lobby_Descriptor Descriptor;
    config::Multiplayer_Options Options;
    std::uint32_t State;
    game_stl::WString Wide_Name;
    game_stl::String Name,Identity;
    net::Internet_Players Players,Other_Players;
    Message_Queue Messages;
    Lobby_Descriptors Lobbies;
    Workshop_Items Workshop;
    std::int32_t Index;
    std::uint32_t Pending;
    std::uint8_t Ready,Workshop_Complete,Api_Lease,Padding34b[5];
};
static_assert(sizeof(Lobby)==0x350 && offsetof(Lobby,Descriptor)==0x160);
static_assert(offsetof(Lobby,Options)==0x230 && offsetof(Lobby,State)==0x254);
static_assert(offsetof(Lobby,Wide_Name)==0x258 && offsetof(Lobby,Identity)==0x298);
static_assert(offsetof(Lobby,Players)==0x2b8 && offsetof(Lobby,Messages)==0x2e8);
static_assert(offsetof(Lobby,Lobbies)==0x310 && offsetof(Lobby,Workshop)==0x328 && offsetof(Lobby,Ready)==0x348);
static_assert(offsetof(Lobby,Api_Lease)==0x34a);
struct Lobby_Runtime {void(*Acquire)();std::uintptr_t(*Release)();};
const Lobby_Runtime& Lobby_Services();
// Strong acquisition guarantee for the native owner; legacy Acquire retains its ABI.
void Acquire_Lobby_Lease(Lease_State&,Provider&,Lifecycle_Api,Warning_Hook);
Callback_Service& Lobby_Registration();
void* Construct_Lobby(void*);
void Reset_Lobby(void*);
void Destroy_Lobby(void*);
Lobby* Get_Lobby();
void Clear_Lobby();
void Reset_Lobby_Holder_Table() noexcept;
}
