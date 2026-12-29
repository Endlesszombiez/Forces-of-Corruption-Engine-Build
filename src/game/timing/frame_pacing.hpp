#pragma once
#include "performance_counter.hpp"
namespace engine::timing {
using Frame_Sleep=void(*)(std::uint32_t);
void Sleep_Frame(std::uint32_t milliseconds);
struct Frame_Pacer {
    std::uint32_t Previous=0;
    std::uint32_t Next_Delay(std::int32_t fps,Performance_Counter& counter=Counter());
    void Wait(std::int32_t fps,Performance_Counter& counter=Counter(),Frame_Sleep sleep=Sleep_Frame);
};
Frame_Pacer& Frame_Pacing() noexcept;
}
