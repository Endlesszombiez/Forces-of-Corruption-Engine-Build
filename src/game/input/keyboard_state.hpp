#pragma once
#include <cstdint>
namespace engine::input {
// Shared Windows translation state;only modifier entries change between resets.
std::uint8_t* Keyboard_State() noexcept;
}
