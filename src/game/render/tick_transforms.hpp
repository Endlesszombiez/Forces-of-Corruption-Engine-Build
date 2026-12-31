#pragma once
#include "motion_samples.hpp"
#include "sky_facing.hpp"
#include "scene_lights.hpp"
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include "game/threading/snapshot_work.hpp"

namespace engine::graphics::tick_transforms {
// Setter reduction has no dependencies on live renderables or graphics state.
using Id=std::uint64_t;
constexpr Id tag=Id{1}<<63;
constexpr Id animated=Id{1}<<62;
struct Value {
    Id id;
    float previous[12],current[12];
};
// ACT interns allocation pages. Object offsets and lifetime stamps form
// numeric keys even across blocks spanning a page boundary. The directory
// stays here. Neither live addresses nor generation lookups reach Prepare.
struct Pages {
    static constexpr unsigned bits=20, slots=32768;
    std::uintptr_t page[slots]{};
    bool exhausted=false;
    Id Token(std::uintptr_t address,bool required=true) noexcept {
        if (!address) return 0;
        const auto block=(address>>bits)+1;
        unsigned i=unsigned((block*0x9e3779b97f4a7c15ull)>>(64-15));
        for (unsigned n=0;n<128;++n,i=(i+1)&(slots-1)) {
            if (!page[i]) page[i]=block;
            if (page[i]==block) return (Id(i+1)<<bits)|(address&((1u<<bits)-1));
        }
        if (required) exhausted=true;
        return 0;
    }
};
inline thread_local Pages* directory=nullptr;
inline Id Token(std::uintptr_t address) noexcept {
    // The inline-only reference path has no worker or page directory.
    return directory ? directory->Token(address) : address;
}
struct Key {
    Id matrix,parent;
    unsigned birth,parent_birth;
    Id root=0;
    int bone=0;
    bool operator==(const Key&) const = default;
    static Key Make(std::uintptr_t rows,std::uintptr_t parent,unsigned birth,unsigned pb) noexcept {
        const auto owner=Token(parent);
        return {parent && !owner ? 0 : Token(rows),owner,birth,pb};
    }
    static Key Read(const float* rows,const void* owner) noexcept {
        const auto parent=reinterpret_cast<std::uintptr_t>(owner);
        return Make(reinterpret_cast<std::uintptr_t>(rows),parent,motion::Transform_Birth(rows),
            parent ? motion::Transform_Birth(reinterpret_cast<const void*>(parent+0x38)) : 0u);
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
        if (!key.matrix) { ++dropped; return nullptr; }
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
struct Setter {
    Key key;
    float rows[12];
    void Capture(const Key& identity,const float* source) noexcept {
        key=identity;
        std::memcpy(rows,source,sizeof rows);
    }
};
struct Reduction {
    static constexpr unsigned capacity=32768;
    std::unique_ptr<Setter[]> rows;
    unsigned count=0;
    Id start=0,end=0;
    std::shared_ptr<const Table> previous;
    std::shared_ptr<Table> result;
    long long elapsed=0;
#ifdef TRANSFORM_REDUCTION_TEST
    static inline std::atomic<bool> stall=false,entered=false;
#endif
    void Fold(Table& out,Id& id) const noexcept {
        for (unsigned i=0;i<count;++i) out.Write(rows[i].key,rows[i].rows,previous.get(),id);
    }
    void Prepare() noexcept {
        using Clock=std::chrono::steady_clock;
        const auto begin=Clock::now();
#ifdef TRANSFORM_REDUCTION_TEST
        if (stall.load()) {
            entered.store(true);
            while (stall.load()) SwitchToThread();
        }
#endif
        end=start;
        Fold(*result,end);
        elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-begin).count();
    }
};
using Queue=jobs::Snapshot_Queue<Reduction,2>;
inline thread_local Queue queue;

// Simulation-owned attachment endpoints. The pose worker sees numeric
// skeletons only. These two ACT tables retain no scene or worker pointers.
// Bind admits a row only after the ABI's actual attachment write agrees.
struct Playback {
    Id clip,generation;
    unsigned frame;
    bool Same_Clip(const Playback& other) const noexcept {
        return clip==other.clip && generation==other.generation;
    }
    bool operator==(const Playback&) const = default;
};
struct Prepared_Children {
    Table rows;
    unsigned ordinal[Table::limit];
    bool bound[Table::limit];
    Id staged_by[Table::limit];
    Playback playback[Table::limit];
    void Clear() noexcept { rows.Clear(); }
};
constexpr Id prepared_tag=Id{1}<<61;
constexpr Id clip_tag=Id{1}<<60;

// Sky identity stays on ACT. Clean instances already have a paid basis.
// For dirty instances fill the same descriptor from the completed numeric
// pose job only after revalidating the paid root, rig, clip and track time.
struct Sky_Bones {
    struct Entry {
        Key key;
        Playback playback;
        unsigned slot,parent;
        sky_facing::Source source;
        bool dirty,ready;
    };
    static constexpr unsigned limit=32;
    Entry entries[limit];
    sky_facing::Continuation displays[limit];
    unsigned count=0,overflow=0;
    void Complete(Id root,Playback clip,const auto* world,unsigned n) noexcept {
        for (unsigned j=0;j<count;++j) {
            auto& e=entries[j];
            if (!e.dirty || e.key.root!=root || e.playback!=clip ||
                unsigned(e.key.bone)>=n || e.parent>=n) continue;
            e.source.Base(world[e.key.bone].Row[0],world[e.parent].Row[0]);
            e.ready=true;
        }
    }
    const Entry* Find(const Key& key,unsigned slot) const noexcept {
        for (unsigned j=0;j<count;++j) {
            const auto& e=entries[j];
            if (e.ready && e.key==key && e.slot==slot) return &e;
        }
        return nullptr;
    }
};

struct Journal {
    Sky_Bones facing;
    scene_lights::Layer ambient,background;
    // Two outstanding packets can pin a source and a result each. The
    // newest published table and a private inline destination never wait.
    std::shared_ptr<Table> pool[6];
    std::shared_ptr<Table> published;
    std::shared_ptr<Table> Acquire() noexcept {
        for (auto& table:pool) {
            if (!table) {
                try { table=std::make_shared_for_overwrite<Table>(); }
                catch (...) { return {}; }
            }
            // Only ACT creates or releases references, including the pins
            // in a packet. A running worker never changes those references.
            if (table.use_count()==1) {
                table->Clear();
                return table;
            }
        }
        return {};
    }
    Pages pages;
    // ACT-only provenance. Clear on every new publication, including
    // transitions to modes that do not have a sky.
    std::uintptr_t sky=0;
    unsigned sky_birth=0;
    static constexpr unsigned tail_limit=2048;
    Setter tail[tail_limit];
    Table late[2];
    static constexpr unsigned invalid_slot=~1u;
    unsigned late_slot[2][Table::limit];
    Playback late_playback[2][Table::limit];
    // Legacy endpoints bridge a late worker only for the same attachment.
    const Table* Previous(const Key& key,unsigned slot,Playback playback) const noexcept {
        if (prior_children) {
            const auto& p=*prior_children;
            const auto i=p.rows.Index(key.matrix);
            if (i!=Table::limit && p.bound[i] && p.ordinal[i]==slot && p.rows.keys[i]==key &&
                p.playback[i].Same_Clip(playback))
                return &p.rows;
        }
        if (!last) return nullptr;
        const auto i=last->Index(key.matrix);
        const unsigned bank=last==late+1;
        return i!=Table::limit && late_slot[bank][i]==slot && last->keys[i]==key &&
            late_playback[bank][i].Same_Clip(playback) ? last : nullptr;
    }
    std::unique_ptr<Prepared_Children> children[2];
    Prepared_Children* prepared=nullptr;
    const Prepared_Children* prior_children=nullptr;
    void Rotate_Children(bool consecutive) noexcept {
        prior_children=consecutive ? prepared : nullptr;
        prepared=nullptr;
    }
    Prepared_Children* Output_Children() noexcept {
        if (!prepared) {
            auto& slot=children[prior_children && prior_children==children[0].get()];
            if (!slot) slot.reset(new(std::nothrow) Prepared_Children);
            if (!slot) return nullptr;
            prepared=slot.get();
            prepared->Clear();
        }
        return prepared;
    }
    Table* evaluated=nullptr;
    const Table* last=nullptr;
    std::uintptr_t mode=0;
    Id epoch=0;
    unsigned sync=0,step=0;
    bool parallel=false;
};
inline thread_local std::unique_ptr<Journal> journal;
inline thread_local Id next_id=0;
// Never reuse an outer render's authority after a same-tuple reentry.
inline thread_local Id publication_serial=0;
class Tick;
inline thread_local Tick* writer=nullptr;
inline void Reset() noexcept {
    writer=nullptr;
    directory=nullptr;
    journal.reset();
    // A cancelled worker owns all its inputs and its private result until
    // the queue observes completion. Never wait in a reentrant callback.
}
inline void Drain() noexcept {
    // Explicit lifecycle boundary. Invalidate first, then release the two
    // work handles and their pins before retiring a mode or device.
    Reset();
    queue.Reset();
}
class Tick {
    std::shared_ptr<Table> output;
    std::shared_ptr<const Table> prior;
    const Table* previous=nullptr;
    Queue::Lease lease;
    Reduction* packet=nullptr;
    bool sent=false,consumed=false,parallel=false;
    unsigned tail=0,prefix=0;
    long long worker_ns=0;
    const char* reason="none";
    std::uintptr_t mode;
    Id generation;
    unsigned sync,step;
    unsigned attachments=0,observed=0,inserted=0,clean=0;
    void Record(const Key& key,const float* rows) noexcept {
        if (writer!=this) return;
        if (packet) {
            if (!sent && packet->count<Reduction::capacity) {
                packet->rows[packet->count++].Capture(key,rows);
                return;
            }
            if (sent && tail<Journal::tail_limit) {
                journal->tail[tail++].Capture(key,rows);
                return;
            }
            reason=sent ? "tail_capacity" : "prefix_capacity";
            Finish();
        }
        output->Write(key,rows,previous,next_id);
    }
public:
    Tick(const void* owner,Id epoch,unsigned frame,unsigned before,bool dispatch=false) noexcept :
        parallel(dispatch),mode(reinterpret_cast<std::uintptr_t>(owner)),generation(epoch),sync(frame),step(before) {
        if (writer || !owner) { Reset(); return; }
        if (journal && (journal->pages.exhausted || journal->parallel!=parallel)) Reset();
        if (!journal) journal.reset(new(std::nothrow) Journal);
        if (!journal) { std::fprintf(stderr,"Fork tick unavailable sync=%u reason=allocation\n",sync); return; }
        motion::tracking.store(true,std::memory_order_relaxed);
        auto& j=*journal;
        j.parallel=parallel;
        directory=parallel ? &j.pages : nullptr;
        if (mode==j.mode && generation==j.epoch && sync-j.sync==1 && step==j.step)
            prior=j.published;
        previous=prior.get();
        j.published.reset();
        j.sky=0;
        j.facing.count=j.facing.overflow=0;
        j.ambient.scene=j.background.scene=0;
        if (parallel) {
            packet=lease.Acquire(queue);
            if (packet) {
                packet->result.reset();
                packet->previous.reset();
                packet->count=0;
                if (!packet->rows) packet->rows.reset(new(std::nothrow) Setter[Reduction::capacity]);
                if (!packet->rows) { reason="allocation"; packet=nullptr; }
            } else reason="busy";
        }
        output=j.Acquire();
        if (!output) {
            std::fprintf(stderr,"Fork tick unavailable sync=%u reason=table\n",sync);
            return;
        }
        writer=this;
    }
    Tick(const Tick&)=delete;
    ~Tick() { if (writer==this) writer=nullptr; }
    bool Submitted() const noexcept { return sent; }
    bool Ready() const noexcept { return sent && lease.Poll()!=nullptr; }
    void Submit() noexcept {
        if (writer!=this || !packet || sent) return;
        if (packet->count<128) { reason="small"; Finish(); return; }
        packet->result=journal->Acquire();
        if (!packet->result) { reason="storage"; Finish(); return; }
        packet->start=next_id;
        packet->previous=prior;
        sent=lease.Submit();
        if (!sent) { reason="dispatch"; Finish(); }
    }
    void Finish(bool force_inline=false) noexcept {
        if (writer!=this || !packet) return;
        prefix=packet->count;
        const auto* done=sent && !force_inline ? lease.Poll() : nullptr;
        if (done && next_id==done->start) {
            output=done->result;
            next_id=done->end;
            worker_ns=done->elapsed;
            consumed=true;
        } else {
            // Input remains read-only until retirement. A late callback can
            // finish into its own table even after the next tick publishes.
            if (sent) reason=force_inline ? "forced" : done ? "id_changed" : "late";
            if (!sent) packet->previous=prior;
            packet->Fold(*output,next_id);
        }
        packet=nullptr;
        for (unsigned i=0;i<tail;++i) {
            const auto& item=journal->tail[i];
            output->Write(item.key,item.rows,previous,next_id);
        }
    }
    void Write(const float* rows,const void* parent) noexcept {
        Record(Key::Read(rows,parent),rows);
    }
    void Attachment(const float* child_rows,const void* parent,const float* computed_rows) noexcept {
        Record(Key::Read(child_rows,parent),computed_rows);
        ++attachments;
    }
    // Observe the actual final transform of every scene root during the
    // paid tick, regardless of visibility queue availability. Static or unchanged objects need not
    // have invoked Set_Transform this tick. Never refresh a lazy pose.
    Id Root(const float* rows,const void* parent) noexcept {
        if (writer!=this || !rows || !parent) return 0;
        Finish();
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
        Finish();
        const auto i=output->Index(Token(reinterpret_cast<std::uintptr_t>(root_rows)));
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
    // Optional layers join after setter reduction and main scene capture.
    // Reserve pessimistically so even a cold layer cannot displace main rows.
    bool Begin_Sky(const void* layer,unsigned birth,unsigned needed) noexcept {
        if (writer!=this || !layer || !needed || journal->sky) return false;
        Finish();
        if (needed>Table::limit-output->count) return false;
        journal->sky=reinterpret_cast<std::uintptr_t>(layer);
        journal->sky_birth=birth;
        return true;
    }
    unsigned Clean_Count() const noexcept { return clean; }
    bool Accepts(const void* owner,Id epoch,unsigned frame,unsigned after) const noexcept {
        return writer==this && mode==reinterpret_cast<std::uintptr_t>(owner) &&
               generation==epoch && frame==sync && after-step==1;
    }
    bool Publish(const void* owner,Id epoch,unsigned frame,unsigned after) noexcept {
        if (writer!=this) return false;
        if (!Accepts(owner,epoch,frame,after)) { writer=nullptr; return false; }
        Finish();
        writer=nullptr;
        if (parallel) std::fprintf(stderr,
            "Fork transform reduction sync=%u prefix=%u tail=%u sent=%u consumed=%u worker_ns=%lld reason=%s\n",
            sync,prefix,tail,unsigned(sent),unsigned(consumed),worker_ns,reason);
        if (journal->pages.exhausted) {
            std::fprintf(stderr,"Fork tick unavailable sync=%u reason=page_capacity\n",sync);
            return false;
        }
        auto& j=*journal;
        j.mode=mode;
        j.epoch=generation;
        j.sync=sync;
        j.step=after;
        j.Rotate_Children(previous!=nullptr);
        j.last=previous ? j.evaluated : nullptr;
        j.evaluated=&j.late[j.last==j.late];
        j.evaluated->Clear();
        j.published=output;
        ++publication_serial;
        if (clean) std::fprintf(stderr,"Fork sealed children sync=%u count=%u\n",sync,clean);
        if (observed) std::fprintf(stderr,"Fork scene roots sync=%u observed=%u inserted=%u\n",sync,observed,inserted);
        std::fprintf(stderr,"Fork tick poses sync=%u step=%u count=%u rewrites=%u dropped=%u consecutive=%u attachments=%u\n",
            sync,after,output->count,output->rewrites,output->dropped,unsigned(previous!=nullptr),attachments);
        return true;
    }
};
// Optional observations must not poison the required setter directory.
inline bool Sky_Key(const void* rows,const void* parent) noexcept {
    return !directory || (directory->Token(reinterpret_cast<std::uintptr_t>(parent),false) &&
                          directory->Token(reinterpret_cast<std::uintptr_t>(rows),false));
}
inline const Table* Published(std::uintptr_t mode,Id epoch,unsigned sync) noexcept {
    if (!journal || journal->mode!=mode || journal->epoch!=epoch || journal->sync!=sync) return nullptr;
    return journal->published.get();
}
inline void Revoke(Id matrix) noexcept {
    auto* children=journal && journal->published ? journal->prepared : nullptr;
    if (!children) return;
    const auto i=children->rows.Index(matrix);
    if (i!=Table::limit) children->bound[i]=false;
}
inline bool Matches_Playback(Id matrix,Playback playback) noexcept {
    const auto* children=journal && journal->published ? journal->prepared : nullptr;
    if (!children) return false;
    const auto i=children->rows.Index(matrix);
    return i!=Table::limit && children->bound[i] && children->playback[i]==playback;
}
inline const Value* Prepared(const Key& key,unsigned ordinal) noexcept {
    const auto* children=journal && journal->published ? journal->prepared : nullptr;
    if (!children) return nullptr;
    const auto i=children->rows.Index(key.matrix);
    if (i==Table::limit || !children->bound[i] || children->ordinal[i]!=ordinal ||
        children->rows.keys[i]!=key) return nullptr;
    return &children->rows.values[i];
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
    Id serial=publication_serial;
    unsigned frame;
public:
    unsigned roots=0,changed=0,absent=0,children=0;
    unsigned checked_children=0,checked_slots=0,checked_misses=0;
    Render(const void* owner,Id generation,unsigned sync) noexcept :
        mode(reinterpret_cast<std::uintptr_t>(owner)),epoch(generation),frame(sync) {
        rendering=owner && Current() ? this : nullptr;
    }
    const Table* Current() const noexcept {
        return serial==publication_serial ? Published(mode,epoch,frame) : nullptr;
    }
    Render(const Render&)=delete;
    ~Render() {
        rendering=outer;
        if (checked_children)
            std::fprintf(stderr,"Fork collect sync=%u children=%u slots=%u misses=%u\n",
                frame,checked_children,checked_slots,checked_misses);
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
    const unsigned ordinal;
    Key child{};
    // Prepared rows append within one publication. Keep only a numeric
    // position across callbacks. Never retain a table, row or bound flag.
    unsigned position=~0u, size=0;
    Id publication=0;
    bool verify=false;
    unsigned Locate(const Prepared_Children& p,Id matrix) const noexcept {
        if (publication!=publication_serial || matrix!=child.matrix ||
            (position==Table::limit ? size!=p.rows.count :
             position>=p.rows.count || p.rows.keys[position].matrix!=matrix))
            return p.rows.Index(matrix);
        if (verify) {
            if (p.rows.Index(matrix)!=position) {
                std::fprintf(stderr,"Fork collect stale child slot\n");
                std::abort();
            }
            ++frame->checked_slots;
            frame->checked_misses+=position==Table::limit;
        }
        return position;
    }
public:
    Binding(const void* ctx,const void* model,const void* scene,const void* item,int index,unsigned slot=~0u) noexcept :
        context(ctx),object(item),parent(model),layer(scene),bone(index),ordinal(slot) {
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
    unsigned Ordinal() const noexcept { return ordinal; }
    // The binding already interned this matrix before the sky checks.
    // Preserve the second token attempt if the required directory was full.
    Id Matrix() const noexcept {
        return child.matrix ? child.matrix : Token(reinterpret_cast<std::uintptr_t>(object)+0x38);
    }
    template<class Valid>
    void Check_Playback(Id matrix,Playback playback,bool check,Valid valid) noexcept {
        auto* p=journal && journal->published ? journal->prepared : nullptr;
        if (!p) return;
        position=p->rows.Index(matrix);
        size=p->rows.count;
        publication=publication_serial;
        verify=check;
        const bool matched=position!=Table::limit && p->bound[position] && p->playback[position]==playback;
        if (verify) {
            ++frame->checked_children;
            if (Token(reinterpret_cast<std::uintptr_t>(object)+0x38)!=matrix ||
                Matches_Playback(matrix,playback)!=matched) {
                std::fprintf(stderr,"Fork collect playback mismatch\n");
                std::abort();
            }
        }
        if (position!=Table::limit && !(matched && valid())) p->bound[position]=false;
        if (matrix!=child.matrix) position=~0u;
    }
    const Value* Prepared_Row(const Key& key) const noexcept {
        if (position==~0u) return Prepared(key,ordinal);
        const auto* p=journal && journal->published ? journal->prepared : nullptr;
        if (!p) return nullptr;
        const auto i=Locate(*p,key.matrix);
        const auto* result=i!=Table::limit && p->bound[i] && p->ordinal[i]==ordinal && p->rows.keys[i]==key ?
            &p->rows.values[i] : nullptr;
        if (verify && result!=Prepared(key,ordinal)) {
            std::fprintf(stderr,"Fork collect prepared mismatch\n");
            std::abort();
        }
        return result;
    }
    void Revoke_Row(Id matrix) const noexcept {
        if (position==~0u) return Revoke(matrix);
        auto* p=journal && journal->published ? journal->prepared : nullptr;
        if (!p) return;
        const auto i=Locate(*p,matrix);
        if (i!=Table::limit) p->bound[i]=false;
    }
    sky_facing::Recipe facing;
    Id facing_root=0;
    const Sky_Bones::Entry* Facing() const noexcept {
        const auto* table=frame && frame==rendering ? frame->Current() : nullptr;
        if (!table || binding!=this || !layer || reinterpret_cast<std::uintptr_t>(layer)!=journal->sky ||
            !journal->facing.count) return nullptr;
        auto key=child;
        return Qualify(key,journal->sky,*table) ? journal->facing.Find(key,ordinal) : nullptr;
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
    inline static thread_local Id sequence=0;
    const Id serial=++sequence;
    const Playback source_clip;
    Evaluation* outer=evaluation;
    Render* frame=rendering;
    const float* rows;
    const void* owner;
    Key key{};
    Id root=0;
    bool continuous=false;
public:
    Evaluation(const float* matrix,const void* parent,Playback clip={}) noexcept :
        source_clip(clip),rows(matrix),owner(parent) {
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
        if (e->key!=Key::Read(source,e->owner) ||
            std::memcmp(source,published->current,48)) { ++rendering->changed; return source; }
        ++rendering->roots;
        e->root=published->id;
        e->continuous=table->paired[published-table->values];
        return published->current;
    }
    // A batch is usable only when Select returned this exact paid row in
    // the current evaluation. Nested renders or resets revoke that right.
    static Id Selected(const float* selected) noexcept {
        auto* e=evaluation;
        if (!e || !e->root || e->frame!=rendering) return 0;
        const auto* table=rendering->Current();
        const auto* value=table ? table->Find(e->key) : nullptr;
        return value && value->id==e->root && value->current==selected ? e->root : 0;
    }
    // Called only from a validated Lookup before any attachment callbacks.
    // Take a value copy of the worker result, never a pointer to its lease.
    static bool Stage(const Key& child,unsigned ordinal,const float* world,Playback playback={}) noexcept {
        const auto* e=evaluation;
        if (!e || e->frame!=rendering || !rendering || !rendering->Current() ||
            playback!=e->source_clip || !child.root || child.root!=e->root || child.parent_birth!=e->key.birth ||
            child.parent!=Token(reinterpret_cast<std::uintptr_t>(e->rows)-0x38)) return false;
        auto* out=journal->Output_Children();
        if (!out) return false;
        const auto* prior=e->continuous ? journal->Previous(child,ordinal,playback) : nullptr;
        // Multiple evaluations may observe this same immutable product.
        // Never overwrite an earlier row with a different binding.
        const auto i=out->rows.Index(child.matrix);
        if (i!=Table::limit) {
            out->bound[i]=false;
            if (out->ordinal[i]!=ordinal || out->rows.keys[i]!=child || out->playback[i]!=playback ||
                std::memcmp(out->rows.values[i].current,world,48)) return false;
            out->staged_by[i]=e->serial;
            return true;
        }
        const auto* value=out->rows.Write(child,world,prior,next_id);
        if (!value) return false;
        const auto index=value-out->rows.values;
        auto& id=out->rows.values[index].id;
        id=(id&~clip_tag)|prepared_tag|(playback.clip ? clip_tag : 0);
        out->playback[index]=playback;
        out->ordinal[index]=ordinal;
        out->staged_by[index]=e->serial;
        out->bound[index]=false;
        return true;
    }
    void Bind(const float* child,const void* parent,int bone,const float* computed,unsigned ordinal=~0u) const noexcept {
        if (!frame || frame!=rendering || !frame->Current()) return;
        auto k=Key::Read(child,parent);
        if (!root || !computed) { Revoke(k.matrix); return; }
        if (k.parent_birth!=key.birth || reinterpret_cast<std::uintptr_t>(parent)+0x38!=reinterpret_cast<std::uintptr_t>(rows)) {
            Revoke(k.matrix);
            return;
        }
        k.root=root;
        k.bone=bone;
        bool conflict=false;
        if (auto* product=journal->prepared) {
            const auto i=product->rows.Index(k.matrix);
            if (i!=Table::limit) {
                conflict=product->staged_by[i]==serial;
                product->bound[i]=false;
                if (product->staged_by[i]==serial && product->rows.keys[i]==k &&
                    product->ordinal[i]==ordinal &&
                    !std::memcmp(product->rows.values[i].current,computed,48)) {
                    product->bound[i]=true;
                    ++frame->children;
                    return;
                }
            }
        }
        // Child rows are world-space. A parent cut also cuts children,
        // even with an unchanged parent identity and attachment bone.
        auto& j=*journal;
        const auto* prior=continuous ? j.Previous(k,ordinal,source_clip) : nullptr;
        // A second evaluation can replace a paired row in the same tick.
        // Revoke its old endpoint when the new clip has no matching history.
        if (const auto* v=j.evaluated->Write(k,computed,prior,next_id,false,!prior)) {
            const auto i=v-j.evaluated->values;
            const unsigned bank=j.evaluated==j.late+1;
            j.late_slot[bank][i]=conflict ? Journal::invalid_slot : ordinal;
            j.late_playback[bank][i]=source_clip;
            j.evaluated->values[i].id&=~(prepared_tag|clip_tag);
        }
        ++frame->children;
    }
};
}
