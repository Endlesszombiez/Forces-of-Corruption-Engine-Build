#include "formation_altitude.hpp"

namespace engine::modes {
namespace {
// Original b395e5 starts in the loader-zeroed writable data tail.
std::uint8_t hold_current_altitude{};
}
std::uint8_t& Hold_Current_Altitude_Flag() noexcept { return hold_current_altitude; }
}
