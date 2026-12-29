#pragma once
#include <cstdint>

namespace engine::timing {
// One stream of wall-clock deadlines, independent of simulation credit.
// Each elapsed millisecond consumes fps units. A late draw may consume
// slack but never generates a burst of expired presentation requests.
class Draw_Clock {
    std::uint32_t stamp=0, rate=0, remaining=0;
    std::uintptr_t scene=0;
    unsigned deferred=0;
public:
    void Bind(std::uintptr_t owner, std::uint32_t fps) noexcept {
        if (!owner || !fps || fps>1000) {
            *this={};
        } else if (scene!=owner || rate!=fps) {
            scene=owner;
            rate=fps;
            remaining=0;
            deferred=0;
        }
    }
    bool Active() const noexcept { return rate!=0; }
    std::uint32_t Delay(std::uint32_t now) const noexcept {
        const auto spent=std::uint64_t(now-stamp)*rate;
        if (spent>=remaining) return 0;
        return (remaining-static_cast<std::uint32_t>(spent)+rate-1)/rate;
    }
    // The producer may have fallen several updates behind during a spawn.
    // Only return to the normal admission pump if the next tick is already
    // due and a presentation is not. Never let recovery starve the consumer.
    bool Yield_To_Step(std::uint32_t now,std::uint32_t sample,std::uint32_t step_delay) noexcept {
        if (!Active() || deferred>=2 || now-sample<step_delay || !Delay(now)) return false;
        ++deferred;
        return true;
    }
    void Begin(std::uint32_t now, bool carry=false) noexcept {
        if (!Active()) return;
        deferred=0;
        const auto spent=std::uint64_t(now-stamp)*rate;
        // Without carry, crossing the half-period threshold can permanently
        // lock a 60 Hz draw stream to 30 Hz updates. Repay at most half an
        // interval once. Never queue missed frames or draw before a deadline.
        const auto late=remaining && spent>=remaining ? spent-remaining : 0;
        const unsigned saved=late<=500 ? static_cast<unsigned>(late) : (carry ? 500u : 0u);
        remaining=1000-saved;
        stamp=now;
    }
    std::uint32_t Rest(std::uint32_t now, std::uint32_t sample,
                       std::uint32_t step_delay) const noexcept {
        auto wait=Delay(now);
        const auto elapsed=now-sample;
        if (elapsed>=step_delay) return 0;
        const auto until_step=step_delay-elapsed;
        return wait<until_step ? wait : until_step;
    }
};
}
