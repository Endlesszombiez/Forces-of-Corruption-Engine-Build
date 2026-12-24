#include "fog_state.hpp"
namespace engine::visibility {
std::uint8_t& Fog_Of_War_Enabled() noexcept {
    static std::uint8_t enabled=1;
    return enabled;
}
}
