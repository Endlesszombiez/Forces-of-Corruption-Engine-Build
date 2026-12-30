#pragma once
#include "projectile_grid.hpp"
#include <cstddef>

namespace engine::simulation {
// Simulation owner only. Each ordered RN query can share one opponent mask
// until any callback changes occupancy. The only identity retained across
// calls is the numeric address of the registry's fixed-stride player array.
class Projectile_Field {
    Projectile_Grid grid;
    std::uintptr_t base=0;
    std::uintptr_t roots[32]{};
    std::uint32_t ready=0;
    std::uint64_t revision=1;
    unsigned controls=0;
    static unsigned Controls() noexcept { return _mm_getcsr()&0xffc0u; }

    template<class Node>
    bool Publish(unsigned slot,const void* owner,const Node& node) noexcept {
        for (auto it=node.Entries.First;it!=node.Entries.Last;++it) {
            if ((*it)->System!=owner) return false;
            grid.Add(slot,(*it)->Bounds);
            ++stats.entries;
        }
        return (!node.Left || Publish(slot,owner,*node.Left)) &&
               (!node.Right || Publish(slot,owner,*node.Right));
    }
public:
    static constexpr std::size_t stride=0x38;
    struct Query { std::uint64_t revision=0; unsigned mask=0; };
    struct Counters {
        unsigned indexed=0, entries=0, changes=0, samples=0, bypass=0, rejected=0, checked=0;
    } stats;
    bool enabled=false;
    void Reset() noexcept {
        base=0;
        ready=0;
        ++revision;
    }
    // Called before insert notifications and on every movement, even if
    // the packed ray cache doesn't cover the entry. Removal needs no write.
    void Changed(const void* owner,const float* bounds) noexcept {
        if (!base) return;
        const auto offset=reinterpret_cast<std::uintptr_t>(owner)-base;
        if (offset>=32*stride || offset%stride) return;
        const auto slot=unsigned(offset/stride);
        if (!(ready&(1u<<slot))) return;
        ++stats.changes;
        if (controls!=Controls()) { Reset(); return; }
        grid.Add(slot,bounds);
        ++revision;
    }
    template<class Node>
    bool Empty(Query& query,const float* ray,const void* lists,unsigned slot,const Node& root) noexcept {
        const auto address=reinterpret_cast<std::uintptr_t>(lists);
        const auto fp=Controls();
        if (!address || slot>=32 || (fp&0x7f80)!=0x1f80) {
            ++stats.bypass;
            return false;
        }
        if (address!=base || controls!=fp) {
            base=address;
            controls=fp;
            ready=0;
            grid.Clear();
            ++revision;
        }
        const unsigned bit=1u<<slot;
        const auto key=reinterpret_cast<std::uintptr_t>(&root);
        if (!(ready&bit) || roots[slot]!=key) {
            const auto owner=reinterpret_cast<const void*>(base+stride*slot);
            if (!Publish(slot,owner,root)) {
                ++stats.bypass;
                Reset();
                return false;
            }
            roots[slot]=key;
            ready|=bit;
            ++stats.indexed;
            ++revision;
        }
        if (query.revision!=revision) {
            query.mask=grid.Mask(ray);
            query.revision=revision;
            ++stats.samples;
        }
        if (query.mask&bit) return false;
        ++stats.rejected;
        return true;
    }
};
}
