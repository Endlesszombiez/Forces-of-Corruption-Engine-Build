#include "target_randomization.hpp"

namespace engine::simulation {
namespace {
std::uint8_t target_randomization_bypass = 0;
}
std::uint8_t& Target_Randomization_Bypass_Flag() noexcept {
    return target_randomization_bypass;
}
}
