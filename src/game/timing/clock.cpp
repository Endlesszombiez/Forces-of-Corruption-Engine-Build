#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <atomic>
#include <cstdlib>
#include <mutex>
#pragma comment(lib, "winmm.lib")

namespace engine::timing {
namespace {
struct ClockState {
    std::atomic<std::uint32_t> Origin{static_cast<std::uint32_t>(::timeGetTime())};
    std::mutex ProcessLock;
    std::uint32_t ProcessRequests = 0;
    bool ExitRegistered = false;
};
ClockState& State() {
    static ClockState state;
    return state;
}
}
void Shutdown_Process_Timer() {
    auto& state = State();
    std::lock_guard lock(state.ProcessLock);
    while (state.ProcessRequests) {
        ::timeEndPeriod(1);
        --state.ProcessRequests;
    }
}
std::uint32_t Clock_Ticks() noexcept {
    // Initialize the epoch before sampling: Ticks() - Origin() must also work
    // on the first call, without subtracting a later initial sample.
    (void)State();
    return static_cast<std::uint32_t>(::timeGetTime());
}
std::uint32_t Clock_Origin() noexcept { return State().Origin.load(std::memory_order_relaxed); }
void Set_Clock_Origin(std::uint32_t origin) noexcept { State().Origin.store(origin, std::memory_order_relaxed); }
std::uint32_t Reset_Clock() noexcept {
    const auto now = Clock_Ticks();
    Set_Clock_Origin(now);
    return now;
}
std::uint32_t Clock_Elapsed() noexcept {
    const auto origin = Clock_Origin();
    return Elapsed_Since(Clock_Ticks(), origin);
}
std::uint32_t Begin_Timer_Period(std::uint32_t milliseconds) noexcept { return ::timeBeginPeriod(milliseconds); }
std::uint32_t End_Timer_Period(std::uint32_t milliseconds) noexcept { return ::timeEndPeriod(milliseconds); }
std::uint32_t Minimum_Timer_Period() noexcept {
    static const auto minimum = [] {
        TIMECAPS caps{};
        return ::timeGetDevCaps(&caps, sizeof(caps)) == TIMERR_NOERROR ? caps.wPeriodMin : 1U;
    }();
    return minimum;
}
int Initialize_Process_Timer() {
    auto& state = State();
    std::lock_guard lock(state.ProcessLock);
    if (!state.ExitRegistered) {
        const int result = std::atexit(Shutdown_Process_Timer);
        if (result != 0) return result;
        state.ExitRegistered = true;
    }
    if (::timeBeginPeriod(1) == TIMERR_NOERROR) ++state.ProcessRequests;
    Reset_Clock();
    return 0;
}
}

// These entry addresses are dispatch metadata only. All bodies use owned state
// and this module's Windows imports, including the formerly missing destructor.
namespace leaf {
std::int32_t Initialize_Millisecond_Timer_ME() { return engine::timing::Initialize_Process_Timer(); }
std::uint32_t Reset_Timer_Base_LV() { return engine::timing::Reset_Clock(); }
void* Initialize_Timer_OY(void* self) {
    engine::timing::Begin_Timer_Period(1);
    engine::timing::Reset_Clock();
    return self;
}
std::uint32_t End_Timer_Period_ADB() { return engine::timing::End_Timer_Period(1); }
}
REIMPL_REPLACE(0x140014290, leaf::Initialize_Millisecond_Timer_ME);
REIMPL_REPLACE(0x1401fe270, leaf::Reset_Timer_Base_LV);
REIMPL_REPLACE(0x1401fe220, leaf::Initialize_Timer_OY);
REIMPL_REPLACE(0x1407ec6f0, leaf::End_Timer_Period_ADB);
namespace engine::timing {
std::uint32_t Destroy_Timer() { return End_Timer_Period(1); }
}
REIMPL_REPLACE(0x1401fe250, engine::timing::Destroy_Timer);
