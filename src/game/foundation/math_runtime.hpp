#pragma once
namespace foundation {
// Preserve SQRTSS rounding/denormal controls, signed zero, and NaN payloads.
// Domain errors use this engine's native CRT, including its installed math handler.
float Square_Root(float value);
// Recovered binary32 acos value graph for finite inputs in [-1, 1].
// NaNs are quieted by payload bits; out-of-domain reporting uses the native CRT.
// Preserves MXCSR controls; the original small/-1 paths set precision status.
float Arc_Cosine(float value);
// Float y/x calling convention; this engine owns CRT special-value/error handling.
float Arc_Tangent2(float y,float x);
// Double counterpart with SQRTSD and the native CRT domain handler.
double Square_Root_Double(double value);
// Sign-bit removal only: preserve signaling/quiet NaN payloads without exceptions.
double Absolute(double value) noexcept;
}

namespace foundation {
// Original443ce0; ordered binary32 x*x+y*y+z*z followed by native Square_Root.
float Vector_Length3(const float* value);
}
