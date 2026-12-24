#include "game/application/development_session.hpp"
#include "game/profile/network_profile.hpp"

#include <bit>
#include <cstdlib>
#include <string>

#include "core/hook.hpp"

using profile_registry::Close_Key;
using profile_registry::Open_Key;
using profile_registry::Read_Bool;
using profile_registry::Read_Dword;
using profile_registry::Write_Bool;
using profile_registry::Write_Dword;

namespace {

// Registers a profile in the global list. The original wrapper passes the
// object pointer twice; its own name is unknown.
void Register_Network_Profile(NetworkProfileClass* profile) {
    profile_registry::Register_Profile(profile, profile);
}

}  // namespace

namespace {
std::string& Network_Section_Name() { static std::string name = "Network"; return name; }
void Release_Network_Section_Name() { std::string().swap(Network_Section_Name()); }
int Initialize_Network_Section_Name() {
    Network_Section_Name() = "Network";
    return std::atexit(Release_Network_Section_Name);
}
}  // namespace
REIMPL_REPLACE(0x140012350, Initialize_Network_Section_Name);
REIMPL_REPLACE(0x1407e6e90, Release_Network_Section_Name);

std::string& NetworkProfileClass::Get_Section_Name() {
    return Network_Section_Name();
}
REIMPL_METHOD(0x140051b50, NetworkProfileClass, Get_Section_Name);

void NetworkProfileClass::Load() {
    std::string key;
    Get_Section_Key(key);
    void* h = nullptr;
    Open_Key(&h, key.c_str(), 1, 1, 0);
    // 16-bit fields are read as DWORDs and truncated, as in the original.
    LANPort = static_cast<std::uint16_t>(Read_Dword(&h, "LANPort", LANPort));
    InternetPort = static_cast<std::uint16_t>(Read_Dword(&h, "InternetPort", InternetPort));
    AllowNAT = Read_Bool(&h, "AllowNAT", AllowNAT);
    DefaultInternetPort = Read_Bool(&h, "DefaultInternetPort", DefaultInternetPort);
    NATPortRangeLow = Read_Dword(&h, "NATPortRangeLow", NATPortRangeLow);
    NATPortRangeHigh = Read_Dword(&h, "NATPortRangeHigh", NATPortRangeHigh);
    LastNATPort = Read_Dword(&h, "LastNATPort", LastNATPort);
    QuickMatchDefault = Read_Dword(&h, "QuickMatchDefault", QuickMatchDefault);
    AllowUPnP = Read_Bool(&h, "AllowUPnP", AllowUPnP);
    AllowWindowsFirewall = Read_Bool(&h, "AllowWindowsFirewall", AllowWindowsFirewall);
    ConnectionSpeed = Read_Dword(&h, "ConnectionSpeed", ConnectionSpeed);
    LobbyLocale = Read_Dword(&h, "LobbyLocale", LobbyLocale);
    QuickmatchFaction = Read_Dword(&h, "QuickmatchFaction", QuickmatchFaction);
    Close_Key(&h);
    if(engine::development::Current().Enabled){const auto port=engine::development::Current().Port;LANPort=InternetPort=static_cast<std::uint16_t>(port);DefaultInternetPort=false;NATPortRangeLow=port+4;NATPortRangeHigh=port+15;LastNATPort=port+4;AllowUPnP=false;AllowWindowsFirewall=false;}
}
REIMPL_METHOD(0x1400517c0, NetworkProfileClass, Load);

void NetworkProfileClass::Save() {
    std::string key;
    Get_Section_Key(key);
    void* h = nullptr;
    Open_Key(&h, key.c_str(), 1, 1, 0);
    Write_Dword(&h, "LANPort", LANPort);
    Write_Dword(&h, "InternetPort", InternetPort);
    Write_Bool(&h, "AllowNAT", AllowNAT);
    Write_Bool(&h, "DefaultInternetPort", DefaultInternetPort);
    Write_Dword(&h, "NATPortRangeLow", NATPortRangeLow);
    Write_Dword(&h, "NATPortRangeHigh", NATPortRangeHigh);
    Write_Dword(&h, "LastNATPort", LastNATPort);
    Write_Dword(&h, "QuickMatchDefault", QuickMatchDefault);
    Write_Bool(&h, "AllowUPnP", AllowUPnP);
    Write_Bool(&h, "AllowWindowsFirewall", AllowWindowsFirewall);
    Write_Dword(&h, "ConnectionSpeed", ConnectionSpeed);
    Write_Dword(&h, "LobbyLocale", LobbyLocale);
    Write_Dword(&h, "QuickmatchFaction", QuickmatchFaction);
    Close_Key(&h);
}
REIMPL_METHOD(0x1400519a0, NetworkProfileClass, Save);

REIMPL_REPLACE(0x1400517b0, Register_Network_Profile);

namespace network_profile {
NetworkProfileClass& Global() noexcept {
    static NetworkProfileClass profile;
    return profile;
}
void Register_Global() { Register_Network_Profile(&Global()); }
Dialog_State& Dialog() noexcept {
    static Dialog_State state{};
    return state;
}
void Capture_Options() noexcept {
    const auto& p = Global(); auto& d = Dialog();
    d.Quickmatch = p.QuickMatchDefault; d.Speed = p.ConnectionSpeed;
    d.Locale = p.LobbyLocale; d.Invalid_Port = p.DefaultInternetPort;
    d.Port = p.InternetPort; d.Nat = p.AllowNAT;
    d.Firewall = p.AllowWindowsFirewall; d.Allow_Upnp = p.AllowUPnP;
}
void Restore_Options() noexcept {
    auto& p = Global(); const auto& d = Dialog();
    p.QuickMatchDefault = d.Quickmatch; p.ConnectionSpeed = d.Speed;
    p.LobbyLocale = d.Locale; p.DefaultInternetPort = d.Invalid_Port != 0;
    p.InternetPort = d.Port; p.AllowNAT = d.Nat != 0;
    p.AllowWindowsFirewall = d.Firewall != 0; p.AllowUPnP = d.Allow_Upnp != 0;
}
}  // namespace network_profile

namespace network_profile {
std::uint32_t Next_NAT_Port() noexcept {
    auto& p = Global();
    auto next = p.LastNATPort + std::uint32_t{1};
    if (std::bit_cast<std::int32_t>(next) > std::bit_cast<std::int32_t>(p.NATPortRangeHigh))
        next = p.NATPortRangeLow;
    p.LastNATPort = next;
    return next;
}
}  // namespace network_profile
REIMPL_REPLACE(0x14002dc40, network_profile::Next_NAT_Port);
