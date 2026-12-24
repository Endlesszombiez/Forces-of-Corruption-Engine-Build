#pragma once
#include "game/statics/msvc_stl.hpp"
namespace collision {
enum class Static_Query {Nebula,IonStorm,AsteroidField};
game_stl::Vector<void*>& Static_Query_Objects(Static_Query);
game_stl::Vector<void*>* Peek_Static_Query_Objects(Static_Query) noexcept;
game_stl::Vector<std::uint32_t>& Static_Query_Ids();
game_stl::Vector<std::uint32_t>* Peek_Static_Query_Ids() noexcept;
game_stl::Vector<std::uint32_t>& Nearest_Space_Field_Ids();
game_stl::Vector<std::uint32_t>* Peek_Nearest_Space_Field_Ids() noexcept;
void Shutdown_Nearest_Space_Field_Ids() noexcept;
game_stl::Vector<std::uint32_t>& Overlapping_Mask_Ids();
void Shutdown_Overlapping_Mask_Ids() noexcept;
game_stl::Vector<std::uint32_t>& Ion_Storm_Mask_Ids();
void Shutdown_Ion_Storm_Mask_Ids() noexcept;
void Shutdown_Nebula_Objects() noexcept;
void Shutdown_Ion_Storm_Objects() noexcept;
void Shutdown_Asteroid_Field_Objects() noexcept;
void Shutdown_Static_Query_Ids() noexcept;
}
