#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::animation {
inline constexpr std::size_t Animation_Group_Count=119;
// Stable owned records; complete initialization is published before first use.
game_stl::String* Animation_Group_Names();
const game_stl::String* Peek_Animation_Group_Names() noexcept;
void Destroy_Animation_Group_Names() noexcept;
}
