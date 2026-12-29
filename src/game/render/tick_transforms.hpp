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
    static constexpr unsigned limit=32768, bucket_bits=16, buckets=1u<<bucket_bits;
    static_assert(limit<=UINT16_MAX && buckets==2*limit);
    // One-based links into the dense records. Even a long cluster consumes
    // only its own records and cannot evict another matrix. Reset just the
    // 8 KiB occupancy map. No stale head or link is read after Clear().
    std::uint64_t occupied[buckets/64];
    std::uint16_t heads[buckets],links[limit];
    Key keys[limit];
    bool paired[limit];
    Value values[limit];
    unsigned count,rewrites,dropped;
    void Clear() noexcept {
        std::memset(occupied,0,sizeof occupied);
        count=rewrites=dropped=0;
    }
    static unsigned Bucket(std::uintptr_t matrix) noexcept {
        const auto x=matrix>>4;
        return unsigned(((x^(x>>17))*0x9e3779b97f4a7c15ull)>>(64-bucket_bits));
    }
    std::uint16_t Head(unsigned bucket) const noexcept {
        return occupied[bucket/64] & (std::uint64_t{1}<<(bucket%64)) ? heads[bucket] : 0;
    }
    // The address chooses a record, never its lifetime or attachment.
    unsigned Index(std::uintptr_t matrix) const noexcept {
        for (auto n=Head(Bucket(matrix));n;n=links[n-1])
            if (keys[n-1].matrix==matrix) return n-1;
        return limit;
    }
    const Value* Find(const Key& key) const noexcept {
        const auto i=Index(key.matrix);
        return i!=limit && keys[i]==key ? &values[i] : nullptr;
    }
    const Value* Write(const Key& key,const float* rows,const Table* previous,Id& next,bool observed=false,bool cut=false,bool qualify=false) noexcept {
        auto i=Index(key.matrix);
        const bool replace=i!=limit;
        if (!replace) {
            if (count==limit) { ++dropped; return nullptr; }
            const auto bucket=Bucket(key.matrix);
            i=count++;
            links[i]=Head(bucket);
            heads[bucket]=static_cast<std::uint16_t>(i+1);
            occupied[bucket/64]|=std::uint64_t{1}<<(bucket%64);
        }
        auto& value=values[i];
        if (replace) ++rewrites;
        if (!replace || keys[i]!=key) {
            keys[i]=key;
            const auto* before=(!replace || qualify) && previous ? previous->Find(key) : nullptr;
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
        return &value;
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
    unsigned attachments=0,observed=0,inserted=0,clean=0;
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
        value=output->Write(key,rows,previous,next_id,true);
        inserted+=output->count-before;
        return value ? value->id : 0;
    }
    void Child(const float* rows,const void* parent,Id id,int bone) noexcept {
        if (writer!=this || !rows || !parent || !id || bone<0) return;
        const auto* root_rows=reinterpret_cast<const float*>(static_cast<const std::byte*>(parent)+0x38);
        const auto i=output->Index(reinterpret_cast<std::uintptr_t>(root_rows));
        if (i==Table::limit) return;
        auto k=Key::Read(rows,parent);
        if (output->values[i].id!=id || output->keys[i].birth!=k.parent_birth) return;
        // A setter recorded earlier in the same tick knows only the parent.
        // Qualify its final value with the actual attachment. A change seen
        // outside a paid write cannot establish an interpolation interval.
        const auto* raw=output->Find(k);
        const bool paid=raw && !std::memcmp(raw->current,rows,sizeof raw->current);
        k.root=id;
        k.bone=bone;
        if (output->Write(k,rows,previous,next_id,!paid,!output->paired[i],paid)) ++clean;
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
        if (clean) std::fprintf(stderr,"Fork sealed children sync=%u count=%u\n",sync,clean);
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
    const auto i=table.Index(key.matrix);
    if (i==Table::limit) return nullptr;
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
// ACT-only scoped attachment identity. Acquired after BeforeRender,
// billboard orientation, visibility, lighting and modifier callbacks.
// A nested hierarchy masks the outer binding even if it is unsupported.
class Binding;
inline thread_local Binding* binding=nullptr;
class Binding {
    Binding* outer=binding;
    Render* frame=rendering;
    const void* context;
    const void* object;
    const void* parent;
    const void* layer;
    int bone;
    Key child{};
public:
    Binding(const void* ctx,const void* model,const void* scene,const void* item,int index) noexcept :
        context(ctx),object(item),parent(model),layer(scene),bone(index) {
        binding=nullptr;
        if (!frame || !item || !model || !ctx) return;
        child=Key::Read(reinterpret_cast<const float*>(static_cast<const std::byte*>(item)+0x38),model);
        binding=this;
    }
    Binding(const Binding&)=delete;
    ~Binding() { binding=outer; }
    static bool Applies(const void* ctx,const void* item) noexcept {
        return binding && binding->frame==rendering && binding->context==ctx && binding->object==item;
    }
    // Validate at the mesh task's actual slot-12 read, after child callbacks.
    // No model callback, key or bone array is handed to a worker.
    bool Qualify(Key& key,std::uintptr_t scene,const Table& table) const noexcept {
        if (bone<0 || child!=key || scene!=reinterpret_cast<std::uintptr_t>(layer) ||
            !frame || frame!=rendering || frame->Current()!=&table) return false;
        const auto* rows=reinterpret_cast<const float*>(static_cast<const std::byte*>(parent)+0x38);
        const auto* root=table.Find(Key::Read(rows,layer));
        if (!root || std::memcmp(rows,root->current,sizeof root->current)) return false;
        key.root=root->id;
        key.bone=bone;
        return true;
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
