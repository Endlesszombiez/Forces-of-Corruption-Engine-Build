#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::production {
struct Estimate_Time {std::uint8_t Used;std::uint8_t Padding[3];float Time;};
static_assert(sizeof(Estimate_Time)==8&&offsetof(Estimate_Time,Time)==4);
game_stl::Vector<Estimate_Time>* Estimate_Tables();
void Clear_Estimate_Tables();
}
