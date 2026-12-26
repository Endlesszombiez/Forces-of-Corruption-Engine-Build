#pragma once
#include <atomic>

namespace engine::verbose {
// The game thread applies settings. Producers include the loading thread.
inline constinit std::atomic<bool> active{false};
inline bool Enabled() noexcept { return active.load(std::memory_order_acquire); }
void Configure() noexcept;
void Debug_Event(const char* function, unsigned line, const char* pattern) noexcept;
void Log(const char* channel, const char* format, ...) noexcept;
}
