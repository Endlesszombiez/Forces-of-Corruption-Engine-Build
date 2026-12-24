#pragma once
#include "game/net/async_socket.hpp"
#include <vector>
namespace net {
bool Is_Private_Host(std::uint32_t host) noexcept;
void Refresh_Local_Addresses();
void Clear_Local_Addresses();
bool Is_Local_Host(std::uint32_t host);
std::uint32_t First_Private_Address();
std::vector<Endpoint> Local_Address_Snapshot();
}
namespace leaf {void Discover_Local_Addresses_SK();std::uint32_t Find_First_Private_Address();}
