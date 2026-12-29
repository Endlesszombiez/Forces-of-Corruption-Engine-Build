#pragma once
#include "motion_samples.hpp"
#include <cstdio>

namespace engine::graphics::tick_transforms {
// All addresses stay in this owner-side directory. Only the dense values
// are eligible for copying to frame slots and asynchronous preparation.
using Id=std::uint64_t;
constexpr Id tag=Id{1}<<63;
struct Value {
    Id id;
    float previous[12],current[12];
};
struct Key {
    std::uintptr_t matrix,parent;
    unsigned birth,parent_birth;
    bool operator==(const Key&) const = default;
    static Key Read(const float* rows,const void* owner) noexcept {
        const auto parent=reinterpret_cast<std::uintptr_t>(owner);
        auto version=[](const void* p) {
            return motion::generations[motion::Index(p)].load(std::memory_order_relaxed);
        };
        return {reinterpret_cast<std::uintptr_t>(rows),parent,version(rows),
            parent ? version(reinterpret_cast<const void*>(parent+0x38)) : 0u};
    }
};
struct Table {
    static constexpr unsigned limit=16384, buckets=2*limit;
    static_assert(buckets==(1u<<15));
    unsigned short index[buckets];
    Key keys[limit];
    bool paired[limit];
    Value values[limit];
    unsigned count,rewrites,dropped;
    void Clear() noexcept {
        std::memset(index,0,sizeof index);
        count=rewrites=dropped=0;
    }
    unsigned Slot(Key key) const noexcept {
        auto x=key.matrix>>4;
        unsigned slot=unsigned((x^(x>>17))*0x9e3779b97f4a7c15ull>>49);
        for (unsigned probe=0;probe<32;++probe,slot=(slot+1)&(buckets-1)) {
            if (!index[slot] || keys[index[slot]-1].matrix==key.matrix) return slot;
        }
        return buckets;
    }
    const Value* Find(Key key) const noexcept {
        const auto s=Slot(key);
        if (s==buckets || !index[s]) return nullptr;
        const unsigned i=index[s]-1;
        return keys[i]==key ? &values[i] : nullptr;
    }
    void Write(Key key,const float* rows,const Table* previous,Id& next) noexcept {
        const auto s=Slot(key);
        if (s==buckets || (!index[s] && count==limit)) { ++dropped; return; }
        const bool replace=index[s]!=0;
        if (!replace) index[s]=static_cast<unsigned short>(++count);
        const unsigned i=index[s]-1;
        auto& value=values[i];
        if (replace) ++rewrites;
        if (!replace || keys[i]!=key) {
            keys[i]=key;
            const auto* before=!replace && previous ? previous->Find(key) : nullptr;
            value.id=before ? before->id : tag|++next;
            paired[i]=before!=nullptr;
            if (before) std::memcpy(value.previous,before->current,sizeof value.previous);
        }
        if (!paired[i]) std::memcpy(value.previous,rows,sizeof value.previous);
        std::memcpy(value.current,rows,sizeof value.current);
    }
};
struct Journal {
    Table buffers[2];
    const Table* published=nullptr;
    std::uintptr_t mode=0;
    Id epoch=0;
    unsigned sync=0,step=0;
};
inline thread_local std::unique_ptr<Journal> journal;
inline thread_local Id next_id=0;
class Tick;
inline thread_local Tick* writer=nullptr;
inline void Reset() noexcept {
    writer=nullptr;
    journal.reset();
}
class Tick {
    Table* output=nullptr;
    const Table* previous=nullptr;
    std::uintptr_t mode;
    Id generation;
    unsigned sync,step;
public:
    Tick(const void* owner,Id epoch,unsigned frame,unsigned before) noexcept :
        mode(reinterpret_cast<std::uintptr_t>(owner)),generation(epoch),sync(frame),step(before) {
        // A reentrant update may not mutate an outer writer's storage.
        if (writer || !owner) { Reset(); return; }
        if (!journal) journal.reset(new(std::nothrow) Journal);
        if (!journal) { std::fprintf(stderr,"Fork tick unavailable sync=%u reason=allocation\n",sync); return; }
        motion::tracking.store(true,std::memory_order_relaxed);
        auto& j=*journal;
        if (mode==j.mode && generation==j.epoch && sync-j.sync==1 && step==j.step)
            previous=j.published;
        output=&j.buffers[previous==j.buffers];
        output->Clear();
        j.published=nullptr;
        writer=this;
    }
    Tick(const Tick&)=delete;
    ~Tick() { if (writer==this) writer=nullptr; }
    void Write(const float* rows,const void* parent) noexcept {
        output->Write(Key::Read(rows,parent),rows,previous,next_id);
    }
    bool Publish(const void* owner,Id epoch,unsigned frame,unsigned after) noexcept {
        if (writer!=this) return false;
        writer=nullptr;
        if (mode!=reinterpret_cast<std::uintptr_t>(owner) || generation!=epoch ||
            frame!=sync || after-step!=1) return false;
        auto& j=*journal;
        j.mode=mode;
        j.epoch=generation;
        j.sync=sync;
        j.step=after;
        j.published=output;
        std::fprintf(stderr,"Fork tick poses sync=%u step=%u count=%u rewrites=%u dropped=%u consecutive=%u\n",
            sync,after,output->count,output->rewrites,output->dropped,unsigned(previous!=nullptr));
        return true;
    }
};
inline const Table* Published(std::uintptr_t mode,Id epoch,unsigned sync) noexcept {
    if (!journal || journal->mode!=mode || journal->epoch!=epoch || journal->sync!=sync) return nullptr;
    return journal->published;
}
}
