#pragma once
#include <cstdint>
namespace engine::graphics::fog {
// Shared writable process storage: constructor initializes all 256 entries.
std::uint8_t* Alpha_Table() noexcept;
inline constexpr char Effect_Name[]="SpaceFogOfWar";
inline constexpr char Grid_Texture[]="W_Space_FOW_Grid.tga";
inline constexpr char Reinforcement_Texture[]="W_Space_Reinforce_FOW_Grid.tga";
inline constexpr char Grid_Parameter[]="GridTexture";
// Keep the filename slot writable, as in the original engine data.
const char*& White_Texture_Name() noexcept;
}
