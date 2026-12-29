#pragma once
#include <xmmintrin.h>

namespace engine::graphics {

// Boolean-only Query_Ray_Box for a fresh hit record (fraction 1). The
// direction here is the full segment delta, never the unit vector.
class Segment_Box_Test {
    __m128 origin, delta, nonzero, divisor;

    static __m128 XYZ(const float* p) noexcept {
        return _mm_set_ps(0.f, p[2], p[1], p[0]);
    }
    static __m128 Select(__m128 mask, __m128 yes, __m128 no) noexcept {
        return _mm_or_ps(_mm_and_ps(mask, yes), _mm_andnot_ps(mask, no));
    }
public:
    explicit Segment_Box_Test(const float* ray) noexcept
        : origin(XYZ(ray)), delta(XYZ(ray + 6)),
          nonzero(_mm_cmpneq_ps(delta, _mm_setzero_ps())),
          divisor(Select(nonzero, delta, _mm_set1_ps(1.f))) {}

    bool Intersects(const float* bounds) const noexcept {
        const auto center = XYZ(bounds);
        const auto half = XYZ(bounds + 3);
        const auto low = _mm_sub_ps(center, half);
        const auto high = _mm_add_ps(half, center);
        const auto below = _mm_cmpgt_ps(low, origin);
        const auto outside = _mm_or_ps(below, _mm_cmpgt_ps(origin, high));
        if (!_mm_movemask_ps(outside)) return true;

        // Select the low plane first, even for malformed reversed bounds.
        // Keep the division and rounding order of Query_Box_Candidate.
        const auto active = _mm_and_ps(outside, nonzero);
        const auto plane = Select(below, low, high);
        const auto distance = _mm_sub_ps(_mm_and_ps(active, plane), _mm_and_ps(active, origin));
        const auto candidate = Select(active, _mm_div_ps(distance, divisor), _mm_set1_ps(-1.f));

        // MAXSS selects the second operand on ties or unordered input.
        // Thus Y replaces X only for Y > X, then Z only for Z > best.
        const auto y = _mm_shuffle_ps(candidate, candidate, _MM_SHUFFLE(1,1,1,1));
        const auto z = _mm_movehl_ps(candidate, candidate);
        const auto best = _mm_max_ss(z, _mm_max_ss(y, candidate));
        const float t = _mm_cvtss_f32(best);
        if (!(t >= 0.f && t < 1.f)) return false;

        const auto fraction = _mm_shuffle_ps(best, best, _MM_SHUFFLE(0,0,0,0));
        const auto ties = _mm_movemask_ps(_mm_cmpeq_ps(candidate, fraction));
        const auto axis = ties & -ties;
        const auto point = _mm_add_ps(_mm_mul_ps(fraction, delta), origin);
        const auto miss = _mm_or_ps(_mm_cmpgt_ps(low, point), _mm_cmpgt_ps(point, high));
        return (_mm_movemask_ps(miss) & ~axis) == 0;
    }
};
}
