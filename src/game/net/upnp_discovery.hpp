#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/io/dynamic_vector.hpp"
struct IUPnPDevice;
namespace net {
struct GatewayDevice {
    std::wstring Text[12];
    std::uint8_t Nat=0,Mapping=0,Padding[6]{};
    std::wstring Access,Link;
    std::uint32_t Upstream=0,Downstream=0;
    void Swap(GatewayDevice&)noexcept;
};
static_assert(sizeof(std::wstring)==0x20 && sizeof(GatewayDevice)==0x1d0);
static_assert(offsetof(GatewayDevice,Nat)==0x180 && offsetof(GatewayDevice,Access)==0x188);
static_assert(offsetof(GatewayDevice,Link)==0x1a8 && offsetof(GatewayDevice,Upstream)==0x1c8);
// Recovered utility slice, still supplied by the outer NAT owner. Callers
// serialize publication and readers, and initialize COM on the executing thread.
struct UpnpDiscoveryState {
    std::uint8_t Prefix[0x110];
    DynamicVectorClass<GatewayDevice> Devices;
    std::uint8_t Completed;
    std::uint8_t Padding[3];
    std::int32_t CurrentIndex;
};
static_assert(offsetof(UpnpDiscoveryState,Devices)==0x110);
static_assert(offsetof(UpnpDiscoveryState,Completed)==0x128);
static_assert(offsetof(UpnpDiscoveryState,CurrentIndex)==0x12c);
struct UpnpDiscoveryApi;
const UpnpDiscoveryApi& System_Upnp_Discovery_Api();
// Complete finder/tree traversal publishes once. Failure leaves the previous
// records intact, with Completed=false; allocation failure propagates.
bool Discover_Upnp_Gateways(void*,const UpnpDiscoveryApi& = System_Upnp_Discovery_Api());
bool Read_Upnp_Services(void*,IUPnPDevice*,const UpnpDiscoveryApi& = System_Upnp_Discovery_Api());
bool Read_Upnp_Children(void*,IUPnPDevice*,const UpnpDiscoveryApi& = System_Upnp_Discovery_Api());
void Clear_Upnp_Devices(void*)noexcept;
}
