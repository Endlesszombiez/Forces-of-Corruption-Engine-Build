#include "game/leaf/leaf_fp/leaf_api_fp.hpp"
// Leaf group fp: float rounding and vector normalization. Original names are
// unknown for both; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"

#include <xmmintrin.h>

#include <cstdint>

namespace leaf_fp {
namespace {

// ---- 0x14022f9f0 -----------------------------------------------------------
// Original name unknown. Rounds a float to an int, away from zero: for x >= 0 it
// is the ceiling and for x < 0 the floor, and an integral x is returned as is.
// NaN takes the negative branch (comiss sets CF for unordered operands), where
// the comparison fails and the truncated value (0x80000000 for NaN) is returned.
std::int32_t Round_Away_From_Zero(float value) {
    const std::int32_t truncated = _mm_cvttss_si32(_mm_set_ss(value));
    const auto truncated_up = static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) + 1u);
    const auto truncated_down = static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) - 1u);
    if (!(value >= 0.0f)) {
        return static_cast<float>(truncated) > value ? truncated_down : truncated;
    }
    return value <= static_cast<float>(truncated) ? truncated : truncated_up;
}

// ---- 0x1402346a0 -----------------------------------------------------------
// Original name unknown. Normalizes the four floats at v in place (a quaternion
// or 4-vector). The squared length is summed in order x, y, z, w. If it is not
// zero (NaN counts as not zero, like the original's unordered jump), the length
// comes from sqrtf (0x140776d48) and each component is multiplied by
// 1.0f / length (the 1.0f constant is read at 0x1407ffaf8).
void Normalize_Float4_In_Place(float* v) {
    const float length_squared = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
    if (length_squared != 0.0f) {
        const float length = leaf_math::Sqrt_Sum_Of_Squares(length_squared);
        const float inverse = (1.0f) / length;
        v[0] = v[0] * inverse;
        v[1] = v[1] * inverse;
        v[2] = v[2] * inverse;
        v[3] = v[3] * inverse;
    }
}

}  // namespace
}  // namespace leaf_fp

REIMPL_REPLACE(0x14022f9f0, leaf_fp::Round_Away_From_Zero);
REIMPL_REPLACE(0x1402346a0, leaf_fp::Normalize_Float4_In_Place);
namespace leaf_fp { void Normalize_Float4_In_Place_Entry(float* v) { Normalize_Float4_In_Place(v); } }  // 0x1402346a0

namespace leaf_fp { std::int32_t Round_Away_From_Zero_Entry(float value) { return Round_Away_From_Zero(value); } }
