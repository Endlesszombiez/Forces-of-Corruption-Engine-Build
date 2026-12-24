#pragma once
#include "game/platform/lobby_storage.hpp"
#include "game/platform/steam_context.hpp"
#include "game/platform/steam_call_result.hpp"
namespace engine::steam {
struct Browser_Owner {
    std::uint8_t Prefix[0xc0];Call_Result Result;
    std::uint8_t Middle[0x228];Lobby_Descriptors Lobbies;
    std::uint8_t Tail[0x20],Ready;
};
static_assert(offsetof(Browser_Owner,Result)==0xc0 && offsetof(Browser_Owner,Lobbies)==0x310 && offsetof(Browser_Owner,Ready)==0x348);
struct Browser_Runtime {Interfaces*(*Context)();Callback_Service&(*Registration)();};
const Browser_Runtime& Browser_Services();
std::uint32_t Read_Lobby_Info(std::uint64_t,Lobby_Descriptor&);
void Populate_Lobbies(void*,const std::int32_t*);
std::uintptr_t Request_Lobbies(void*);
}
