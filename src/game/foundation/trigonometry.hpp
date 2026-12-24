#pragma once
namespace foundation {
// Ordered binary32 pi * 2 / 360 * degrees; honors MXCSR rounding and status.
float Degrees_To_Radians(float degrees) noexcept;
float Sine(float value);
float Cosine(float value);
// Initialized once from CPUID and OS AVX register support; no original CRT state.
bool Fused_Trigonometry_Available() noexcept;
bool Fused_Trigonometry_Enabled() noexcept;
// Returns false if enabling fused arithmetic is unsupported. Scalar always works.
bool Set_Fused_Trigonometry(bool enabled) noexcept;
}
