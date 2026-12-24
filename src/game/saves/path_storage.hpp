#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::saves {
inline constexpr char Recordings_Name[]="Recordings";
inline constexpr char Enumeration_Wildcard[]="*";
enum class Path_Kind {Recordings,Directory,Component};
// Distinct mutable identities, initialized once to post-startup defaults.
game_stl::String* Path_Text(Path_Kind);
const game_stl::String* Peek_Path_Text(Path_Kind) noexcept;
void Destroy_Recordings_Path() noexcept;
void Destroy_Save_Directory() noexcept;
void Destroy_Save_Component() noexcept;
int Initialize_Recordings_Path();
int Initialize_Save_Directory();
int Initialize_Save_Component();
// Explicit cleanup does not initialize or restore defaults. Mutation/cleanup
// concurrency and access after automatic holder destruction are unsupported.
}
