#pragma once
#include <cstdint>

namespace engine::timing {
// Split an existing local frame-cap sleep at the next simulation deadline.
// Processing a due update can consume the balance. Never start the next
// draw before the original sleep would have expired.
class Presentation_Wait {
    std::uint32_t start = 0, duration = 0;
public:
    std::uint32_t Split(std::uint32_t now, std::uint32_t requested,
                        std::uint32_t last_step, std::uint32_t rate) noexcept {
        duration = 0;
        if (!requested || !rate || rate > 1000) return requested;
        const auto elapsed = now - last_step;
        const auto period = 1000u / rate;
        const auto until_step = elapsed < period ? period - elapsed : 0u;
        if (requested <= until_step) return requested;
        start = now;
        duration = requested;
        return until_step;
    }

    std::uint32_t Take(std::uint32_t now) noexcept {
        const auto elapsed = now - start;
        const auto result = elapsed < duration ? duration - elapsed : 0u;
        duration = 0;
        return result;
    }
};
}
