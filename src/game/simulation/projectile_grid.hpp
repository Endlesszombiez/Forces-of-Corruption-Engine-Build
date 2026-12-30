#pragma once
#include <bit>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace engine::simulation {
// A cell contains the union of all teams that have occupied it this phase.
// No coordinates or occupants are evicted. Wrapping, old locations and large
// boxes can only produce extra work for the ordinary ordered collision test.
class Projectile_Grid {
    static constexpr unsigned width=128;
    std::uint32_t cells[width][width]{};
    std::uint32_t global=0;
    static bool Supported(float x) noexcept {
        return (std::bit_cast<unsigned>(x)&0x7fffffffu)<=std::bit_cast<unsigned>(1000000.f);
    }
    static int Cell(float x) noexcept {
        const float scaled=x*(1.f/128.f);
        const int i=static_cast<int>(scaled);
        return i-(scaled<float(i));
    }
    static unsigned Wrap(int i) noexcept { return unsigned(i)&(width-1); }
public:
    void Clear() noexcept {
        global=0;
        std::memset(cells,0,sizeof cells);
    }
    void Add(unsigned slot,const float* bounds) noexcept {
        if (slot>=32) return;
        const auto bit=1u<<slot;
        if (global&bit) return;
        for (unsigned i=0;i<3;++i) {
            if (!Supported(bounds[i]) || !Supported(bounds[i+3]) || bounds[i+3]<0.f) {
                global|=bit;
                return;
            }
        }
        const int left=Cell(bounds[0]-bounds[3]), right=Cell(bounds[0]+bounds[3]);
        const int bottom=Cell(bounds[1]-bounds[4]), top=Cell(bounds[1]+bounds[4]);
        if (right-left>31 || top-bottom>31) {
            global|=bit;
            return;
        }
        for (int y=bottom;y<=top;++y)
            for (int x=left;x<=right;++x) cells[Wrap(y)][Wrap(x)]|=bit;
    }
    std::uint32_t Mask(const float* ray) const noexcept {
        for (unsigned i=0;i<3;++i)
            if (!Supported(ray[i]) || !Supported(ray[i+6])) return ~0u;
        // Segment_Box_Test accepts the origin or a point for 0 <= t < 1.
        // Its winning axis uses the plane directly. At these magnitudes
        // rounding a difference costs <= .125, summing an endpoint <= .0625.
        // Include both closed rectangles with margin even for a wrong-way
        // quotient rounded to signed zero. Never use the normalized direction.
        const auto low=[&](unsigned i) { return Cell((ray[i+6]<0 ? ray[i]+ray[i+6] : ray[i])-2.f); };
        const auto high=[&](unsigned i) { return Cell((ray[i+6]>0 ? ray[i]+ray[i+6] : ray[i])+2.f); };
        const int left=low(0),right=high(0),bottom=low(1),top=high(1);
        if (right-left>15 || top-bottom>15) return ~0u;
        auto bits=global;
        for (int y=bottom;y<=top;++y)
            for (int x=left;x<=right;++x) bits|=cells[Wrap(y)][Wrap(x)];
        return bits;
    }
};
}
