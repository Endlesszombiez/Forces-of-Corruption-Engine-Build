#pragma once
namespace gameobject {
// Twelve frames at 30 Hz. Preserve the rounding of the two float operations.
inline constexpr float Reaction_Blend_Time = (1.0f / 30.0f) * 12.0f;
inline float& Reaction_Animation_Blend() noexcept {
    static float seconds = Reaction_Blend_Time;
    return seconds;
}
}
