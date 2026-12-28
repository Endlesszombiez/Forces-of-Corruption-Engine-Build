#pragma once
#include "game/statics/msvc_stl.hpp"

namespace engine::production {
// Placement helpers append with the engine allocator and consume from the back.
// Each request owns its storage, including during nested Lua calls.
template<class T>
struct Placement_Buffer {
    game_stl::Vector<T> Values{};
    Placement_Buffer() = default;
    Placement_Buffer(const Placement_Buffer&) = delete;
    Placement_Buffer& operator=(const Placement_Buffer&) = delete;
    ~Placement_Buffer() { if (Values.First) game_stl::Free_Storage(&Values); }
};
}
