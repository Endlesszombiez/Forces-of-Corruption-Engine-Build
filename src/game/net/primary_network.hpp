#pragma once
#include "game/net/connection_manager.hpp"
namespace net {
inline constexpr char kPrimaryHandlerName[]="PacketHandler Thread";
inline constexpr char kDefaultNetworkName[]="NoName";
// Primary transport lifetime is serialized by its application owner. Returned
// manager identity is stable; borrowed handler/connection pointers cannot span
// reconfiguration/teardown.
// NAT/COM/firewall ownership remains in the outer application bootstrap.
ConnectionManager* Primary_Connections();
void* Primary_Handler();
template<class T=void>T* Primary_Handler_As(){return static_cast<T*>(Primary_Handler());}
int Primary_Connection_Count();
std::atomic<std::uint8_t>& Primary_Network_Initialized();
// Outer application mode lease (original 0x140a60dd4), separate from transport
// readiness and NAT ownership. Initialization marks it even on a bind failure.
std::atomic<std::uint8_t>& Network_Mode_Initialized();
// The outer application bootstrap owns this separate NAT lease marker. Native
// transport setup/teardown never claims or releases the actual NAT utility.
std::atomic<std::uint8_t>& Primary_Nat_Lease();
bool Configure_Primary_Network(std::uint16_t port,bool privateBind);
// Consumes the caller's socket reference on success and failure, and clears
// its holder. The socket implements the recovered ten-slot AsyncSocket ABI.
bool Configure_Primary_Custom(const char* name,void** socket);
void Shutdown_Primary_Network();
void Shutdown_Primary_Services();
bool Primary_Endpoint_Is_Local(const void* endpoint);
int Initialize_Primary_Connections();
}
