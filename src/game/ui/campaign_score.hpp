#pragma once
#include <cstdint>
#include <string>

namespace engine::ui {
// The score dialog and movie callbacks outlive the campaign and its players.
// Menu_Dialogs().Campaign_Score remains the single activity flag.
struct Campaign_Score_State {
    std::int32_t Dialog = -1;
    std::int32_t Mode = -1;
    std::uint8_t Force = 0;
    std::string Movie_A, Movie_B, Movie_C;
};
inline Campaign_Score_State& Campaign_Score() {
    static Campaign_Score_State state;
    return state;
}
} // namespace engine::ui
