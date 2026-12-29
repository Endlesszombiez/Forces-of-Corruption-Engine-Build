#pragma once
#include <cstdint>

namespace engine::timing {
// The usual fast-forward draw is every fourth simulation step. A slow
// battle can fit one more draw halfway through that interval. Track real
// completions separately from the synchronizer, which counts skipped draws.
class Fast_Forward_Pacing {
    const void* Battle = nullptr;
    std::uint32_t Sync = 0, Step = 0, End = 0, Cost = 0;
public:
    void Completed(const void* battle, std::uint32_t sync, std::uint32_t step,
                   std::uint32_t start, std::uint32_t end) noexcept {
        Battle = battle;
        Sync = sync;
        Step = step;
        End = end;
        Cost = end - start;
    }

    bool Midpoint(const void* battle, std::uint32_t sync, std::uint32_t step,
                  std::uint32_t now) const noexcept {
        if (!battle || battle != Battle || (sync & 3u) != 2u ||
            sync - Sync != 2u || step - Step != 2u) return false;
        // Don't compete with fast simulation or a busy renderer. Require
        // at least 33 ms and eight times the cost of the preceding draw.
        const auto elapsed = now - End;
        return elapsed >= 33u && elapsed / 8u >= Cost;
    }
};
}
