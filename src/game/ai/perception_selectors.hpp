#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
game_stl::Vector<std::uint32_t>& Perception_Selector(std::uintptr_t recovered_id);
void Clear_Perception_Selector(std::uintptr_t recovered_id);
template<std::uintptr_t Id> void Clear_Perception_Selector_Entry(){Clear_Perception_Selector(Id);}
}
