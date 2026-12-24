#pragma once
#include <cstdint>

namespace engine::ui {
// Both the slider refresh and the multiplayer gate count requests in the
// same rolling 45-second window. Only the two most recent can affect it.
struct Gameplay_Speed_History {
    std::uint32_t Ticks[2]{};
    unsigned Count = 0;

    bool Available(std::uint32_t now) noexcept {
        while (Count && now - Ticks[0] > 45000u) {
            Ticks[0] = Ticks[1];
            --Count;
        }
        return Count < 2;
    }
    void Record(std::uint32_t now) noexcept {
        if (Count == 2) {
            Ticks[0] = Ticks[1];
            --Count;
        }
        Ticks[Count++] = now;
    }
};

struct Gameplay_Options_State {
    std::int32_t Id = -1;
    bool Active = false;
    bool Difficulty_Visible = false;
    Gameplay_Speed_History Speed;
};
inline Gameplay_Options_State& Gameplay_Options() noexcept {
    static constinit Gameplay_Options_State state{};
    return state;
}
void Close_Gameplay_Options();
void Reset_Gameplay_Speed_History();
void Set_Gameplay_Defaults();
void Read_Gameplay_Checkboxes();
int Selected_Gameplay_Difficulty();
}
