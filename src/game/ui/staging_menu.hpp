#pragma once
#include "game/ui/tutorial_menu.hpp"
#include "game/config/multiplayer.hpp"
#include "game/maps/catalog.hpp"

namespace engine::ui {
struct Custom_Campaign_State : Tutorial_Menu_State {
    int Difficulty = 1, Faction = -1;
    resources::Campaign_Record* Scenario = nullptr;
    config::Multiplayer_Options Options{};
};
inline Custom_Campaign_State& Custom_Campaign() {
    static Custom_Campaign_State state;
    return state;
}
void Refresh_Campaign_Preview(int dialog, resources::Campaign_Record* record);
void Close_Custom_Campaign();
// Local roster has the DynamicVectorClass layout consumed by battle setup and recordings.
struct Skirmish_Player {
    game_stl::WString Name;
    std::uint8_t Pad20[0x70];
    int Color, Faction, Team;
    std::uint8_t Pad9c[4];
    int Slot;
    std::uint8_t Pada4[0x1c], Computer, Padc1[2], Ready, Local, Padc5[0x93];
    int Difficulty;
    std::uint8_t Pad15c[0x7c];
};
static_assert(sizeof(Skirmish_Player) == 0x1d8 && offsetof(Skirmish_Player, Color) == 0x90 &&
              offsetof(Skirmish_Player, Slot) == 0xa0 && offsetof(Skirmish_Player, Ready) == 0xc3 &&
              offsetof(Skirmish_Player, Difficulty) == 0x158);
struct Skirmish_Roster {
    virtual ~Skirmish_Roster();
    Skirmish_Player* Data = nullptr;
    int Count = 0, Capacity = 0;
    void Clear();
};
static_assert(sizeof(Skirmish_Roster) == 0x18);
struct Skirmish_State {
    Skirmish_Roster Players;
    bool Space = false;
    std::string Replay_Path;
    int Slots = 0;
    void* Preview = nullptr;
    std::uint64_t Preview_Size = 0;

    int Dialog = -1, Mode = 2;
    bool From_Single = true, Custom = false;
    std::vector<maps::Record*> Maps;
    maps::Record* Selected = nullptr;
    config::Multiplayer_Options Options{};
};
inline Skirmish_State& Skirmish() {
    static Skirmish_State state;
    return state;
}
void* Skirmish_Faction(int ordinal);
void Close_Skirmish();
}
