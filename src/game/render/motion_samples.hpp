#pragma once
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>

namespace engine::graphics::motion {
// Private measurement only. No matrix storage or additional frames in
// ordinary play. Keep values, never references to a previous scene's meshes.
constexpr unsigned slots = 16384;
inline unsigned Index(const void* key) noexcept {
    const auto x = reinterpret_cast<std::uintptr_t>(key) >> 4;
    return unsigned((x ^ (x >> 14)) & (slots - 1));
}
inline std::atomic<bool> tracking = false;
inline std::atomic<unsigned> generations[slots]{};
// A stale sample must fail even if the address and parent match again.
inline void Invalidate(const void* matrix) noexcept {
    if (tracking.load(std::memory_order_relaxed))
        generations[Index(matrix)].fetch_add(1, std::memory_order_relaxed);
}

inline void Created(const void* matrix) noexcept { Invalidate(matrix); }

struct Position {
    float xyz[3];
    bool operator==(const Position&) const = default;
};
struct History {
    std::uintptr_t key = 0;
    unsigned generation = 0, step = 0;
    Position from{}, to{};
    bool moving = false;
    bool Sample(std::uintptr_t id, unsigned version, unsigned tick, float alpha,
                const std::uint32_t* matrix, std::uint32_t* result) noexcept {
        const Position now{{std::bit_cast<float>(matrix[3]), std::bit_cast<float>(matrix[7]),
                            std::bit_cast<float>(matrix[11])}};
        if (key != id || generation != version || tick != step || !(to == now)) {
            moving = key == id && generation == version && tick - step == 1 && !(to == now);
            from = to;
            to = now;
            key = id;
            generation = version;
            step = tick;
            if (moving) {
                float squared = 0;
                for (unsigned k = 0; k < 3; ++k) {
                    const float delta = to.xyz[k] - from.xyz[k];
                    squared += delta * delta;
                }
                // No interpolation through a cut, teleport or nonfinite input.
                moving = squared > 0 && squared <= 64.f * 64.f;
            }
        }
        if (!moving || !(alpha >= 0 && alpha < 1)) return false;
        std::memcpy(result, matrix, 12 * sizeof(*matrix));
        for (unsigned k = 0; k < 3; ++k) {
            const float x = from.xyz[k] + (to.xyz[k] - from.xyz[k]) * alpha;
            result[k*4+3] = std::bit_cast<std::uint32_t>(x);
        }
        return true;
    }
};

struct State {
    History entries[slots];
    unsigned step, draws;
    float alpha;
};
inline thread_local State* active = nullptr;
class Scene {
    State* previous;
public:
    Scene(bool enabled, unsigned tick, unsigned elapsed, unsigned rate) noexcept : previous(active) {
        active = nullptr;
        static thread_local std::unique_ptr<State> state;
        if (previous) return; // Nested scenes leave the outer history intact.
        if (!enabled || !rate || rate > 1000) {
            state.reset();
            return;
        }
        if (!state) {
            state.reset(new(std::nothrow) State);
            if (!state) return;
            tracking.store(true, std::memory_order_relaxed);
        }
        active = state.get();
        active->step = tick;
        active->draws = 0;
        active->alpha = float(elapsed) / float(1000u / rate);
    }
    Scene(const Scene&) = delete;
    ~Scene() { active = previous; }
};

inline bool Sample(const std::uint32_t* matrix, std::uint32_t* result) noexcept {
    if (!active || !matrix) return false;
    const auto i = Index(matrix);
    const auto generation = generations[i].load(std::memory_order_relaxed);
    if (!active->entries[i].Sample(reinterpret_cast<std::uintptr_t>(matrix), generation,
                                 active->step, active->alpha, matrix, result)) return false;
    ++active->draws;
    return true;
}
}
