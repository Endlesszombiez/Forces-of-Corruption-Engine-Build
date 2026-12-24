#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::lua {
const void* Event_Type() noexcept;
void* Construct_Event_Value(void* storage);
void* Delete_Event_Value(void*,std::uint32_t flags);
std::uintptr_t Reset_Event_Value(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
// Suffix construction and copy roll back all completed records on exceptions.
game_stl::List* Construct_Event_Lists(game_stl::List*,std::uint64_t count);
}
