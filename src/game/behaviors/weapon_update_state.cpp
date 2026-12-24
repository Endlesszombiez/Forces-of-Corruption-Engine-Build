#include "weapon_update_state.hpp"

namespace weapons {
namespace {
// Original writable byte a28640 is initialized to one in the image.
std::uint8_t update_enabled = 1;
}
std::uint8_t& Update_Enabled_Flag() noexcept { return update_enabled; }
}
