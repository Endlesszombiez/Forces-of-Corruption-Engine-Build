#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
// One mutable fallback for the eleven localized menu names; borrowed identity.
game_stl::String* Empty_Localized_Menu_Name();
const game_stl::String* Peek_Empty_Localized_Menu_Name() noexcept;
void Destroy_Empty_Localized_Menu_Name() noexcept;
// Concurrent mutation/cleanup and access after automatic destruction unsupported.
}
