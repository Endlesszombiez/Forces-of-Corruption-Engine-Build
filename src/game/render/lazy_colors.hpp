#pragma once
namespace engine::graphics {
enum class Lazy_Color { Command_Line, Object_Default, Locomotion, Object_Fade, Stealth };
// Each mutable color initializes independently at its original first-use point.
// Storage remains valid for the lifetime of the engine; float arrays need no exit callback.
float* Lazy_Color_Data(Lazy_Color color);
// Recovered interpolation order: subtract, multiply, add, then store each channel.
void Blend_From_Lazy_Color(float* output, const float* target, float factor, Lazy_Color color);
}
