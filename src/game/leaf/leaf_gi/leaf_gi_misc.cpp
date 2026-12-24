#include "game/foundation/math_runtime.hpp"
#include "game/io/archive_manager.hpp"
// Leaf group gi: small routines on object fields. Original names are unknown
// for all of them; the names describe what each routine does.

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_gi/leaf_api_gi.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"

namespace leaf {

// 0x14020d980. Original name unknown. Takes two objects whose centres are at
// floats +0x10 (x) and +0x14 (y), and a direction (x, y floats). The radii are
// 0x14020d140 of each object along the direction. Returns 0 when the radii sum
// to 0 (a NaN sum does not take this exit) or when the signed projection of
// the centre offset lies outside [-sum, sum]. Otherwise it returns
// (sum - |projection|) / smaller radius, clamped to [0, 1]. The comparisons are
// written as the original's comiss/ja sequence, so a NaN projection passes the
// range test, and a NaN fraction is returned as is.
float Overlap_Fraction_Along_Axis(const void* first_void, const void* second_void,
                                  const float* direction) {
    const auto* first = static_cast<const float*>(first_void);
    const auto* second = static_cast<const float*>(second_void);
    const float radius_a = leaf::Abs_Weighted_Pair_Sum(first, direction);
    const float radius_b = leaf::Abs_Weighted_Pair_Sum(second, direction);
    const float sum = radius_b + radius_a;
    if (sum == 0.0f) {
        return 0.0f;
    }
    const float projection = (second[5] - first[5]) * direction[1] + (second[4] - first[4]) * direction[0];
    if (projection > sum) {
        return 0.0f;
    }
    if (-sum > projection) {
        return 0.0f;
    }
    const float abs_projection = static_cast<float>(
        foundation::Absolute(static_cast<double>(projection)));  // fabs
    // minss xmm8, xmm9: (radius_a < radius_b) ? radius_a : radius_b.
    const float smaller = (radius_a < radius_b) ? radius_a : radius_b;
    const float fraction = (sum - abs_projection) / smaller;
    if (0.0f > fraction) {
        return 0.0f;
    }
    // minss of 1.0 (.rdata 0x1407ffaf8) with the fraction.
    return (1.0f < fraction) ? 1.0f : fraction;
}
REIMPL_REPLACE(0x14020d980, leaf::Overlap_Fraction_Along_Axis);

}  // namespace leaf


