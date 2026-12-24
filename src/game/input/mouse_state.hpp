#pragma once
#include <array>
#include <cstdint>
namespace engine::input {
// Process-lifetime client coordinates, initially zero. Sampling and UI/gameplay
// consumers serialize on the engine thread; stopping a cursor preserves position.
// Contiguous signed storage also supports immediate address-taking consumers.
std::array<std::int32_t,2>& Mouse_Position() noexcept;
}
