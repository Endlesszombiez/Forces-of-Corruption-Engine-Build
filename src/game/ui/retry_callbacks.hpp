#pragma once
#include <cstdint>
namespace engine::ui {
// The readiness ABI returns EAX; consumers test only AL.
struct Retry_Callback_Pair {void (*Open)();std::uint32_t (*Ready)();};
inline Retry_Callback_Pair& Retry_Callbacks() noexcept {static constinit Retry_Callback_Pair pair{};return pair;}
}
