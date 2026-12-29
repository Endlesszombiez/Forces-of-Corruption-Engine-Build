#pragma once
#include "motion_samples.hpp"
#include <cstdio>

namespace engine::graphics::tick_transforms {
// All addresses stay in this owner-side directory. Only the dense values
// are eligible for copying to frame slots and asynchronous preparation.
using Id=std::uint64_t;
constexpr Id tag=Id{1}<<63;
constexpr Id animated=Id{1}<<62;
struct Value {
    Id id;
    float previous[12],current[12];
};
struct Key {
    std::uintptr_t matrix,parent;
    unsigned birth,parent_birth;
    Id root=0;
    int bone=0;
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
    void Write(Key key,const float* rows,const Table* previous,Id& next,bool observed=false,bool cut=false) noexcept {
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
        // A display-side change without a matching paid write is a cut.
        // Preserve identity, but never rewind to an older tick endpoint.
        if (cut || (observed && paired[i] && std::memcmp(value.previous,rows,sizeof value.previous)))
            paired[i]=false;
        if (!paired[i]) std::memcpy(value.previous,rows,sizeof value.previous);
        std::memcpy(value.current,rows,sizeof value.current);
    }
};
struct Journal {
    Table buffers[2];
    // Unlike the sealed simulation tables, these collect lazy animation
    // results on the owner. No worker ever holds a directory pointer.
    Table late[2];
    Table* evaluated=nullptr;
    const Table* last=nullptr;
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
    unsigned attachments=0,observed=0,inserted=0;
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
    void Attachment(const float* child_rows,const void* parent,const float* computed_rows) noexcept {
        output->Write(Key::Read(child_rows,parent),computed_rows,previous,next_id);
        ++attachments;
    }
    // Observe the actual final transform of every scene root during the
    // paid tick, regardless of visibility queue availability. Static or unchanged objects need not
    // have invoked Set_Transform this tick. Never refresh a lazy pose.
    Id Root(const float* rows,const void* parent) noexcept {
        if (writer!=this || !rows || !parent) return 0;
        const auto key=Key::Read(rows,parent);
        const auto* value=output->Find(key);
        ++observed;
        if (value && !std::memcmp(value->current,rows,sizeof value->current)) return value->id;
        const auto before=output->count;
        output->Write(key,rows,previous,next_id,true);
        inserted+=output->count-before;
        value=output->Find(key);
        return value ? value->id : 0;
    }
    bool Accepts(const void* owner,Id epoch,unsigned frame,unsigned after) const noexcept {
        return writer==this && mode==reinterpret_cast<std::uintptr_t>(owner) &&
               generation==epoch && frame==sync && after-step==1;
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
        j.last=previous ? j.evaluated : nullptr;
        j.evaluated=&j.late[output==j.buffers+1];
        j.evaluated->Clear();
        j.published=output;
        if (observed) std::fprintf(stderr,"Fork scene roots sync=%u observed=%u inserted=%u\n",sync,observed,inserted);
        std::fprintf(stderr,"Fork tick poses sync=%u step=%u count=%u rewrites=%u dropped=%u consecutive=%u attachments=%u\n",
            sync,after,output->count,output->rewrites,output->dropped,unsigned(previous!=nullptr),attachments);
        return true;
    }
};
inline const Table* Published(std::uintptr_t mode,Id epoch,unsigned sync) noexcept {
    if (!journal || journal->mode!=mode || journal->epoch!=epoch || journal->sync!=sync) return nullptr;
    return journal->published;
}
inline const Value* Evaluated(Key key) noexcept {
    const auto& table=*journal->evaluated;
    const auto s=table.Slot(key);
    if (s==Table::buckets || !table.index[s]) return nullptr;
    const auto i=table.index[s]-1;
    const auto& source=table.keys[i];
    key.root=source.root;
    key.bone=source.bone;
    return key==source ? table.values+i : nullptr;
}

// A lazy animation can run in elapsed advance, before a scene is queued.
// Limit access to one render scope, checking the same publication at the
// actual root read (after animation callbacks) and each attachment write.
class Render;
inline thread_local Render* rendering=nullptr;
class Render {
    Render* outer=rendering;
    std::uintptr_t mode;
    Id epoch;
    unsigned frame;
public:
    unsigned roots=0,changed=0,absent=0,children=0;
    Render(const void* owner,Id generation,unsigned sync) noexcept :
        mode(reinterpret_cast<std::uintptr_t>(owner)),epoch(generation),frame(sync) {
        rendering=owner && Current() ? this : nullptr;
    }
    const Table* Current() const noexcept { return Published(mode,epoch,frame); }
    Render(const Render&)=delete;
    ~Render() {
        rendering=outer;
        if (roots || changed || absent)
            std::fprintf(stderr,"Fork hierarchy sync=%u roots=%u changed=%u missing=%u children=%u overflow=%u\n",
                frame,roots,changed,absent,children,Current() ? journal->evaluated->dropped : 0u);
    }
};
class Evaluation;
inline thread_local Evaluation* evaluation=nullptr;
class Evaluation {
    Evaluation* outer=evaluation;
    Render* frame=rendering;
    const float* rows;
    Key key{};
    Id root=0;
    bool continuous=false;
public:
    Evaluation(const float* matrix,const void* parent) noexcept : rows(matrix) {
        if (frame) key=Key::Read(rows,parent);
        evaluation=frame ? this : nullptr;
    }
    Evaluation(const Evaluation&)=delete;
    ~Evaluation() { evaluation=outer; }
    static const float* Select(const float* source) noexcept {
        auto* e=evaluation;
        if (!e || e->rows!=source || e->frame!=rendering) return source;
        auto* table=rendering->Current();
        if (!table) return source;
        const auto* published=table->Find(e->key);
        if (!published) { ++rendering->absent; return source; }
        if (e->key!=Key::Read(source,reinterpret_cast<const void*>(e->key.parent)) ||
            std::memcmp(source,published->current,48)) { ++rendering->changed; return source; }
        ++rendering->roots;
        e->root=published->id;
        e->continuous=table->paired[published-table->values];
        return published->current;
    }
    void Bind(const float* child,const void* parent,int bone,const float* computed) const noexcept {
        if (!root || frame!=rendering || !frame->Current()) return;
        auto k=Key::Read(child,parent);
        if (k.parent_birth!=key.birth || k.parent+0x38!=key.matrix) return;
        k.root=root;
        k.bone=bone;
        // Child rows are world-space. A parent cut also cuts children,
        // even with an unchanged parent identity and attachment bone.
        journal->evaluated->Write(k,computed,journal->last,next_id,false,!continuous);
        ++frame->children;
    }
};
}
