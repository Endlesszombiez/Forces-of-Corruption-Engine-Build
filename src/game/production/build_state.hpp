#pragma once
#include <cstdint>

namespace engine::production {
// One independent mutable process-lifetime byte. Zero disables starting production builds.
std::uint8_t& Build_Enabled_Flag() noexcept;
}
