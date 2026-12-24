#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ui {
// Standalone faction prefix; retained across ordinary CommandBar reloads.
game_stl::String& Component_Texture_Prefix();
std::uint32_t Component_Pixel_Snap(void*);
int Initialize_Component_Texture_Prefix();
void Shutdown_Component_Texture_Prefix() noexcept;
}
