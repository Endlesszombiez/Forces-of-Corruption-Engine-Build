#pragma once
#include "game/datapack/dp_f/locomotor_data_pack.hpp"

namespace engine::modes {
// The clamped path accessors share an empty position. Keep it distinct from
// the out-of-range direction and LocomotorSubObject::Default_Key().
alignas(16) inline constinit LocomotorPathKey Empty_Path_Point{};
alignas(16) inline constinit float Empty_Path_Direction[3]{};
}
