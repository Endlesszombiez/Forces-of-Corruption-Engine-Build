#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
// Shared recovered MSVC wide-string operations; Copy returns the heap move
// destination, or null for inline copies (including all sixteen SSO bytes).
void* Copy_Wide_String(game_stl::WString*,const game_stl::WString*);
void* Assign_Wide_String(game_stl::WString*,const wchar_t*,std::uint64_t);
}
