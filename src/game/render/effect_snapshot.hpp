#pragma once
#include "game/threading/snapshot_work.hpp"
#include <chrono>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <memory>

namespace engine::graphics::effects {
using Id=std::uint64_t;
using Clock=std::chrono::steady_clock;
struct Point {
    float xyz[3];
    bool operator==(const Point&) const = default;
    bool Blend(float* current,float fraction) const noexcept {
        if (!(fraction>=0 && fraction<1)) return false;
        const auto dx=current[0]-xyz[0],dy=current[1]-xyz[1],dz=current[2]-xyz[2];
        const auto d=dx*dx+dy*dy+dz*dz;
        if (!(d>0 && d<=4096)) return false;
        current[0]=xyz[0]+dx*fraction;
        current[1]=xyz[1]+dy*fraction;
        current[2]=xyz[2]+dz*fraction;
        return true;
    }
};

// Immutable center samples in draw order. Build the ID index after the
// producer leaves the scene. Successive draws of the same tick may use
// the last tick's packet, never a partially prepared or older one.
struct Packet {
    static constexpr unsigned Limit=32768, Slots=2*Limit;
    struct Sample { Id id; Point point; };
    struct Storage { Sample samples[Limit]; unsigned indices[Slots]; };
    std::unique_ptr<Storage> data;
    Id epoch=0;
    unsigned tick=0,count=0,overflow=0;
    Clock::time_point start{},end{};
    bool Open(Id generation,unsigned step) noexcept {
        if (!data) data.reset(new(std::nothrow) Storage);
        count=overflow=0;
        epoch=generation;
        tick=step;
        return data!=nullptr;
    }
    bool Append(Id id,Point p) noexcept {
        if (count>=Limit || !id) {++overflow;return false;}
        data->samples[count++]={id,p};
        return true;
    }
    static unsigned Hash(Id id) noexcept {
        return unsigned((id*0x9e3779b97f4a7c15ULL)>>48);
    }
    void Prepare() noexcept {
        start=Clock::now();
        std::memset(data->indices,0,sizeof data->indices);
        for (unsigned i=0;i<count;++i) {
            const auto& s=data->samples[i];
            unsigned slot=Hash(s.id);
            for (;;) {
                auto& link=data->indices[slot];
                if (!link) {link=i+1;break;}
                const auto& first=data->samples[(link&0x7fffffff)-1];
                if (first.id==s.id) {
                    if (!(first.point==s.point)) link|=0x80000000;
                    break;
                }
                slot=(slot+1)&(Slots-1);
            }
        }
        end=Clock::now();
    }
    const Point* Find(Id id) const noexcept {
        unsigned slot=Hash(id);
        while (auto link=data->indices[slot]) {
            const auto& s=data->samples[(link&0x7fffffff)-1];
            if (s.id==id) return link&0x80000000 ? nullptr : &s.point;
            slot=(slot+1)&(Slots-1);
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
                if (p->epoch==epoch && p->tick==tick-1) {previous=p;continue;}
                if (p->epoch==epoch && p->tick==tick) {captured=true;continue;}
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
