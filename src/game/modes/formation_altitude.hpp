#pragma once
#include <cstdint>

namespace engine::modes {
// Shared mutable process-lifetime byte; nonzero retains an object's current Z.
std::uint8_t& Hold_Current_Altitude_Flag() noexcept;
}
