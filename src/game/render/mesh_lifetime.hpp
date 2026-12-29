#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::graphics::mesh_lifetime {
// Private ACT diagnostic. No object keys, tickets, or callbacks in the tape.
// One open capture at a time. Only a numeric receipt survives the CPU join.
using Id=unsigned long long;
struct Ticket { Id id=0; unsigned slot=0; };
struct Proof {
    Id serial=0,generation=0,id=0;
    unsigned sync=0,producer=0,consumer=0,ordinal=0;
    long long start=0,end=0,draw=0,destroyed=0,issue=0;

    // Called only on S_OK from the slot's own issued event, before Clear.
    template<class Tape>
    bool Confirm(const Tape& t,unsigned owner,long long observed) const noexcept {
        return id && serial==t.serial && generation==t.generation && sync==t.frame &&
               producer==owner && issue && issue<observed;
    }
    void Report(long long observed) const noexcept {
        std::fprintf(stderr,"Fork mesh lifetime sync=%u serial=%llu generation=%llu id=%llu producer=%u consumer=%u ordinal=%u draw=%lld tick=%u start=%lld end=%lld destroyed=%lld issue=%lld retired=%lld after=%u\n",
            sync,serial,generation,id,producer,consumer,ordinal,draw,sync+1,start,end,destroyed,issue,observed,unsigned(draw>destroyed));
    }
};

class Ledger;
inline thread_local Ledger* active=nullptr;
// A foreign constructor or destructor could recycle the same address in
// between two ACT observations. Reject that window without sharing the map.
inline std::atomic<bool> watching{false};
inline std::atomic<Id> foreign{0};

class Ledger {
    static constexpr unsigned capacity=4096;
    struct Entry {
        std::uintptr_t key;
        Id id;
        unsigned draw; // one based, zero until DrawMesh was recorded
    } entries[capacity];
    struct Death { Id id; unsigned draw; long long stamp; } deaths[64];
    unsigned count=0;
    Id next=0,revision=0,serial=0,generation=0;
    long long (*stamp)() noexcept=nullptr;

    // A full probe window loses a sample. Never replace an unrelated key.
    // Dead keys remain until Begin, preserving probe chains across reuse.
    Entry* Find(const void* object,bool insert) noexcept {
        const auto key=reinterpret_cast<std::uintptr_t>(object);
        if (!key) return nullptr;
        const auto first=(key>>4)^(key>>16);
        for (unsigned i=0;i<8;++i) {
            auto& entry=entries[(first+i)&(capacity-1)];
            if (entry.key==key) return &entry;
            if (!entry.key) {
                if (!insert) return nullptr;
                entry.key=key;
                return &entry;
            }
        }
        if (insert) ++dropped;
        return nullptr;
    }
public:
    unsigned captured=0,dropped=0;
    Ledger()=default;
    Ledger(const Ledger&)=delete;
    ~Ledger() { if (active==this) Cancel(); }
    void Begin(Id packet,Id epoch,long long (*clock)() noexcept) noexcept {
        std::memset(entries,0,sizeof entries);
        count=captured=dropped=0;
        serial=packet;
        generation=epoch;
        stamp=clock;
        revision=foreign.load();
        active=this;
        watching.store(true);
    }
    static void Cancel() noexcept {
        if (!active) return;
        watching.store(false);
        active=nullptr;
    }
    Ticket Observe(const void* object) noexcept {
        auto* e=Find(object,true);
        if (!e) return {};
        if (!e->id) e->id=++next;
        return {e->id,unsigned(e-entries)};
    }
    // Called after the pass, when callbacks may have destroyed or replaced
    // the renderable. Check the incarnation without dereferencing the task.
    template<class Tape>
    void Record(Ticket token,const Tape& t,unsigned draws,unsigned meshes) noexcept {
        if (!token.id || token.slot>=capacity || t.serial!=serial || t.generation!=generation ||
            t.draws!=draws+1 || t.meshes!=meshes+1 || t.source) return;
        auto& entry=entries[token.slot];
        if (entry.id!=token.id) return;
        if (!entry.draw) ++captured;
        entry.draw=t.draws;
    }
    void End_Object(const void* object,bool destructor) noexcept {
        auto* e=Find(object,false);
        if (!e || !e->id) return;
        if (destructor && e->draw) {
            if (count<sizeof deaths/sizeof *deaths) deaths[count++]={e->id,e->draw,stamp()};
            else ++dropped;
        }
        e->id=0;
        e->draw=0;
    }
    // Called after joining a complete worker submission. A failed call,
    // truncated timeline, or resampled range invalidates ordinal matching.
    template<class Tape>
    Proof Join(const Tape& t,unsigned owner,unsigned tick,long long begin,long long end,
               long long issue) noexcept {
        if (active!=this) return {};
        Cancel();
        const auto& r=t.result;
        if (foreign.load()!=revision || serial!=t.serial || generation!=t.generation ||
            !owner || t.producer!=owner || !r.thread || r.thread==owner || r.errors ||
            t.source || t.sampled_serial || t.draws!=r.samples ||
            r.samples>sizeof t.completed/sizeof *t.completed ||
            tick!=t.frame+1u || !t.queued || begin<=t.queued || end<=begin ||
            !issue || end>issue || r.start<t.queued || r.end>issue) return {};
        Proof best;
        for (unsigned i=0;i<count;++i) {
            const auto& d=deaths[i];
            if (d.stamp<=begin || d.stamp>=end || !d.draw || d.draw>r.samples) continue;
            const auto at=t.completed[d.draw-1];
            if (at<r.start || at>r.end || (best.id && at<=d.stamp)) continue;
            best={serial,generation,d.id,t.frame,owner,r.thread,d.draw-1,begin,end,at,d.stamp,issue};
            if (at>d.stamp) break;
        }
        return best;
    }
};

inline void End_Object(const void* object,bool destructor) noexcept {
    if (!watching.load(std::memory_order_relaxed)) return;
    if (active) active->End_Object(object,destructor);
    else foreign.fetch_add(1);
}
}
