#include "build_state.hpp"

namespace engine::production {
namespace {
// Original writable byte a43a88 is initialized to one in the image.
std::uint8_t build_enabled = 1;
}
std::uint8_t& Build_Enabled_Flag() noexcept { return build_enabled; }
}
