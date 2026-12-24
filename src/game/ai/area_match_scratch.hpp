#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
// Independent process-wide scratch lists, initialized only on first access.
// Access retains existing elements and capacity; the evaluator resets contents.
game_stl::Vector<game_stl::String>& Area_Match_Strings();
game_stl::Vector<void*>& Area_Match_Keys();
// Explicit cleanup does not initialize unused lists or register another lifetime.
void Destroy_Area_Match_Strings() noexcept;
void Destroy_Area_Match_Keys() noexcept;
}
