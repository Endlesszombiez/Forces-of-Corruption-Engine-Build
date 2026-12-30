#pragma once
#include <cstdint>

namespace engine::timing {
// Owner-local. One logical step costs 1000 units at every speed, so changing
// rate never rounds away a partial step or forgives outstanding whole steps.
// Each sample accounts only for elapsed time since its predecessor.
// Only a simulation update which actually starts pays.
class Fixed_Step {
    std::uint64_t credit = 0;
    std::uint32_t sampled = 0, expected = 0, rate = 0;
    std::uintptr_t scene = 0;

public:
    void Sample(std::uintptr_t mode, std::uint32_t frame, std::uint32_t now,
                std::uint32_t hz, std::uint32_t last) noexcept {
        if (!mode) {
            *this = {};
            return;
        }
        if (scene != mode || expected != frame) {
            // Start at the current sync boundary. Time spent loading a map
            // before the first pump is not part of that map's simulation.
            scene = mode;
            expected = frame;
            credit = std::uint64_t(now - last) * hz;
            if (credit > 1000) credit = 1000;
        } else {
            credit += std::uint64_t(now - sampled) * rate;
        }
        sampled = now;
        rate = hz;
    }

    std::uint32_t Delay() const noexcept {
        return !rate || credit >= 1000 ? 0 :
            (1000 - static_cast<std::uint32_t>(credit) + rate - 1) / rate;
    }
    // A draw can cross the deadline after SL declined a step. Check
    // without mutating time or admitting anything. Return to the pump
    // on stale input (half a display period) or accumulated backlog.
    bool Due_After_Draw(std::uintptr_t mode,std::uint32_t frame,std::uint32_t now,
                        std::uint32_t hz,std::uint32_t cap) const noexcept {
        const auto elapsed=std::uint64_t(now-sampled);
        return mode && mode==scene && expected==frame && rate && hz==rate && cap>=hz &&
            credit<1000 && elapsed*cap<=500 && elapsed>=Delay();
    }
    bool Commit() noexcept {
        // A paused simulation still runs the UI/synchronizer pump. Its
        // counter advances without consuming any game time. Follow that
        // counter so the next Sample won't misidentify pause as a load.
        if (!rate) {
            if (scene) ++expected;
            return false;
        }
        if (credit < 1000) return false;
        credit -= 1000;
        ++expected;
        return true;
    }
    std::uint64_t Credit() const noexcept { return credit; }
    std::uint32_t Rate() const noexcept { return rate; }
};
}

namespace leaf {
// Keep the registered four-argument entry point intact for ABI callers.
bool Schedule_Frame_SL(void*, std::uint32_t, std::int32_t*, std::uint8_t*,
                       const engine::timing::Fixed_Step*);
}
