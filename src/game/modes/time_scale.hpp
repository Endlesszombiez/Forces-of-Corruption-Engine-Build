#pragma once
#include "game/gameobject/definition_scale.hpp"
#include "game/modes/manager.hpp"

namespace engine::modes {
inline float Scaled_Time(float mode_scale) noexcept {
    return (engine::gameobject::Definition_Scale() * mode_scale) * *Manager_Field<float,0x98>();
}
}
