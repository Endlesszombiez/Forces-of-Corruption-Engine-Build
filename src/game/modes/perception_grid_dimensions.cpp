#include "perception_grid_dimensions.hpp"
#include "game/config/perception.hpp"
#include <bit>
namespace engine::modes {
Perception_Dimensions Perception_Grid_Dimensions(std::int32_t width,std::int32_t height) {
    const auto divisor=engine::config::Current_Perception_Configuration().Fog_Cells_Per_Threat_Cell;
    const auto offset=static_cast<std::uint32_t>(divisor)-1u;
    return {std::bit_cast<std::int32_t>(offset+static_cast<std::uint32_t>(width))/divisor,
            std::bit_cast<std::int32_t>(offset+static_cast<std::uint32_t>(height))/divisor};
}
}
