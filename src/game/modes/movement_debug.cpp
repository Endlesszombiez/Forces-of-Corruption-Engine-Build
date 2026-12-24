#include "movement_debug.hpp"

namespace engine::modes {
namespace {
// Original b395e4 starts in the loader-zeroed writable data tail.
std::uint8_t movement_debug{};
}
std::uint8_t& Movement_Debug_Flag() noexcept { return movement_debug; }
}
