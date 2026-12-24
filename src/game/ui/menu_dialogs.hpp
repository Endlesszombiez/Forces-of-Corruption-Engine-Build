#pragma once
#include <cstdint>

namespace engine::ui {
// Separate from the main menu. Its dialog is released on Back or on transfer
// to another screen, including the deferred tutorial choice.
struct Single_Player_State {
    std::int32_t Dialog = -1;
    std::uint8_t Active = 0;
    std::uint32_t Hint_Started = 0, Hint_Clock = 0;
};
inline Single_Player_State& Single_Player() {
    static Single_Player_State state;
    return state;
}

// The multiplayer menu and the network lobbies have separate lifetimes.
inline std::int32_t& Multiplayer_Dialog_Id() {
    static std::int32_t id = -1;
    return id;
}

// These dialogs can outlive the mode being cleared by the player exit path.
struct Menu_Dialog_Activity {
    std::uint8_t Campaign_Score = 0, Main_Campaign = 0, Lan_Lobby = 0;
};
inline Menu_Dialog_Activity& Menu_Dialogs() {
    static Menu_Dialog_Activity activity;
    return activity;
}
}
