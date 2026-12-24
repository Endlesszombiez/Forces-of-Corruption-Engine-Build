#pragma once
#include <cstdint>

namespace engine::simulation {
// Original b3934d is a writable process byte, initially zero. Both targeting
// consumers bypass randomization only when its value is exactly one.
std::uint8_t& Target_Randomization_Bypass_Flag() noexcept;
}
