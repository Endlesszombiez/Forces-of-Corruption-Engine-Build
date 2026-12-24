#pragma once
#include <cstdint>
namespace engine::modes {
struct Perception_Dimensions {std::int32_t Width,Height;};
// Read the bound divisor at the recovered world-grid publication point. Wrapped
// numerator arithmetic and signed division are retained,including invalid inputs.
Perception_Dimensions Perception_Grid_Dimensions(std::int32_t,std::int32_t);
}
