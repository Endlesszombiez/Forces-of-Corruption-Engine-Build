#pragma once
#include <bit>
#include <cstdint>
#include <xmmintrin.h>

namespace leaf_math {
// Bounded to the preserved FN/FP float sums of squares.
// Precondition: nonnegative finite, signed zero, +infinity or NaN.
// Negative finite/-infinity require native domain reporting and are excluded.
// Keep caller arithmetic/guards in place and retain the current MXCSR.
__declspec(noinline) inline float Sqrt_Sum_Of_Squares(float value) {
    const auto bits = std::bit_cast<std::uint32_t>(value);
    if ((bits & 0x7f800000u) == 0x7f800000u && (bits & 0x007fffffu) != 0u) {
        return std::bit_cast<float>(bits | 0x00400000u);
    }
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
}
}  // namespace leaf_math
