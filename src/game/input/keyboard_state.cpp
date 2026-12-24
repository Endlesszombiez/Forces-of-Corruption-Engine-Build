#include "keyboard_state.hpp"
namespace engine::input {
std::uint8_t* Keyboard_State() noexcept {static std::uint8_t keys[256]{};return keys;}
}
