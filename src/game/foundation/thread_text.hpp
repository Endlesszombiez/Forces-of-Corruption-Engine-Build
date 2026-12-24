#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
// Separate per-thread borrowed scratch strings. Results live until the next call
// to the same helper on this thread; native thread exit releases owned capacity.
game_stl::String* Trim_Thread_Text(const char* text);
game_stl::String* Uppercase_Thread_Text(const game_stl::String* text);
}
