#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine_io {
// Shared base-game path. Uses the engine string allocator so recovered setters
// and consumers keep the same ownership contract without original image data.
game_stl::String& Base_Game_Path();
void Clear_Base_Game_Path();
}
