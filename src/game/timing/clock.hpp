#pragma once
#include <cstdint>

namespace engine::timing {
// WinMM milliseconds, modulo 2^32. The epoch is owned by this engine.
std::uint32_t Clock_Ticks() noexcept;
std::uint32_t Clock_Origin() noexcept;
void Set_Clock_Origin(std::uint32_t origin) noexcept;
std::uint32_t Reset_Clock() noexcept;
constexpr std::uint32_t Elapsed_Since(std::uint32_t now, std::uint32_t origin) noexcept {
    return now - origin;
}
std::uint32_t Clock_Elapsed() noexcept;
// Each successful begin must have one matching end with the same period.
std::uint32_t Begin_Timer_Period(std::uint32_t milliseconds) noexcept;
std::uint32_t End_Timer_Period(std::uint32_t milliseconds) noexcept;
std::uint32_t Minimum_Timer_Period() noexcept;
// Recovered process initializer owns its atexit callback and balances all of its
// successful requests. Object timer requests retain their explicit destructor.
int Initialize_Process_Timer();
void Shutdown_Process_Timer();
}
