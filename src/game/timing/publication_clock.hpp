#pragma once
#include <cstdint>

namespace engine::timing {
// A paid transform publication represents the interval [N-1,N]. When
// wall time is beyond N, sample that interval at the expected time of
// handoff to graphics. No interpolation beyond N, no time carried into
// the next interval, and no write access to the simulation clock.
class Publication_Clock {
    std::uintptr_t owner=0;
    std::uint64_t epoch=0;
    std::uint32_t sync=0;
    long long anchor=0,lead=0,capture=0;
    bool sampled=false;
public:
    void Publish(std::uintptr_t mode,std::uint64_t generation,std::uint32_t frame,long long stamp) noexcept {
        const bool consecutive=owner && owner==mode && epoch==generation && sync+1u==frame &&
            anchor>0 && stamp>anchor;
        lead=consecutive ? capture : 0;
        owner=mode;
        epoch=generation;
        sync=frame;
        anchor=stamp;
        capture=0;
        sampled=false;
    }
    bool Matches(std::uintptr_t mode,std::uint64_t generation,std::uint32_t frame) const noexcept {
        return owner && owner==mode && epoch==generation && sync==frame && anchor>0;
    }
    // Learn only from the first capture of the publication. A repeat can
    // be far cheaper, or entirely absent. A missed capture expires the lead.
    void Captured(long long elapsed) noexcept {
        if (!sampled) capture=elapsed>0 ? elapsed : 0;
        sampled=true;
    }
    // Only the first draw may use the prior cost. A second due draw in
    // debt closes this interval and cannot regress an earlier sample.
    float Fraction(long long now,unsigned hz) const noexcept {
        if (!hz || !lead || sampled || anchor<=0 || now<anchor) return 1.f;
        constexpr long long second=1000000000;
        const auto age=now-anchor;
        if (age>=second || lead>=second || age+lead>=second) return 1.f;
        const double ticks=double(age+lead)*hz/second;
        return ticks>=1. ? 1.f : static_cast<float>(ticks);
    }
    long long Since(long long now) const noexcept { return now-anchor; }
    long long Lead() const noexcept { return lead; }
};
}
