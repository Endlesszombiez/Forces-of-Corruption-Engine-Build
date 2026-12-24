#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::ai {
enum class Perception_Parameter_List : std::uint8_t {
    Weighted_Group, Weighted_First_Denominator, Weighted_Second_Denominator,
    Contained_Objects, Ratio_Denominator, Ratio_Numerator, Enemy, Object_Mode, Lua_Bit_Results,
    Count
};
// Each list is shared by the process and initialized lazily. Evaluation code
// controls its contents; access does not clear elements or retained capacity.
game_stl::Vector<std::uint32_t>& Perception_Parameters(Perception_Parameter_List);
// Does not initialize an unused list. An initialized list can be reused after
// explicit cleanup without registering another fallback destructor.
void Destroy_Perception_Parameters(Perception_Parameter_List) noexcept;
template<Perception_Parameter_List List> void Destroy_Perception_Parameters_Entry() {
    Destroy_Perception_Parameters(List);
}
}
