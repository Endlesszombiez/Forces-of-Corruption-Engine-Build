#pragma once
#include <cstdint>

namespace weapons {
// One independent mutable process-lifetime byte. Zero disables weapon updates.
std::uint8_t& Update_Enabled_Flag() noexcept;
}
