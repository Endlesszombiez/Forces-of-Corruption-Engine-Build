#pragma once
#include "game/threading/snapshot_work.hpp"
#include "quad_snapshot.hpp"
#include <bit>
#include <chrono>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <memory>
#include <new>

namespace engine::graphics::effects {
using Clock=std::chrono::steady_clock;

// Immutable center samples in draw order. Build the ID index after the
// producer leaves the scene. Successive draws of the same tick may use
// the last tick's packet, never a partially prepared or older one.
struct Packet {
    static constexpr unsigned Limit=262144, Slots=2*Limit, PageSize=4096;
    static_assert(std::has_single_bit(Limit) && Limit%PageSize==0);
    static constexpr unsigned Buckets=1u<<16;
    struct Sample { Id id; Point point; std::uint16_t bucket; };
    static_assert(sizeof(Sample)==24 && offsetof(Sample,bucket)==20);
    // Retain the high-water allocation only until the timeline drains.
    // The producer never relocates or copies samples as the scene grows.
    struct Storage {
        std::unique_ptr<Sample[]> pages[Limit/PageSize];
        std::unique_ptr<unsigned[]> indices;
        std::unique_ptr<std::uint32_t[]> direct;
        unsigned capacity=0;
        const Sample& At(unsigned i) const noexcept {
            return pages[i/PageSize][i%PageSize];
        }
    };
    std::unique_ptr<Storage> data;
    Id epoch=0;
    unsigned tick=0,count=0,overflow=0;
    unsigned mask=0;
    Id largest=0;
    bool hints=false;
    Clock::time_point start{},end{};
    bool Open(Id generation,unsigned step) noexcept {
        if (!data) data.reset(new(std::nothrow) Storage);
        count=overflow=mask=0;
        largest=0;
        hints=false;
        epoch=generation;
        tick=step;
        return data!=nullptr;
    }
    bool Append(Id id,Point p,unsigned bucket=0) noexcept {
        // Once a page fails, drop the rest without retrying each draw.
        if (overflow || count>=Limit || !id || !data) {++overflow;return false;}
        auto& page=data->pages[count/PageSize];
        if (!page) {
            page.reset(new(std::nothrow) Sample[PageSize]);
            if (!page) {++overflow;return false;}
        }
        page[count%PageSize]={id,p,std::uint16_t(bucket)};
        ++count;
        return true;
    }
    static unsigned Hash(Id id) noexcept {
        return unsigned((id*0x9e3779b97f4a7c15ULL)>>32);
    }
    // A link fits in 19 bits even at the hard limit (indices are one-based).
    // Use the spare bits to reject occupied slots before fetching a page.
    // A matching tag always requires a full 64-bit identity comparison.
    static constexpr unsigned IndexMask=Slots-1, Ambiguous=0x80000000u;
    static constexpr unsigned TagMask=~(IndexMask|Ambiguous);
    static_assert(Limit<=IndexMask && (Limit&TagMask)==0);
    bool Ready() const noexcept {return mask!=0;}
    void Prepare() noexcept {
        start=Clock::now();
        mask=0;
        if (!count || overflow) return;
        // Size by sample count, including duplicate IDs. At most half the
        // active table is occupied, so an unsuccessful probe always ends.
        const unsigned size=std::bit_ceil(2u*count);
        if (size>data->capacity) {
            auto* larger=new(std::nothrow) unsigned[size];
            if (!larger) return;
            data->indices.reset(larger);
            data->capacity=size;
        }
        std::memset(data->indices.get(),0,size*sizeof(unsigned));
        // Only the worker allocates and fills this optional directory.
        // A missing allocation leaves the complete filtered index available.
        if (hints && !data->direct) data->direct.reset(new(std::nothrow) std::uint32_t[Buckets]);
        auto* direct=hints ? data->direct.get() : nullptr;
        if (direct) std::memset(direct,0,Buckets*sizeof(*direct));
        for (unsigned i=0;i<count;++i) {
            const auto& s=data->At(i);
            if (s.id>largest) largest=s.id;
            const unsigned hash=Hash(s.id);
            unsigned slot=hash&(size-1);
            for (;;) {
                auto& link=data->indices[slot];
                if (!link) {link=(i+1)|(hash&TagMask);break;}
                const auto& first=data->At((link&IndexMask)-1);
                if (first.id==s.id) {
                    if (!(first.point==s.point)) link|=Ambiguous;
                    // An identity must always have one owner bucket. Avoid
                    // stale ambiguity flags on inconsistent producer input.
                    if (first.bucket!=s.bucket) { hints=false; direct=nullptr; }
                    break;
                }
                slot=(slot+1)&(size-1);
            }
            // Reinstall even on A/B/A collisions. Keep A's first point
            // and any conflict observed in the canonical probe chain.
            if (direct) direct[s.bucket]=data->indices[slot];
        }
        mask=size-1;
        end=Clock::now();
    }
    template<bool Filter=false>
    const Point* Find(Id id) const noexcept {
        if (!Ready()) return nullptr;
        if constexpr (Filter) if (id>largest) return nullptr;
        const unsigned hash=Hash(id);
        unsigned slot=hash&mask;
        while (auto link=data->indices[slot]) {
            if (!Filter || !((link^hash)&TagMask)) {
                const auto& s=data->At((link&IndexMask)-1);
                if (s.id==id) return link&Ambiguous ? nullptr : &s.point;
            }
            slot=(slot+1)&mask;
        }
        return nullptr;
    }
    void Prefetch_Hint(unsigned bucket) const noexcept {
        if (Ready() && hints && data->direct)
            _mm_prefetch(reinterpret_cast<const char*>(data->direct.get()+std::uint16_t(bucket)),_MM_HINT_T0);
    }
    const Point* Find_Hinted(Id id,unsigned bucket,bool& hit) const noexcept {
        hit=false;
        if (!Ready() || id>largest) return nullptr;
        if (hints && data->direct) {
            const auto link=data->direct[std::uint16_t(bucket)];
            if (link) {
                const auto& first=data->At((link&IndexMask)-1);
                if (first.id==id) {
                    hit=true;
                    return link&Ambiguous ? nullptr : &first.point;
                }
            }
        }
        return Find<true>(id);
    }
};

// Three slots permit a pending job, a retained reader and one writer.
// Discard incomplete scenes and never wait on a regular publication.
class Timeline {
    jobs::Snapshot_Work<Packet> slots[3];
    bool pending[3]{};
    Id pending_epoch[3]{};
    unsigned pending_tick[3]{};
    int writing=-1;
    const Packet* previous=nullptr;
public:
    Packet* Begin(Id epoch,unsigned tick) noexcept {
        previous=nullptr;
        writing=-1;
        bool captured=false;
        int free=-1;
        for (int i=0;i<3;++i) {
            if (pending[i]) {
                const auto* p=slots[i].Poll();
                if (!p) {
                    captured|=pending_epoch[i]==epoch && pending_tick[i]==tick;
                    continue;
                }
                // Poll signals that the worker returned. An index allocation
                // failure still completes the job but yields no readable frame.
                if (p->Ready() && p->epoch==epoch) {
                    if (p->tick==tick-1) {previous=p;continue;}
                    if (p->tick==tick) {captured=true;continue;}
                }
                pending[i]=false;
            }
            if (free<0) free=i;
        }
        if (captured || free<0 || !slots[free].Try_Recycle()) return nullptr;
        auto* packet=slots[free].Input();
        if (!packet->Open(epoch,tick)) return nullptr;
        writing=free;
        return packet;
    }
    const Packet* Read() const noexcept {return previous;}
    bool Finish() noexcept {
        const int i=writing;
        writing=-1;
        if (i<0 || !slots[i].Input()->count || slots[i].Input()->overflow) return false;
        pending_tick[i]=slots[i].Input()->tick;
        pending_epoch[i]=slots[i].Input()->epoch;
        pending[i]=slots[i].Submit();
        return pending[i];
    }
    void Reset() noexcept {
        previous=nullptr;
        writing=-1;
        for (int i=0;i<3;++i) {
            slots[i].Drain();
            *slots[i].Input()=Packet{};
            pending[i]=false;
        }
    }
};
}
