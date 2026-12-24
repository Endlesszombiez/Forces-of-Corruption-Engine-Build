#pragma once
#include <bit>
#include <cstdint>
#include <emmintrin.h>

namespace engine::ai {
// In-place Floyd-Warshall for the galactic and land AI. Initialization sets
// every diagonal to zero. No unsigned candidate can lower it, so row k and
// column k are fixed during pass k, even if the packed costs wrap.
inline void Resolve_Execution_Paths(std::uint32_t* distances, std::int32_t* predecessors,
                                    std::int64_t count) noexcept {
    constexpr auto unreachable = UINT32_MAX;
    const auto infinity = _mm_set1_epi32(-1);
    const auto sign = _mm_set1_epi32(INT32_MIN);
    for (std::int64_t k = 0; k < count; ++k) {
        const auto* via = distances + k * count;
        const auto* via_parent = predecessors + k * count;
        for (std::int64_t i = 0; i < count; ++i) {
            auto* row = distances + i * count;
            const auto prefix = row[k];
            if (prefix == unreachable || i == k) continue;
            auto* parent = predecessors + i * count;
            const auto add = _mm_set1_epi32(std::bit_cast<std::int32_t>(prefix));
            std::int64_t j = 0;
            // SSE2 is part of the x64 baseline. Compare unsigned costs by
            // flipping the sign bits. Equal-cost paths keep their predecessor.
            for (; j + 4 <= count; j += 4) {
                const auto suffix = _mm_loadu_si128(reinterpret_cast<const __m128i*>(via + j));
                const auto old = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row + j));
                const auto sum = _mm_add_epi32(add, suffix);
                const auto better = _mm_cmpgt_epi32(_mm_xor_si128(old, sign), _mm_xor_si128(sum, sign));
                const auto mask = _mm_andnot_si128(_mm_cmpeq_epi32(suffix, infinity), better);
                if (!_mm_movemask_epi8(mask)) continue;
                const auto from = _mm_loadu_si128(reinterpret_cast<const __m128i*>(via_parent + j));
                const auto prior = _mm_loadu_si128(reinterpret_cast<const __m128i*>(parent + j));
                auto select = [mask](__m128i next, __m128i before) {
                    return _mm_or_si128(_mm_and_si128(mask, next), _mm_andnot_si128(mask, before));
                };
                _mm_storeu_si128(reinterpret_cast<__m128i*>(row + j), select(sum, old));
                _mm_storeu_si128(reinterpret_cast<__m128i*>(parent + j), select(from, prior));
            }
            for (; j < count; ++j) {
                if (via[j] != unreachable && prefix + via[j] < row[j]) {
                    row[j] = prefix + via[j];
                    parent[j] = via_parent[j];
                }
            }
        }
    }
}
}
