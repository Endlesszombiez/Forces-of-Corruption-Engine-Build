#pragma once
#include "segment_box.hpp"
#include "game/simulation/projectile_field.hpp"
#include <bit>
#include <cstdint>
#include <cstdio>
#include <stdexcept>

namespace engine::graphics::rays {
// Four consecutive entries of one cull node. No object, entry or node
// pointers are retained. Repack a moved lane without changing its rank.
struct alignas(16) Boxes {
    float center[3][4], extent[3][4];

    void Set(unsigned lane,const float* box) noexcept {
        for (unsigned i=0;i<3;++i) {
            center[i][lane]=box[i];
            extent[i][lane]=box[i+3];
        }
    }
};

class Ray {
    __m128 origin[3], delta[3], nonzero[3], divisor[3];

    static __m128 Select(__m128 mask,__m128 yes,__m128 no) noexcept {
        return _mm_or_ps(_mm_and_ps(mask,yes),_mm_andnot_ps(mask,no));
    }
public:
    explicit Ray(const float* segment) noexcept {
        for (unsigned i=0;i<3;++i) {
            origin[i]=_mm_set1_ps(segment[i]);
            delta[i]=_mm_set1_ps(segment[i+6]);
            nonzero[i]=_mm_cmpneq_ps(delta[i],_mm_setzero_ps());
            divisor[i]=Select(nonzero[i],delta[i],_mm_set1_ps(1.f));
        }
    }
    unsigned Mask(const Boxes& boxes) const noexcept {
        __m128 low[3],high[3],candidate[3];
        auto outside=_mm_setzero_ps();
        for (unsigned i=0;i<3;++i) {
            const auto center=_mm_load_ps(boxes.center[i]);
            const auto extent=_mm_load_ps(boxes.extent[i]);
            low[i]=_mm_sub_ps(center,extent);
            high[i]=_mm_add_ps(extent,center);
            const auto below=_mm_cmpgt_ps(low[i],origin[i]);
            const auto beyond=_mm_or_ps(below,_mm_cmpgt_ps(origin[i],high[i]));
            outside=_mm_or_ps(outside,beyond);
            const auto active=_mm_and_ps(beyond,nonzero[i]);
            const auto plane=Select(below,low[i],high[i]);
            const auto distance=_mm_sub_ps(_mm_and_ps(active,plane),_mm_and_ps(active,origin[i]));
            candidate[i]=Select(active,_mm_div_ps(distance,divisor[i]),_mm_set1_ps(-1.f));
        }
        // Match the reference MAXSS order, even on NaNs and ties. Only
        // the first winning axis is exempt from the final point test.
        const auto t=_mm_max_ps(candidate[2],_mm_max_ps(candidate[1],candidate[0]));
        const unsigned inside=15u ^ unsigned(_mm_movemask_ps(outside));
        unsigned hits=unsigned(_mm_movemask_ps(_mm_and_ps(_mm_cmpge_ps(t,_mm_setzero_ps()),
                                                         _mm_cmplt_ps(t,_mm_set1_ps(1.f)))));
        if (!hits) return inside;
        unsigned decided=0;
        for (unsigned i=0;i<3;++i) {
            const unsigned ties=unsigned(_mm_movemask_ps(_mm_cmpeq_ps(candidate[i],t)));
            const auto point=_mm_add_ps(_mm_mul_ps(t,delta[i]),origin[i]);
            const auto miss=_mm_or_ps(_mm_cmpgt_ps(low[i],point),_mm_cmpgt_ps(point,high[i]));
            hits&=~(unsigned(_mm_movemask_ps(miss)) & ~(ties & ~decided));
            decided|=ties;
        }
        return inside|hits;
    }
};

struct Stats {
    unsigned queries=0, trees=0, nodes=0, scalar=0, packed=0, accepted=0;
    unsigned rebuilt=0, reused=0, moved=0, verified=0;
};

// Direct-mapped, owner-only storage. Node address is an opaque key valid
// until topology invalidation. On eviction or overflow use live entries.
// Tree mutation and ray traversal are serialized by the native owner.
template<unsigned Slots=256,unsigned Capacity=128>
class Index {
    static_assert(std::has_single_bit(Slots) && Capacity%4==0);
    struct Row {
        std::uintptr_t key;
        unsigned count;
        Boxes groups[Capacity/4];
    };
    Row rows[Slots];
    Row& Find(std::uintptr_t key) noexcept {
        return rows[((key>>4)^(key>>13))&(Slots-1)];
    }
public:
    Stats stats{};
    simulation::Projectile_Field field;
    bool verify=false;
    Index() noexcept { Clear(); }
    Index(const Index&)=delete;
    void Clear() noexcept { field.Reset(); for (auto& row:rows) row.key=0; }
    void Invalidate(const void* node) noexcept {
        const auto key=reinterpret_cast<std::uintptr_t>(node);
        auto& row=Find(key);
        if (row.key==key) row.key=0;
    }
    void Move(const void* node,unsigned index,const float* box) noexcept {
        const auto key=reinterpret_cast<std::uintptr_t>(node);
        auto& row=Find(key);
        if (key && row.key==key && index<row.count) {
            row.groups[index/4].Set(index%4,box);
            ++stats.moved;
        }
    }
    template<class Entry,class Emit>
    void Visit(const void* node,Entry* const* entries,unsigned count,const Ray& ray,
               const Segment_Box_Test& test,const Emit& emit) {
        ++stats.nodes;
        unsigned n=0;
        if (count>=4 && count<=Capacity) {
            const auto key=reinterpret_cast<std::uintptr_t>(node);
            auto& row=Find(key);
            const unsigned full=count&~3u;
            if (row.key!=key || row.count!=full) {
                for (unsigned j=0;j<full;++j) row.groups[j/4].Set(j%4,entries[j]->Bounds);
                row.key=key;
                row.count=full;
                ++stats.rebuilt;
            } else ++stats.reused;
            stats.packed+=full;
            for (;n<full;n+=4) {
                unsigned hits=ray.Mask(row.groups[n/4]);
                if (verify) {
                    for (unsigned j=0;j<4;++j) {
                        if (bool(hits&(1u<<j))!=test.Intersects(entries[n+j]->Bounds))
                            throw std::logic_error("Packed projectile candidate mismatch");
                    }
                    stats.verified+=4;
                }
                while (hits) {
                    emit(entries[n+std::countr_zero(hits)]);
                    ++stats.accepted;
                    hits&=hits-1;
                }
            }
        }
        stats.scalar+=count-n;
        for (;n<count;++n) {
            if (test.Intersects(entries[n]->Bounds)) {
                emit(entries[n]);
                ++stats.accepted;
            }
        }
    }
};
inline thread_local Index<>* active=nullptr;

class Phase {
    Index<>* previous=active;
    unsigned sync;
public:
    Phase(Index<>* index,unsigned tick) noexcept : sync(tick) {
        active=index;
        if (index) {
            index->Clear();
            index->stats={};
            index->field.stats={};
        }
    }
    Phase(const Phase&)=delete;
    ~Phase() {
        if (active && active->stats.queries) {
            const auto& s=active->stats;
            std::fprintf(stderr,"Fork rays sync=%u queries=%u trees=%u nodes=%u scalar=%u packed=%u accepted=%u rebuilt=%u reused=%u moved=%u verified=%u\n",
                sync,s.queries,s.trees,s.nodes,s.scalar,s.packed,s.accepted,s.rebuilt,s.reused,s.moved,s.verified);
            if (active->field.enabled) {
                const auto& f=active->field.stats;
                std::fprintf(stderr,"Fork occupancy sync=%u trees=%u indexed=%u entries=%u changes=%u samples=%u bypass=%u rejected=%u checked=%u\n",
                    sync,s.trees,f.indexed,f.entries,f.changes,f.samples,f.bypass,f.rejected,f.checked);
            }
        }
        active=previous;
        if (active) active->Clear();
    }
};
}
