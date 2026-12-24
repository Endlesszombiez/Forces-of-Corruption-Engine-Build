#pragma once
// NetworkProfileClass: LAN/Internet connection settings stored in the profile
// key's "Network" section. Vtable 0x1408024d8 (three slots, inherited from
// RegistryProfileClass). RTTI name NetworkProfileClass. Static image defaults
// and the last field establish the 0x30-byte profile layout.
#include <cstddef>
#include <cstdint>

#include "game/profile/registry_profile.hpp"

class NetworkProfileClass : public RegistryProfileClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408024d8;

    void Load() override;
    void Save() override;
    std::string& Get_Section_Name() override;

    std::uint32_t ConnectionSpeed = 0;       // +0x08 "ConnectionSpeed"
    std::uint32_t LobbyLocale = 0xffffffff;           // +0x0c "LobbyLocale"
    std::uint16_t LANPort = 1234;               // +0x10 "LANPort" (DWORD, truncated to 16 bits on load)
    std::uint16_t InternetPort = 1234;          // +0x12 "InternetPort"
    bool AllowNAT = true;                       // +0x14 "AllowNAT"
    bool DefaultInternetPort = true;            // +0x15 "DefaultInternetPort"
    std::uint32_t NATPortRangeLow = 1234;       // +0x18 "NATPortRangeLow"
    std::uint32_t NATPortRangeHigh = 32767;      // +0x1c "NATPortRangeHigh"
    std::uint32_t LastNATPort = 1234;           // +0x20 "LastNATPort"
    bool AllowUPnP = true;                      // +0x24 "AllowUPnP"
    bool AllowWindowsFirewall = true;           // +0x25 "AllowWindowsFirewall"
    std::uint32_t QuickMatchDefault = 1;     // +0x28 "QuickMatchDefault"
    std::uint32_t QuickmatchFaction = 0;     // +0x2c "QuickmatchFaction"
};

static_assert(offsetof(NetworkProfileClass, ConnectionSpeed) == 0x08);
static_assert(offsetof(NetworkProfileClass, LANPort) == 0x10);
static_assert(offsetof(NetworkProfileClass, AllowNAT) == 0x14);
static_assert(offsetof(NetworkProfileClass, NATPortRangeLow) == 0x18);
static_assert(offsetof(NetworkProfileClass, AllowUPnP) == 0x24);
static_assert(offsetof(NetworkProfileClass, QuickmatchFaction) == 0x2c);

static_assert(sizeof(NetworkProfileClass) == 0x30);

namespace network_profile {
NetworkProfileClass& Global() noexcept;
void Register_Global();
// Increment with DWORD wrap and the original signed upper-bound comparison.
std::uint32_t Next_NAT_Port() noexcept;

// Original network-dialog state. Invalid_Port mirrors DefaultInternetPort's
// shared byte; cancel restores only the eight captured settings, not faction.
struct Dialog_State {
    std::uint8_t Active, In_Game, Multiplayer, Invalid_Port;
    std::uint32_t Start_Tick, Last_Update;
    std::uint32_t Quickmatch, Speed, Locale;
    std::uint16_t Port;
    std::uint8_t Nat, Firewall, Allow_Upnp;
};
static_assert(sizeof(Dialog_State) == 0x20);
static_assert(offsetof(Dialog_State, Start_Tick) == 4);
static_assert(offsetof(Dialog_State, Last_Update) == 8);
static_assert(offsetof(Dialog_State, Quickmatch) == 0xc);
static_assert(offsetof(Dialog_State, Port) == 0x18);
static_assert(offsetof(Dialog_State, Allow_Upnp) == 0x1c);
Dialog_State& Dialog() noexcept;
void Capture_Options() noexcept;
void Restore_Options() noexcept;
}  // namespace network_profile
