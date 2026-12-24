#pragma once
#include <cstdint>
namespace engine::camera {
// Shared across camera receivers; reading never initializes or resets motion.
std::int32_t& Last_Sampled_Frame() noexcept;
}
