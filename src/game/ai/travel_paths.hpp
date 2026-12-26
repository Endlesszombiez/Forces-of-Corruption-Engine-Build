#pragma once
#include <array>
#include "game/ai/travel_pairs.hpp"
#include <cstddef>
#include <cstring>
#include <memory>
#include <new>
#include <cstdint>
#include <emmintrin.h>

namespace engine::ai {
// Planet travel costs are doubles with negative entries for missing edges.
// For each pivot k its row and column stay fixed: a path via k cannot improve
// either one by adding the nonnegative diagonal. Traverse contiguous rows
// while retaining pivot order and the first hop on every equal-cost tie.
inline void Relax_Travel_Paths(double* values, std::uint32_t* hops, std::uint32_t n) noexcept {
    const auto zero = _mm_setzero_pd();
    for (std::size_t k = 0; k < n; ++k) {
        const auto* tail = values + k*n;
        for (std::size_t from = 0; from < n; ++from) {
            auto* row = values + from*n;
            const double head = row[k];
            if (head < 0.0 || from == k) continue;
            auto* next = hops + from*n;
            const auto hop = next[k];
            const auto prefix = _mm_set1_pd(head);
            std::size_t to = 0;
            for (; to + 2 <= n; to += 2) {
                const auto suffix = _mm_loadu_pd(tail + to);
                const auto old = _mm_loadu_pd(row + to);
                const auto sum = _mm_add_pd(prefix, suffix);
                const auto better = _mm_or_pd(_mm_cmplt_pd(old, zero), _mm_cmplt_pd(sum, old));
                const auto mask = _mm_andnot_pd(_mm_cmplt_pd(suffix, zero), better);
                const auto changed = _mm_movemask_pd(mask);
                if (!changed) continue;
                _mm_storeu_pd(row + to, _mm_or_pd(_mm_and_pd(mask, sum), _mm_andnot_pd(mask, old)));
                if (changed & 1) next[to] = hop;
                if (changed & 2) next[to+1] = hop;
            }
            if (to < n && !(tail[to] < 0.0)) {
                const double sum = head + tail[to];
                if (row[to] < 0.0 || row[to] > sum) {
                    row[to] = sum;
                    next[to] = hop;
                }
            }
        }
    }
}

// A restored galaxy can request the same faction matrices once per planet.
// The inputs are numeric only. Compare every bit, including the initial hops,
// so a change to any route is visible immediately even within one update.
class Travel_Path_Cache {
    struct Entry {
        std::unique_ptr<double[]> costs, distances;
        std::unique_ptr<std::uint32_t[]> initial, result;
        std::size_t cells = 0;
    };
    std::array<Entry,8> entries{};
    std::size_t cursor = 0;
public:
    void Resolve(double* values, std::uint32_t* hops, std::uint32_t n) noexcept {
        // Limit retained data to 8 * 350^2 * 24 bytes per simulation thread.
        if (n < 50 || n > Max_Travel_Nodes) return Relax_Travel_Paths(values, hops, n);
        const std::size_t cells = n*n;
        const auto costs_bytes = cells*sizeof(*values), hops_bytes = cells*sizeof(*hops);
        for (const auto& e : entries) {
            if (e.cells != cells || std::memcmp(values,e.costs.get(),costs_bytes) ||
                std::memcmp(hops,e.initial.get(),hops_bytes)) continue;
            std::memcpy(values,e.distances.get(),costs_bytes);
            std::memcpy(hops,e.result.get(),hops_bytes);
            return;
        }
        auto& e = entries[cursor++ % entries.size()];
        if (e.cells != cells) {
            e = {};
            try {
                e.costs.reset(new double[cells]);
                e.initial.reset(new std::uint32_t[cells]);
                e.distances.reset(new double[cells]);
                e.result.reset(new std::uint32_t[cells]);
            } catch (const std::bad_alloc&) {
                e = {};
                return Relax_Travel_Paths(values, hops, n);
            }
        }
        e.cells = 0;
        std::memcpy(e.costs.get(),values,costs_bytes);
        std::memcpy(e.initial.get(),hops,hops_bytes);
        Relax_Travel_Paths(values, hops, n);
        std::memcpy(e.distances.get(),values,costs_bytes);
        std::memcpy(e.result.get(),hops,hops_bytes);
        e.cells = cells;
    }
};
}
