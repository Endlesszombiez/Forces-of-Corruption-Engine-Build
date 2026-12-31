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
    std::uint64_t capture_ns=0, repeat_ns=0;
    std::uint32_t last_sync=0;
    bool paired=false, saw_repeat=false;

    void Reset_Prediction() noexcept {
        capture_ns=repeat_ns=0;
        paired=saw_repeat=false;
    }
public:
    void Bind(std::uintptr_t owner, std::uint32_t fps) noexcept {
        if (!owner || !fps || fps>1000) {
            *this={};
        } else if (scene!=owner || rate!=fps) {
            scene=owner;
            rate=fps;
            remaining=0;
            Reset_Prediction();
            deferred=0;
        }
    }
    bool Active() const noexcept { return rate!=0; }
    std::uint32_t Delay(std::uint32_t now) const noexcept {
        const auto spent=std::uint64_t(now-stamp)*rate;
        if (spent>=remaining) return 0;
        return (remaining-static_cast<std::uint32_t>(spent)+rate-1)/rate;
    }
    // A repeat is optional. It may consume an already due display deadline,
    // never a future one. Require an unchanged local 30 Hz schedule and a
    // previous Begin, even when admission crosses the millisecond wrap.
    bool Repeat_Due(std::uintptr_t owner,std::uint32_t fps,std::uint32_t hz,
                    std::uint64_t credit,std::uint32_t now) const noexcept {
        return owner && owner==scene && rate==fps && hz==30 && fps>hz && remaining &&
            credit>=1000 && !Delay(now);
    }
    // The producer may have fallen several updates behind during a spawn.
    // Only return to the normal admission pump if the next tick is already
    // due and a presentation is not. Never let recovery starve the consumer.
    bool Yield_To_Step(std::uint32_t now,std::uint32_t sample,std::uint32_t step_delay) noexcept {
        if (!Active() || deferred>=2 || now-sample<step_delay || !Delay(now)) return false;
        ++deferred;
        return true;
    }
    // Split a pre-draw sleep only when the next tick comes first and
    // the pump can still yield. A tie belongs to the already due draw.
    std::uint32_t Step_Wait(std::uint32_t now,std::uint32_t sample,std::uint32_t step_delay) const noexcept {
        const auto elapsed=now-sample;
        if (deferred>=2 || elapsed>=step_delay) return 0;
        const auto wait=step_delay-elapsed;
        return wait<Delay(now) ? wait : 0;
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
    // For an integer number of presentations per step, aim to finish
    // extraction on the simulation clock grid. Adjust only the next start,
    // never delay a sealed scene, advance a tick early or erase debt.
    void Align(std::uint32_t sample,std::uint32_t hz,std::uint64_t credit,
               std::uint64_t elapsed_ns,std::uint32_t sync=0,bool split=false) noexcept {
        if (!hz || !rate || rate%hz || rate/hz<2 || credit>=1000 ||
            !elapsed_ns || elapsed_ns>=500000000ull/rate) {
            Reset_Prediction();
            return;
        }
        // Units are thousandths of one presentation period. The prediction
        // excludes Present, idle, GPU readback, and time waiting at a barrier.
        // At two draws per step, use the cost of a second capture after a
        // fresh one, and vice versa. Observe sync instead of assuming parity.
        // An extra third display cannot reuse a resample. Do not let it train
        // the repeat estimate. A skipped step starts a new prediction history.
        split=split && rate/hz==2;
        if (split!=paired || (split && sync-last_sync>1u)) Reset_Prediction();
        const bool repeat=paired && sync==last_sync;
        if (!repeat || !saw_repeat) {
            auto& estimate=repeat ? repeat_ns : capture_ns;
            estimate=estimate ? (estimate*7+elapsed_ns)/8 : elapsed_ns;
        }
        last_sync=sync;
        paired=split;
        saw_repeat=repeat;
        const auto next=split && !repeat && repeat_ns ? repeat_ns : capture_ns;
        const auto lead=(next*rate+500000)/1000000;
        const auto phase=(1000-credit)*(rate/hz);
        const auto spent=std::uint64_t(stamp-sample)*rate;
        // Do not round a half-period recovery forward to the following
        // grid point. A long update would then suppress every second draw.
        if (remaining==500 || spent>=phase+500) return;
        // The nearest phase-aligned deadline lies half to one and a half
        // periods ahead. Round up to milliseconds only in Delay().
        remaining=500u+static_cast<unsigned>((phase+2500-(spent%1000)-lead)%1000);
    }
    std::uint32_t Rest(std::uint32_t now, std::uint32_t sample,
                       std::uint32_t step_delay) const noexcept {
        auto wait=Delay(now);
        const auto elapsed=now-sample;
        if (elapsed>=step_delay) return 0;
        const auto until_step=step_delay-elapsed;
        // When the display and next tick fall in the same scheduler
        // quantum, allow an input/admission pump before that boundary.
        // Otherwise ACT wakes on the tick, advances, and loses the second
        // sample of the old snapshot. Delay still enforces the actual draw
        // deadline after owner housekeeping. Never wake early for tick-only
        // work or spin while the consumer has a pending display.
        if (paired && wait && wait<=until_step && until_step-wait<=2)
            return wait>2 ? wait-2 : 0;
        return wait<until_step ? wait : until_step;
    }
};
}
