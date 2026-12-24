#pragma once
#include "game/statics/msvc_stl.hpp"
#include <type_traits>

namespace engine::modes {
// Keep temporary lists alive through callbacks without exposing shared storage.
template<class T>
struct Collision_Scratch {
    static_assert(std::is_trivially_destructible_v<T>);
    game_stl::Vector<T> Values{};
    Collision_Scratch()=default;
    Collision_Scratch(const Collision_Scratch&)=delete;
    ~Collision_Scratch() {if(Values.First)game_stl::Free_Storage(&Values);}
};
inline bool Draw_Collision_Paths=false;
}
