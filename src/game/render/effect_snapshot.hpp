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
    struct Sample { Id id; Point point; };
    // Retain the high-water allocation only until the timeline drains.
    // The producer never relocates or copies samples as the scene grows.
    struct Storage {
        std::unique_ptr<Sample[]> pages[Limit/PageSize];
        std::unique_ptr<unsigned[]> indices;
        unsigned capacity=0;
        const Sample& At(unsigned i) const noexcept {
            return pages[i/PageSize][i%PageSize];
        }
    };
    std::unique_ptr<Storage> data;
    Id epoch=0;
    unsigned tick=0,count=0,overflow=0;
    unsigned mask=0;
    Clock::time_point start{},end{};
    bool Open(Id generation,unsigned step) noexcept {
        if (!data) data.reset(new(std::nothrow) Storage);
        count=overflow=mask=0;
        epoch=generation;
        tick=step;
        return data!=nullptr;
    }
    bool Append(Id id,Point p) noexcept {
        // Once a page fails, drop the rest without retrying each draw.
        if (overflow || count>=Limit || !id || !data) {++overflow;return false;}
        auto& page=data->pages[count/PageSize];
        if (!page) {
            page.reset(new(std::nothrow) Sample[PageSize]);
            if (!page) {++overflow;return false;}
        }
        page[count%PageSize]={id,p};
        ++count;
        return true;
    }
    static unsigned Hash(Id id) noexcept {
        return unsigned((id*0x9e3779b97f4a7c15ULL)>>32);
    }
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
        for (unsigned i=0;i<count;++i) {
            const auto& s=data->At(i);
            unsigned slot=Hash(s.id)&(size-1);
            for (;;) {
                auto& link=data->indices[slot];
                if (!link) {link=i+1;break;}
                const auto& first=data->At((link&0x7fffffff)-1);
                if (first.id==s.id) {
                    if (!(first.point==s.point)) link|=0x80000000;
                    break;
                }
                slot=(slot+1)&(size-1);
            }
        }
        mask=size-1;
        end=Clock::now();
    }
    const Point* Find(Id id) const noexcept {
        if (!Ready()) return nullptr;
        unsigned slot=Hash(id)&mask;
        while (auto link=data->indices[slot]) {
            const auto& s=data->At((link&0x7fffffff)-1);
            if (s.id==id) return link&0x80000000 ? nullptr : &s.point;
            slot=(slot+1)&mask;
        }
        return nullptr;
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
