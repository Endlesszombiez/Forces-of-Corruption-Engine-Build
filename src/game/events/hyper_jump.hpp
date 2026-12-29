#pragma once
#include "game/profile/hyper_jump_odds.hpp"
#include <cstdint>
#include <string>

namespace engine::hyper_jump {
// Reserved local operation in the four-bit FleetManagementEvent action field.
inline constexpr int Operation = 15;
struct Offer {
    int Fleet, Origin, Destination, Owner;
    std::uint32_t Roster;
    Odds Chances;
    std::wstring From, To;
};
bool Enabled();
bool Eligible(void* fleet, void* origin, void* destination, bool orbitalSlot = false);
bool Try_Drop(void* fleet, void* origin, void* destination);
void Confirm(const Offer& offer);
void Execute(int player, int fleet, int origin, int destination, int odds, std::uint32_t roster);
void On_Conquest(void* planet, int owner);
}
