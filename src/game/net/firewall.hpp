#pragma once
#include <windows.h>
#include <netfw.h>
#include <cstdint>
#include <string>
#include "game/io/dynamic_vector.hpp"

namespace net {
// Slice of NATUtilsClass. The caller owns the containing utility and serializes
// access on its COM apartment. No original CRT blocks may cross this boundary.
struct FirewallState {
    std::uint8_t Prefix[0x50];
    INetFwMgr* Manager;
    INetFwPolicy* Policy;
    INetFwProfile* Profile;
    std::uint8_t Registered;
    std::uint8_t Padding[7];
    DynamicVectorClass<std::uint32_t> Ports;
    DynamicVectorClass<std::wstring> Protocols;
};
static_assert(offsetof(FirewallState, Manager)==0x50);
static_assert(offsetof(FirewallState, Registered)==0x68);
static_assert(offsetof(FirewallState, Ports)==0x70);
static_assert(offsetof(FirewallState, Protocols)==0x88);
static_assert(sizeof(FirewallState)==0xa0 && sizeof(std::wstring)==0x20);
// The default provider calls Windows directly. Tests supply real in-process COM
// interface implementations; no mutable global provider or success shortcut.
struct FirewallApi {
    HRESULT (WINAPI* Create)(REFCLSID,LPUNKNOWN,DWORD,REFIID,LPVOID*);
    BSTR (WINAPI* AllocateString)(const OLECHAR*);
    void (WINAPI* FreeString)(BSTR);
    std::wstring (*ModulePath)();
};
const FirewallApi& System_Firewall_Api();
std::wstring Network_Friendly_Name();
void Set_Network_Friendly_Name(std::wstring);
bool Initialize_Firewall(void*, const FirewallApi& = System_Firewall_Api());
bool Register_Firewall_Application(void*, const FirewallApi& = System_Firewall_Api());
bool Remove_Firewall_Application(void*, const FirewallApi& = System_Firewall_Api());
bool Open_Firewall_Port(void*, std::uint16_t, const std::wstring&,
                        const FirewallApi& = System_Firewall_Api());
bool Close_Firewall_Port(void*, std::uint16_t, const std::wstring&,
                         const FirewallApi& = System_Firewall_Api());
// Failed removals retain tracking for retry and release COM references before
// the caller leaves its apartment. Retry reacquires interfaces without adding
// an application rule. The legacy entry has a void result.
bool Close_Firewall_Ports(void*, bool removeApplication,
                          const FirewallApi& = System_Firewall_Api());
}
