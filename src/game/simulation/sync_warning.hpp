#pragma once
#include <cstdint>
namespace engine::simulation {
// Cleared together with the players on mode teardown.
inline std::uint8_t& Sync_Warning_Shown() {
    static std::uint8_t shown = 0;
    return shown;
}
}
