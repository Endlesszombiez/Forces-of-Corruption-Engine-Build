#pragma once
#include <cstdint>

namespace engine::ui {
// The story campaign button in the FoC dialog targets this authored record.
// The configuration is owned by the loaded campaign database.
inline constexpr char Story_Campaign_Name[] = "Full_Story_Campaign_Underworld";
struct Campaign_Menu_State {
    std::int32_t Dialog = -1;
    std::int32_t Difficulty = 1;
    void* Pending = nullptr;
};
inline Campaign_Menu_State& Campaign_Menu() {
    static Campaign_Menu_State state;
    return state;
}
}
