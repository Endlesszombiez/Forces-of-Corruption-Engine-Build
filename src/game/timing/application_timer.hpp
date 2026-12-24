#pragma once
#include <cstdint>
namespace engine::timing {
// One application clock, shared by renderer nesting and device reset. Initial
// backend/paused flags match the recovered initialized data; counters start zero.
struct Application_Timer_State {
    std::int32_t Initialized=0;
    std::int64_t Frequency=0, PausedCounter=0, LastCounter=0, BaseCounter=0;
    float LastTime=0, BaseTime=0, PausedTime=0;
    std::int32_t Available=1, Paused=1;
};
Application_Timer_State& Application_Timer() noexcept;
// 0 reset,1 resume,2 pause,3 step 0.1s,4 absolute,5 elapsed,6 delta.
float Application_Timer_Command(std::int32_t command) noexcept;
}
