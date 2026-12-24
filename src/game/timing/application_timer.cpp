#include "application_timer.hpp"
#include "clock.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <bit>
#include <cmath>
namespace engine::timing {
namespace {
std::int64_t Add(std::int64_t a,std::int64_t b) noexcept {
    return std::bit_cast<std::int64_t>(static_cast<std::uint64_t>(a)+static_cast<std::uint64_t>(b));
}
std::int64_t Subtract(std::int64_t a,std::int64_t b) noexcept {
    return std::bit_cast<std::int64_t>(static_cast<std::uint64_t>(a)-static_cast<std::uint64_t>(b));
}
}
Application_Timer_State& Application_Timer() noexcept {static Application_Timer_State state;return state;}
float Application_Timer_Command(std::int32_t command) noexcept {
    auto& s=Application_Timer();
    auto& available=s.Available;
    auto& paused=s.Paused;
    if (!s.Initialized) {
        s.Initialized=1;
        LARGE_INTEGER frequency;
        available=QueryPerformanceFrequency(&frequency);
        if (available) s.Frequency=frequency.QuadPart;
    }
    if (available) {
        auto counter=s.PausedCounter;
        if (!counter || command==1 || command==4) {
            LARGE_INTEGER value;
            QueryPerformanceCounter(&value);
            counter=value.QuadPart;
        }
        switch (command) {
        case 6: { const auto delta=Subtract(counter,s.LastCounter); s.LastCounter=counter; return static_cast<float>(delta)/static_cast<float>(s.Frequency); }
        case 5: return static_cast<float>(Subtract(counter,s.BaseCounter))/static_cast<float>(s.Frequency);
        case 0: s.BaseCounter=counter; s.PausedCounter=0; paused=0; s.LastCounter=counter; return 0.0f;
        case 1: if (paused) s.BaseCounter=Add(s.BaseCounter,Subtract(counter,s.PausedCounter)); s.LastCounter=counter; s.PausedCounter=0; paused=0; return 0.0f;
        case 2: if (!paused) { s.PausedCounter=counter; s.LastCounter=counter; paused=1; } return 0.0f;
        case 3: s.PausedCounter=Add(s.PausedCounter,s.Frequency/10); return 0.0f;
        case 4: return static_cast<float>(counter)/static_cast<float>(s.Frequency);
        default: return -1.0f;
        }
    }
    float now=s.PausedTime;
    // UCOMISS/JE also selects the clock call for unordered comparisons.
    if (!(now!=0.0f) || std::isnan(now) || command==1 || command==4) {
        auto ticks=engine::timing::Clock_Ticks();
        now=static_cast<float>(static_cast<double>(ticks)*0.001); // 14081c078
    }
    switch (command) {
    case 6: { const float delta=now-s.LastTime; s.LastTime=now; return delta; }
    case 5: return now-s.BaseTime;
    case 0: s.BaseTime=now; paused=0; s.LastTime=now; s.PausedTime=0.0f; return 0.0f;
    case 1: if (paused) s.BaseTime+=now-s.PausedTime; s.LastTime=now; paused=0; s.PausedTime=0.0f; return 0.0f;
    case 2: if (!paused) { s.PausedTime=now; s.LastTime=now; paused=1; } return 0.0f;
    case 3: s.PausedTime+=0.1f; return 0.0f; // 1408007b4
    case 4: return now;
    default: return -1.0f;
    }
}
REIMPL_REPLACE(0x1401a7370,engine::timing::Application_Timer_Command);
}
