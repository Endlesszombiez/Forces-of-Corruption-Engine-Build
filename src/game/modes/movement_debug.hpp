#pragma once
#include <cstdint>

namespace engine::modes {
// Independent mutable process-lifetime byte for movement-debug drawing.
std::uint8_t& Movement_Debug_Flag() noexcept;
}
