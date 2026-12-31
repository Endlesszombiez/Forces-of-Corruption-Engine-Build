#pragma once
#include "cull_dispatch.hpp"
#include "box_batch.hpp"
#include "frustum_range.hpp"
#include "frame_tape.hpp"
#include "tick_assets.hpp"
#include "shadow_fit.hpp"
#include <cstdio>
#include <optional>
#include "game/threading/snapshot_work.hpp"
#include "frustum_walk.hpp"

namespace engine::graphics::visibility {
// Dense preorder indices, in the original traversal order including hidden
// subtrees. Only arena-owned arrays and values cross the publication fence.
struct Tree {
    static constexpr unsigned limit=Cull_Dispatch::limit;
    struct Node {
        float bounds[6];
        unsigned first,count,after,children;
    };
    // Keep immutable topology separate from the per-view decisions.
    struct Mark {
        unsigned char input,output,state;
        bool stable;
    };
    struct Box { float values[6]; };
    Camera_Frustum view;
    Plane_Range range;
    Node* nodes;
    Mark* marks;
    Box* boxes;
    unsigned* visible;
    unsigned* order;
    unsigned size,count,accepted;

    template<class Arena>
    bool Copy(Arena& tape,const Cull_Query_Node* root,unsigned entries,const void* planes,
              Cull_Query_Entry** directory=nullptr) noexcept {
        if (!root || !planes || entries>limit) return false;
        std::memcpy(&view,planes,sizeof view);
        // A tree can retain empty leaves after removals. Count the actual
        // topology instead of inferring its size from the object count.
        unsigned n=0;
        auto measure=[&](auto&& visit,const Cull_Query_Node* p,unsigned depth)->bool {
            if (depth>17 || ++n>limit) return false;
            return (!p->Left || visit(visit,p->Left,depth+1)) &&
                   (!p->Right || visit(visit,p->Right,depth+1));
        };
        if (!measure(measure,root,0)) return false;
        nodes=tape.template Optional<Node>(n);
        marks=tape.template Optional<Mark>(n);
        boxes=entries ? tape.template Optional<Box>(entries) : nullptr;
        visible=entries ? tape.template Optional<unsigned>(entries) : nullptr;
        order=directory && entries ? tape.template Optional<unsigned>(entries) : nullptr;
        if (!nodes || !marks || (entries && (!boxes || !visible || (directory && !order)))) return false;
        size=count=accepted=0;
        auto capture=[&](auto&& visit,const Cull_Query_Node* p)->bool {
            const auto length=p->Entries.size();
            if (length>entries-count || size==n) return false;
            auto& node=nodes[size++];
            node.first=count;
            node.count=static_cast<unsigned>(length);
            node.children=unsigned(!!p->Left)+2*unsigned(!!p->Right);
            std::memcpy(node.bounds,p->Bounds,sizeof node.bounds);
            for (auto** e=p->Entries.First;e!=p->Entries.Last;++e) {
                if (directory) directory[count]=*e;
                std::memcpy(boxes[count++].values,(*e)->Bounds,sizeof(Box));
            }
            if (p->Left && !visit(visit,p->Left)) return false;
            if (p->Right && !visit(visit,p->Right)) return false;
            node.after=size;
            return true;
        };
        return capture(capture,root) && count==entries && size==n;
    }
    // Snapshot consumer only. Skip rejected subtrees in O(1), keep the
    // ancestor plane mask and the native fully-contained shortcut.
    void Classify(bool moving=false) noexcept {
        accepted=0;
        range.valid=false;
        if (moving) range.Set(view);
        // A newly exposed descendant must never inherit a decision from
        // another eye or a previous use of this worker slot.
        std::memset(marks,0,sizeof(*marks)*size);
        if (count) std::memset(visible,0,sizeof(*visible)*count);
        auto visit=[&](auto&& recurse,unsigned index,unsigned mask)->unsigned {
            const auto& node=nodes[index];
            if (!node.count && !node.children) return node.after;
            auto& mark=marks[index];
            mark.input=static_cast<unsigned char>(mask);
            const auto state=Test_Frustum_Box(&view,node.bounds,&mask);
            mark.state=static_cast<unsigned char>(state);
            mark.output=static_cast<unsigned char>(mask);
            mark.stable=moving && range.Stable(node.bounds,mark.input,mask,state,true);
            if (state==1) return node.after;
            // Cached planes can yield partial even when every bit is
            // set. An exact view then has no tests left in this subtree.
            // Preorder packs its entries into one consecutive range.
            if (state==2 || (!moving && mask==0x3f)) {
                const unsigned end=node.after<size ? nodes[node.after].first : count;
                for (unsigned i=node.first;i<end;++i) visible[i]=1;
                if (order) for (unsigned i=node.first;i<end;++i) order[accepted+i-node.first]=i;
                accepted+=end-node.first;
                return node.after;
            }
            for (unsigned i=node.first;i<node.first+node.count;++i) {
                auto local=mask;
                visible[i]=Test_Frustum_Box(&view,boxes[i].values,&local)!=1;
                if (order && visible[i]) order[accepted]=i;
                accepted+=visible[i];
                if (moving && range.Stable(boxes[i].values,mask,local,visible[i] ? 8u : 1u,false))
                    visible[i]|=2;
            }
            unsigned next=index+1;
            while (next<node.after) next=recurse(recurse,next,mask);
            return next;
        };
        visit(visit,0,0);
    }

    // Rebind numeric ordinals on ACT only. Check exact topology and bounds
    // before accepting a selection. A callback can move an entry between the
    // static and dynamic passes. Each call validates its own tree afresh.
    bool Resolve(const Cull_Query_Owner& owner,const void* planes,Cull_Query_Entry** selected) const noexcept {
        if (!owner.Root || !planes || !nodes || !size || accepted>count ||
            std::memcmp(view.Planes,static_cast<const std::byte*>(planes)+offsetof(Camera_Frustum,Planes),
                        sizeof view.Planes)) return false;
        unsigned next=0,found=0;
        auto match=[&](auto&& visit,const Cull_Query_Node* p)->bool {
            if (next>=size) return false;
            const auto& node=nodes[next++];
            if (node.children!=unsigned(!!p->Left)+2*unsigned(!!p->Right) ||
                node.count!=p->Entries.size() || std::memcmp(node.bounds,p->Bounds,sizeof node.bounds)) return false;
            for (unsigned i=0;i<node.count;++i) {
                const auto j=node.first+i;
                auto* entry=p->Entries.First[i];
                if (std::memcmp(boxes[j].values,entry->Bounds,sizeof(Box))) return false;
                if (visible[j]&1) selected[found++]=entry;
            }
            return (!p->Left || visit(visit,p->Left)) && (!p->Right || visit(visit,p->Right));
        };
        return match(match,owner.Root) && next==size && found==accepted;
    }

    struct Selection { unsigned count=0,reused=0,updated=0,branches=0; bool moved=false; };
    // Traverse the sealed preorder copy only. Ordinals are in Visit_Frustum
    // order, before the owner's reverse callback dispatch. Ignore scratch on failure.
    bool Requested(const void* planes,unsigned* ordinals,unsigned capacity,Selection& out) const noexcept {
        out={};
        if (!planes || !ordinals || !nodes || !marks || !size || size>limit || count>limit || accepted>count ||
            (count && (!boxes || !visible)) || nodes[0].after!=size) return false;
        float requested[6][4];
        std::memcpy(requested,static_cast<const std::byte*>(planes)+offsetof(Camera_Frustum,Planes),sizeof requested);
        for (const auto& plane:requested) for (float x:plane) if (!std::isfinite(x)) return false;
        Selection result{};
        result.moved=std::memcmp(view.Planes,requested,sizeof requested)!=0;
        const bool certified=!result.moved || range.Contains(planes);
        const auto valid=[](const float* bounds) {
            for (unsigned i=0;i<3;++i)
                if (!std::isfinite(bounds[i]) || !std::isfinite(bounds[i+3]) || bounds[i+3]<0) return false;
            return true;
        };
        auto walk=[&](auto&& visit,unsigned index,unsigned end,unsigned mask,bool inside,unsigned depth)->bool {
            if (index>=end || depth>17) return false;
            const auto& node=nodes[index];
            const auto& mark=marks[index];
            if (node.after<=index || node.after>end || node.children>3 ||
                node.first>count || node.count>count-node.first) return false;
            if (!node.count && !node.children) return node.after==index+1;
            if (!valid(node.bounds)) return false;
            unsigned state=2;
            if (!inside) {
                // Hidden descendants and inherited-inside nodes have state zero.
                // Their mask and stability fields may never have been written.
                if (certified && mark.state && mark.input==mask && (!result.moved || mark.stable)) {
                    state=mark.state;
                    mask=mark.output;
                    ++result.branches;
                } else {
                    state=Test_Frustum_Box(planes,node.bounds,&mask);
                    ++result.updated;
                }
            }
            if (state==1) return true;
            for (unsigned j=node.first;j<node.first+node.count;++j) {
                if (!valid(boxes[j].values)) return false;
                if (state!=2) {
                    if (certified && mark.state==8 && mark.output==mask && (!result.moved || (visible[j]&2))) {
                        ++result.reused;
                        if (!(visible[j]&1)) continue;
                    } else {
                        auto local=mask;
                        ++result.updated;
                        if (Test_Frustum_Box(planes,boxes[j].values,&local)==1) continue;
                    }
                }
                if (result.count>=capacity || result.count>=count) return false;
                ordinals[result.count++]=j;
            }
            unsigned child=index+1;
            for (unsigned bit=1;bit<=2;bit<<=1) if (node.children&bit) {
                if (!visit(visit,child,node.after,mask,state==2,depth+1)) return false;
                child=nodes[child].after;
            }
            return child==node.after;
        };
        if (!walk(walk,0,size,0,false,0)) return false;
        out=result;
        return true;
    }
    // A lazy pose refresh often changes just a few boxes after publication.
    // Reuse decisions only with matching masks, identical bounds and
    // exact or certified planes. A changed node may expose a subtree the worker never visited.
    // Never read an entry result unless its parent was actually partial.
    bool Select(const Cull_Query_Owner& owner,const void* planes,Cull_Query_Entry** selected,
                Selection& out) const noexcept {
        if (!owner.Root || !nodes || !marks || !size || !planes) return false;
        out={};
        out.moved=std::memcmp(view.Planes,static_cast<const std::byte*>(planes)+offsetof(Camera_Frustum,Planes),
                              sizeof view.Planes)!=0;
        if (out.moved && !range.Contains(planes)) return false;
        auto walk=[&](auto&& visit,const Cull_Query_Node* p,unsigned index,unsigned mask,bool inside)->bool {
            if (index>=size) return false;
            const auto& node=nodes[index];
            const auto& mark=marks[index];
            if (node.children!=unsigned(!!p->Left)+2*unsigned(!!p->Right)) return false;
            const auto length=p->Entries.size();
            if (length>limit) return false;
            if (!length && !node.children) return true;
            unsigned state=2;
            if (!inside) {
                if (mark.state && (!out.moved || mark.stable) && mark.input==mask && !std::memcmp(node.bounds,p->Bounds,sizeof node.bounds)) {
                    mask=mark.output;
                    state=mark.state;
                    ++out.branches;
                } else {
                    state=Test_Frustum_Box(planes,p->Bounds,&mask);
                    ++out.updated;
                }
            }
            if (state==1) return true;
            for (unsigned i=0;i<length;++i) {
                auto* entry=p->Entries.First[i];
                const auto j=node.first+i;
                if (state!=2) {
                    if (i<node.count && mark.state==8 && mark.output==mask && (!out.moved || (visible[j]&2)) &&
                        !std::memcmp(boxes[j].values,entry->Bounds,sizeof(Box))) {
                        ++out.reused;
                        if (!(visible[j]&1)) continue;
                    } else {
                        auto local=mask;
                        ++out.updated;
                        if (Test_Frustum_Box(planes,entry->Bounds,&local)==1) continue;
                    }
                }
                if (out.count==count) return false;
                selected[out.count++]=entry;
            }
            unsigned child=index+1;
            if (p->Left) {
                if (!visit(visit,p->Left,child,mask,state==2)) return false;
                child=nodes[child].after;
            }
            return !p->Right || visit(visit,p->Right,child,mask,state==2);
        };
        return walk(walk,owner.Root,0,0,false);
    }
};
// ACT side only. Never store this directory in a visibility job.
struct Directory {
    const Cull_Query_Owner* owner;
    const Cull_Query_Node* root;
    Cull_Query_Entry* entries[Tree::limit];
    Cull_Query_Entry** Begin(const Cull_Query_Owner& source) noexcept {
        owner=&source;
        root=source.Root;
        return entries;
    }
    bool Bind(const Tree& tree,const Cull_Query_Owner& source,Cull_Query_Entry** out,
              const unsigned* order,unsigned count) const noexcept {
        if (&source!=owner || root!=source.Root || tree.count>Tree::limit || count>tree.count ||
            (count && (!order || !out))) return false;
        for (unsigned i=0;i<count;++i) {
            const auto index=order[i];
            if (index>=tree.count || (i && index<=order[i-1]) || !entries[index]) return false;
            out[i]=entries[index];
        }
        return true;
    }
    bool Resolve(const Tree& tree,const Cull_Query_Owner& source,Cull_Query_Entry** out) const noexcept {
        return Bind(tree,source,out,tree.order,tree.accepted);
    }
};
// ACT retains identities only until the captured tree has been numbered.
// A changed tree cannot certify the order of an earlier callback list.
struct Observed_Order {
    inline static thread_local std::unique_ptr<Cull_Query_Entry*[]> spare[2];
    std::unique_ptr<Cull_Query_Entry*[]> entries;
    const Cull_Query_Owner* owner=nullptr;
    unsigned count=0;
    std::uint64_t mutation=0;
    void Read(const Cull_Query_Owner& tree,Cull_Query_Entry** list,unsigned n) noexcept {
        owner=nullptr;
        if (n>Tree::limit || (n && !list)) return;
        if (n && !entries) {
            entries=std::move(spare[0] ? spare[0] : spare[1]);
            if (!entries) entries.reset(new(std::nothrow) Cull_Query_Entry*[Tree::limit]);
            if (!entries) return;
        }
        if (n) std::memcpy(entries.get(),list,n*sizeof(*list));
        owner=&tree;
        count=n;
        mutation=Cull_Mutation;
    }
    ~Observed_Order() { for (auto& buffer:spare) if (!buffer) { buffer=std::move(entries); break; } }
};
struct Source_Order {
    unsigned* indices=nullptr;
    unsigned count=0;
    bool known=false;
    void Seal(frames::Tape& tape,const Tree& tree,const Directory& directory,const Observed_Order& observed) noexcept {
        known=false;
        if (!observed.owner || observed.owner!=directory.owner || observed.mutation!=Cull_Mutation ||
            observed.count>tree.count) return;
        count=observed.count;
        indices=count ? tape.Optional<unsigned>(count) : nullptr;
        if (count && !indices) return;
        unsigned j=0;
        for (unsigned i=0;i<count;++i) {
            while (j<tree.count && directory.entries[j]!=observed.entries[i]) ++j;
            if (j==tree.count) return;
            indices[i]=j++;
        }
        known=true;
    }
    bool Same(const unsigned* order,unsigned n) const noexcept {
        return known && count==n && (!n || (order && !std::memcmp(indices,order,n*sizeof(unsigned))));
    }
};
// At most the immediately preceding first view can supply callbacks.
// Never place these live rebinding tables in the graphics tape.
struct Previous_View {
    std::unique_ptr<Directory[]> local;
    std::unique_ptr<unsigned[]> requested;
    const frames::Tape* source=nullptr;
    const void* layer=nullptr;
    unsigned long long serial=0,generation=0,epoch=0,membership=0,mutation=0;
    unsigned frame=0,birth=0;
    bool Matches(const frames::Tape& from,const void* scene,unsigned long long value,
                 unsigned long long revision,unsigned created) const noexcept {
        return local && source==&from && serial==from.serial && generation==from.generation &&
               frame==from.frame && layer==scene && epoch==value && membership==revision &&
               birth==created && mutation==Cull_Mutation;
    }
};
inline thread_local Previous_View previous;
struct Snapshot {
    Tree trees[2];
    Source_Order observed[2]{};
    unsigned thread,execution_controls;
    long long start,end;
    void Prepare(bool moving=false) noexcept {
        thread=GetCurrentThreadId();
        execution_controls=_mm_getcsr();
        start=frames::Stamp();
        for (auto& tree:trees) tree.Classify(moving);
        end=frames::Stamp();
    }
    static bool Publish(frames::Tape& tape,const Cull_Query_Owner* a,unsigned n,
                        const Cull_Query_Owner* b,unsigned m,const Camera_Geometry& camera,
                        const void* layer=nullptr,unsigned long long epoch=0,
                        unsigned long long revision=0,unsigned birth=0,
                        const Observed_Order* observed=nullptr) noexcept {
        previous.source=nullptr;
        if (!a || !b || tape.visibility || tape.view_source || tape.source ||
            !tape.world.through || tape.offer || tape.rejected) return false;
        if (layer && !previous.local) previous.local.reset(new(std::nothrow) Directory[2]);
        auto* local=layer ? previous.local.get() : nullptr;
        const auto saved=tape.optional_used;
        auto* data=tape.Optional<Snapshot>();
        // Outside the reusable command range. A later identical-camera
        // resample must never write the first display's visibility results.
        if (!data || !data->trees[0].Copy(tape,a->Root,n,camera.Frustum,local ? local[0].Begin(*a) : nullptr) ||
            !data->trees[1].Copy(tape,b->Root,m,camera.FullFrustum,local ? local[1].Begin(*b) : nullptr) ||
            !tape.Primary("ClassifyNextView",[data](IDirect3DDevice9*) noexcept {
                data->Prepare(true);
                return S_OK;
            })) {
            tape.optional_used=saved;
            return false;
        }
        if (local) {
            if (observed) for (unsigned i=0;i<2;++i)
                data->observed[i].Seal(tape,data->trees[i],local[i],observed[i]);
            previous.source=&tape;
            previous.layer=layer;
            previous.serial=tape.serial;
            previous.generation=tape.generation;
            previous.epoch=epoch;
            previous.membership=revision;
            previous.mutation=Cull_Mutation;
            previous.frame=tape.frame;
            previous.birth=birth;
        }
        tape.visibility=data;
        return true;
    }
};

// Simulation publishes a separate CPU packet at the paid tick boundary.
// No device, producer keys, scene addresses or borrowed storage in the job.
struct Tick_Packet : Snapshot {
    // Both paid trees must fit even if each has retained empty branches.
    // Do not change the optional graphics tape budget for translated views.
    static constexpr unsigned capacity=2*Tree::limit*
        (sizeof(Tree::Node)+sizeof(Tree::Mark)+sizeof(Tree::Box)+2*sizeof(unsigned));
    // A shadow job can outlive its tick lease. Only the numeric arena is
    // pinned. Never recycle its bytes until the last reader has retired.
    std::shared_ptr<std::byte[]> data;
    unsigned used,controls;
    void Prepare() noexcept { Snapshot::Prepare(true); }
    template<class T> T* Optional(unsigned count) noexcept {
        static_assert(std::is_trivial_v<T> && alignof(T)<=4 && sizeof(T)%4==0);
        if (!count || count>(capacity-used)/sizeof(T)) return nullptr;
        auto* result=::new(data.get()+used) T[count];
        used+=unsigned(sizeof(T))*count;
        return result;
    }
    bool Open(const Cull_Query_Owner& a,unsigned n,const Cull_Query_Owner& b,unsigned m,
              const Camera_Geometry& camera,Directory* local) noexcept {
        if (data.use_count()!=1) {
            try { data=std::make_shared_for_overwrite<std::byte[]>(capacity); }
            catch (const std::bad_alloc&) { return false; }
        }
        used=0;
        controls=_mm_getcsr();
        return data && trees[0].Copy(*this,a.Root,n,camera.Frustum,local ? local[0].Begin(a) : nullptr) &&
                       trees[1].Copy(*this,b.Root,m,camera.FullFrustum,local ? local[1].Begin(b) : nullptr);
    }
};
// One intermediate camera can request both callback orders from the last
// completed graphics packet. No directory, live camera or device on this job.
// Only ACT releases the arena, after acquiring the completion flag or
// recycling the slot. Late requests can outlive Clear without racing it.
struct View_Request {
    mutable std::shared_ptr<const Snapshot> snapshot;
    Camera_Geometry camera;
    unsigned long long source,serial,generation;
    unsigned frame,thread,controls;
    long long queued,start,end;
    struct List {
        unsigned order[Tree::limit];
        Tree::Selection stats;
        bool valid;
    } lists[2];
    void Prepare() noexcept {
        start=frames::Stamp();
        thread=GetCurrentThreadId();
        controls=_mm_getcsr();
        for (unsigned i=0;i<2;++i) {
            auto& list=lists[i];
            list.valid=snapshot && snapshot->trees[i].Requested(
                i ? camera.FullFrustum : camera.Frustum,list.order,Tree::limit,list.stats);
        }
        end=frames::Stamp();
    }
    const List* Match(const frames::Tape& from,const frames::Tape& to,unsigned index,
                      const void* planes) const noexcept {
        if (index>=2 || !planes || !lists[index].valid || !end ||
            source!=from.serial || serial!=to.serial || source+1!=serial ||
            generation!=to.generation || generation!=from.generation ||
            frame!=to.frame || frame!=from.frame || !thread || thread==GetCurrentThreadId() ||
            ((controls^_mm_getcsr())&~63u)) return nullptr;
        const auto* expected=index ? camera.FullFrustum : camera.Frustum;
        constexpr auto offset=offsetof(Camera_Frustum,Planes);
        return std::memcmp(expected+offset,static_cast<const std::byte*>(planes)+offset,
                           sizeof(Camera_Frustum::Planes)) ? nullptr : lists+index;
    }
};
struct View_Queue {
    using Queue=jobs::Snapshot_Queue<View_Request,2>;
    Queue queue;
    std::optional<Queue::Lease> lease;
    const View_Request* Poll() const noexcept {
        const auto* done=lease ? lease->Poll() : nullptr;
        if (done) done->snapshot.reset();
        return done;
    }
    void Reset() noexcept {
        lease.reset();
        queue.Reset();
    }
    bool Start(const frames::Tape& from,const frames::Tape& to,const Camera_Geometry& camera) noexcept {
        lease.reset();
        if (!from.visibility || from.serial+1!=to.serial || from.frame!=to.frame ||
            from.generation!=to.generation || from.device!=to.device || from.result.errors ||
            ((from.controls^_mm_getcsr())&~63u)) return false;
        auto* job=lease.emplace().Acquire(queue);
        if (!job) { lease.reset(); return false; }
        job->snapshot=std::static_pointer_cast<const Snapshot>(from.Pin_Visibility());
        job->camera=camera;
        job->source=from.serial;
        job->serial=to.serial;
        job->generation=to.generation;
        job->frame=to.frame;
        job->queued=frames::Stamp();
        if (job->snapshot && lease->Submit()) return true;
        job->snapshot.reset();
        lease.reset();
        return false;
    }
};
inline thread_local View_Queue requests;

// The first display of a tick has no previous graphics range to borrow.
// Share the sealed simulation boxes and topology. Each worker builds its
// own masks, node states and ordinal lists for the actual light frusta.
// Revalidate changed branches independently before either callback chain.
struct Tick_Shadow {
    mutable std::shared_ptr<const std::byte[]> storage;
    unsigned long long sequence=0;
    Tree trees[2]{};
    struct Scratch {
        Tree::Mark marks[Tree::limit];
        unsigned visible[Tree::limit],order[Tree::limit];
    };
    std::unique_ptr<Scratch[]> scratch;

    bool Pin(const Tick_Packet& packet,unsigned long long id) noexcept {
        if (!id || !packet.data || !packet.end || !packet.thread || packet.thread==GetCurrentThreadId() ||
            ((packet.execution_controls^_mm_getcsr())&~63u)) return false;
        if (!scratch) scratch.reset(new(std::nothrow) Scratch[2]);
        if (!scratch) return false;
        for (unsigned i=0;i<2;++i) {
            const auto& t=packet.trees[i];
            if (!t.nodes || !t.size || t.size>Tree::limit || t.count>Tree::limit || (t.count && !t.boxes))
                return false;
            trees[i]=t;
        }
        storage=packet.data;
        sequence=id;
        return true;
    }
    void Prepare(const Camera_Geometry& camera,bool moving=true) noexcept {
        for (unsigned i=0;i<2;++i) {
            auto& t=trees[i];
            auto& buffers=scratch[i];
            t.marks=buffers.marks;
            t.visible=buffers.visible;
            t.order=buffers.order;
            std::memcpy(&t.view,i ? camera.FullFrustum : camera.Frustum,sizeof t.view);
            t.Classify(moving);
        }
    }
};
struct Shadow_Request {
    Tick_Shadow tick;
    Shadow_Fit fit;
    View_Request view;
    long long started;
    bool closed=false;
    void Prepare() noexcept {
        started=frames::Stamp();
        fit.Prepare();
        view.camera=fit.output;
        if (!tick.sequence) view.Prepare();
        else {
            view.start=frames::Stamp();
            view.thread=GetCurrentThreadId();
            view.controls=_mm_getcsr();
            // A closed task batch targets one exact view. There is no
            // translation envelope to compute or reuse on a missed fit.
            if (fit.fits) tick.Prepare(view.camera,!closed);
            view.end=frames::Stamp();
        }
    }
};
using Shadow_Queue=jobs::Snapshot_Queue<Shadow_Request,2>;
inline thread_local std::unique_ptr<Shadow_Queue> shadows;

struct Publication {
    frames::Paid_Assets assets,prior_assets;
    frames::Sky_Assets sky,prior_sky;
    using Queue=jobs::Snapshot_Queue<Tick_Packet,2>;
    Queue queue;
    std::optional<Queue::Lease> lease;
    std::uintptr_t layer=0;
    unsigned long long epoch=0,sequence=0;
    unsigned sync=0,birth=0;
    unsigned long long membership=0;
    bool verify=false;
    // The worker receives only indices. This separate ACT lookup expires
    // on any topology, bounds, relocation or membership mutation.
    std::unique_ptr<Directory[]> local;
    std::uint64_t mutation=0;

    // No pointer directory survives a drain. Only the next fresh endpoint
    // may reuse numeric classifications from this exact paid publication.
    // The live traversal is validated independently for each tree.
    struct Drain {
        unsigned long long serial=0,revision=0,generation=0;
        std::uintptr_t device=0;
    } drain;
    bool After_Drain(const void* scene,unsigned long long generation,unsigned created,
                     unsigned long long original,unsigned long long prior,
                     unsigned long long revision,unsigned removed,const frames::Tape& from) noexcept {
        if (!removed || revision<=prior || revision-prior!=removed || !lease ||
            original!=sequence || membership!=prior || !Owns(scene,generation,from.frame,created) ||
            !from.serial || from.serial+1==0 || from.rejected || from.source || from.view_source ||
            from.offer || !from.world.through || drain.serial) return false;
        drain={from.serial+1,revision,from.generation,reinterpret_cast<std::uintptr_t>(from.device)};
        return true;
    }
    bool Matches_Drain(const frames::Tape& to,unsigned long long revision) const noexcept {
        if (!drain.serial || to.serial!=drain.serial || to.generation!=drain.generation ||
            reinterpret_cast<std::uintptr_t>(to.device)!=drain.device || to.offer || to.world.before || to.source || to.view_source ||
            revision!=drain.revision || to.frame!=sync) return false;
        return true;
    }
    bool Consume_Drain(const frames::Tape& to,unsigned long long revision) noexcept {
        if (!Matches_Drain(to,revision)) return false;
        drain={};
        return true;
    }

    // Detach the preceding page before authoritative mutation. It can
    // never attach directly after this point. Reset and failed ticks drop
    // even this private reference, regardless of display leases.
    void Advance() noexcept {
        auto prior=std::move(assets);
        auto background=std::move(sky);
        Invalidate();
        prior_assets=std::move(prior);
        prior_sky=std::move(background);
    }
    void Drop_Priors() noexcept {
        prior_assets={};
        prior_sky={};
    }
    void Invalidate() noexcept {
        Drop_Priors();
        sky={};
        assets={};
        drain={};
        ++sequence;
        layer=0;
        lease.reset();
    }
    void Reset() noexcept {
        Invalidate();
        queue.Reset();
        local.reset();
        requests.Reset();
        if (shadows) shadows->Reset();
        previous={};
    }
    bool Publish(const void* scene,unsigned long long generation,unsigned frame,
                 const Cull_Query_Owner& a,unsigned n,const Cull_Query_Owner& b,unsigned m,
                 const Camera_Geometry& camera,unsigned long long revision=0,unsigned created=0) noexcept {
        // The paid scene identity is a separate ACT product. A failed
        // visibility reservation still permits fresh mesh extraction, but
        // cannot supply a directory or any worker classification.
        Invalidate();
        layer=reinterpret_cast<std::uintptr_t>(scene);
        epoch=generation;
        sync=frame;
        membership=revision;
        birth=created;
        if (!local) local.reset(new(std::nothrow) Directory[2]);
        mutation=Cull_Mutation;
        auto* packet=lease.emplace().Acquire(queue);
        const char* error=!packet ? "busy" : !packet->Open(a,n,b,m,camera,local.get()) ? "capacity" :
                          !lease->Submit() ? "submit" : nullptr;
        if (error) {
            lease.reset();
            std::fprintf(stderr,"Fork cull unavailable sync=%u reason=%s\n",frame,error);
            return false;
        }
        return true;
    }
    bool Same_Tick(const void* scene,unsigned long long generation,unsigned frame) const noexcept {
        return layer && layer==reinterpret_cast<std::uintptr_t>(scene) &&
               epoch==generation && sync==frame;
    }
    bool Owns(const void* scene,unsigned long long generation,unsigned frame,unsigned created) const noexcept {
        return Same_Tick(scene,generation,frame) && birth==created;
    }
    bool Matches(const void* scene,unsigned long long generation,unsigned frame) const noexcept {
        return lease && Same_Tick(scene,generation,frame);
    }
};
inline thread_local Publication ticks;

struct Collection;
inline thread_local Collection* current=nullptr;
struct Suspend {
    Collection* outer=current;
    Suspend() noexcept { current=nullptr; }
    ~Suspend() { current=outer; }
};
struct Collection {
    Collection* outer=current;
    const void* scene;
    const void* context;
    const void* owners[2];
    const frames::Tape* destination;
    unsigned visited=0;
    unsigned long long publication=0;
    unsigned long long epoch,revision;
    unsigned birth;
    bool tick=false,after_drain=false;
    unsigned rebound=0;
    bool Rebound(const frames::Tape& to,unsigned long long sequence) const noexcept {
        return after_drain && tick && destination==&to && publication==sequence &&
            sequence==ticks.sequence && rebound==3 && !sun && !shadow;
    }
    // Synchronous ACT stack only. Neither the callback nor its context
    // is part of a visibility packet or a graphics command.
    struct Prefix {
        void* owner=nullptr;
        void (*submit)(void*,unsigned)=nullptr;
        template<class F> void Attach(F& f) noexcept {
            owner=&f;
            submit=[](void* p,unsigned left) { (*static_cast<F*>(p))(left); };
        }
    } prefix;
    Observed_Order* source_order=nullptr;
    const View_Request* shadow=nullptr;
    const Shadow_Request* sun=nullptr;
    Collection(const void* layer,const void* ctx,const void* fixed,const void* dynamic,
               const frames::Tape* tape,unsigned long long generation=0,
               unsigned long long revision=0,unsigned created=0) noexcept
        : scene(layer),context(ctx),owners{fixed,dynamic},destination(tape),epoch(generation),revision(revision),birth(created) {
        current=nullptr;
        if (!tape || tape!=frames::capturing || !fixed || !dynamic) return;
        if (tape->view_open && tape->view_source) current=this;
        else if (!tape->source && !tape->view_source && ticks.Matches(scene,generation,tape->frame) &&
                 ticks.birth==created && (ticks.membership==revision || ticks.Consume_Drain(*tape,revision))) {
            after_drain=ticks.membership!=revision;
            tick=true;
            publication=ticks.sequence;
            current=this;
        } else if (!tape->source && !tape->view_source) {
            const auto* why=!ticks.lease ? "no_publication" :
                !ticks.Matches(scene,generation,tape->frame) ? "identity" :
                ticks.birth!=created ? "birth" : "membership";
            std::fprintf(stderr,"Fork collection miss serial=%llu reason=%s\n",tape->serial,why);
        }
    }
    Collection(const Collection&)=delete;
    ~Collection() { current=outer; }

    bool Bind(const void* layer,const void* ctx,const void* planes,Cull_Query_Owner& owner,Cull_Dispatch& callbacks) noexcept {
        if (visited>=2 || &owner!=owners[visited] || layer!=scene || context!=ctx ||
            destination!=frames::capturing || (!tick && !destination->view_open)) return false;
        const auto index=visited++;
        const auto miss=[&](const char* why){
            std::fprintf(stderr,"Fork %s miss serial=%llu tree=%u reason=%s\n",
                         sun ? "sun" : shadow ? "shadow" : "visibility",destination->serial,index,why);
            return false;
        };
        const Snapshot* packet=nullptr;
        const auto* from=destination->view_source;
        if (tick) {
            if (destination->source || destination->view_source || publication!=ticks.sequence ||
                !ticks.lease) return miss("expired");
            const auto* ready=ticks.lease->Poll();
            if (!ready) return miss("late");
            if ((ready->controls^_mm_getcsr())&~63u) return miss("controls");
            if (sun && sun->tick.storage.get()!=ready->data.get()) return miss("sun_storage");
            packet=ready;
        } else {
            if (!from || !from->visibility) return miss("missing");
            packet=static_cast<const Snapshot*>(from->visibility);
            if (from->serial+1!=destination->serial || from->frame!=destination->frame ||
                from->generation!=destination->generation || from->device!=destination->device ||
                ((from->controls^_mm_getcsr())&~63u) || packet->thread!=from->result.thread) return miss("generation");
        }
        if (packet->thread==GetCurrentThreadId() || !packet->end) return miss("worker");
        if ((packet->execution_controls^_mm_getcsr())&~63u) return miss("worker_controls");
        if (sun && (!tick || after_drain || publication!=sun->tick.sequence || !sun->tick.storage ||
            !sun->fit.fits || sun->view.serial!=destination->serial || sun->view.frame!=destination->frame ||
            sun->view.generation!=destination->generation || !sun->view.end || !sun->view.thread ||
            sun->view.thread==GetCurrentThreadId() ||
            ((sun->view.controls^_mm_getcsr())&~63u))) return miss("sun_generation");
        const auto& tree=sun ? sun->tick.trees[index] : packet->trees[index];
        auto** selected=callbacks.Reserve(tree.count);
        if (!selected) return miss("dispatch_capacity");
        if (!planes) return miss("planes");
        const bool exact=!std::memcmp(tree.view.Planes,static_cast<const std::byte*>(planes)+offsetof(Camera_Frustum,Planes),
                                      sizeof tree.view.Planes);
        // A changed final box always uses the exact live fit. Only the
        // classifications proven stable across its actual planes can
        // survive. Select recomputes all remaining decisions in live order.
        if (tick && !exact && ((sun && !ticks.verify) || !tree.range.Contains(planes))) return miss("planes");
        Tree::Selection selected_stats{};
        const auto* directory=tick ? (!after_drain && ticks.mutation==Cull_Mutation ? ticks.local.get() : nullptr) :
            (previous.Matches(*from,scene,epoch,revision,birth) ? previous.local.get() : nullptr);
        const bool direct=!shadow && directory && exact && directory[index].Resolve(tree,owner,selected);
        const unsigned* order=direct ? tree.order : nullptr;
        const View_Request* worker=nullptr;
        const char* fallback=nullptr;
        if (shadow) {
            if (tick || !directory) return miss("shadow_revision");
            const auto* list=shadow->Match(*from,*destination,index,planes);
            if (!list) return miss("shadow_planes");
            order=list->order;
            selected_stats=list->stats;
            if (!directory[index].Bind(tree,owner,selected,order,selected_stats.count))
                return miss("shadow_order");
        } else if (!tick && !exact) {
            // The endpoint was only a prediction. Evaluate the requested
            // planes against immutable numeric inputs before rebinding on ACT.
            if (!directory) return miss("view_revision");
            const auto* ready=requests.Poll();
            const auto* list=ready ? ready->Match(*from,*destination,index,planes) : nullptr;
            if (list) {
                worker=ready;
                order=list->order;
                selected_stats=list->stats;
            } else {
                fallback=!requests.lease ? "absent" : !ready ? "late" : "changed";
                if (!previous.requested) previous.requested.reset(new(std::nothrow) unsigned[Tree::limit]);
                if (!previous.requested) return miss("order_capacity");
                if (!tree.Requested(planes,previous.requested.get(),Tree::limit,selected_stats))
                    return miss("view_planes");
                order=previous.requested.get();
            }
            if (!directory[index].Bind(tree,owner,selected,order,selected_stats.count))
                return miss("view_order");
        } else if (direct) {
            selected_stats.count=tree.accepted;
            selected_stats.reused=tree.accepted;
        } else if (tick) {
            if (!tree.Select(owner,planes,selected,selected_stats)) return miss("topology");
            if (!selected_stats.reused && !selected_stats.branches) return miss("all_changed");
        } else {
            if (!tree.Resolve(owner,planes,selected)) return miss("changed");
            selected_stats.count=tree.accepted;
        }
        const auto count=selected_stats.count;
        const bool check=ticks.verify || after_drain;
        if (check) {
            unsigned n=0;
            bool equal=true;
            Visit_Frustum(*owner.Root,planes,0,false,[&](Cull_Query_Entry* e) {
                if (n>=count || selected[n]!=e) equal=false;
                ++n;
            });
            if (!equal || n!=count) {
                std::fprintf(stderr,"Fork visibility mismatch serial=%llu tree=%u\n",destination->serial,index);
                return miss("mismatch");
            }
        }
        if (sun) {
            owner.Results=nullptr;
            callbacks.Seal(count,&owner);
            std::fprintf(stderr,"Fork sun order sequence=%llu serial=%llu tree=%u visible=%u thread=%u bound=%lld checked=%u reused=%u branches=%u updated=%u\n",
                         publication,destination->serial,index,count,sun->view.thread,frames::Stamp(),unsigned(check),
                         selected_stats.reused,selected_stats.branches,selected_stats.updated);
            return true;
        }
        if (shadow) {
            owner.Results=nullptr;
            callbacks.Seal(count,&owner);
            std::fprintf(stderr,"Fork shadow order source=%llu serial=%llu tree=%u visible=%u thread=%u bound=%lld checked=%u\n",
                         from->serial,destination->serial,index,count,shadow->thread,frames::Stamp(),unsigned(check));
            return true;
        }
        if (source_order && destination->offer && tick) source_order[index].Read(owner,selected,count);
        if (worker) std::fprintf(stderr,
            "Fork camera order source=%llu serial=%llu tree=%u visible=%u thread=%u queued=%lld start=%lld end=%lld bound=%lld checked=%u\n",
            from->serial,destination->serial,index,count,worker->thread,worker->queued,worker->start,worker->end,
            frames::Stamp(),unsigned(check));
        else if (fallback && frames::independent_registers) std::fprintf(stderr,
            "Fork camera fallback source=%llu serial=%llu tree=%u reason=%s\n",from->serial,destination->serial,index,fallback);
        if (!tick && (direct || order)) {
            const auto& original=packet->observed[index];
            std::fprintf(stderr,"Fork requested order source=%llu serial=%llu tree=%u exact=%u known=%u same=%u visible=%u checked=%u\n",
                         from->serial,destination->serial,index,unsigned(exact),unsigned(original.known),
                         unsigned(original.Same(order,count)),count,unsigned(check));
        }
        owner.Results=nullptr;
        callbacks.Seal(count,&owner);
        if (after_drain) rebound|=1u<<index;
        if (after_drain) std::fprintf(stderr,"Fork visibility rebound serial=%llu tree=%u visible=%u revision=%llu\n",
                                      destination->serial,index,count,revision);
        if (direct) std::fprintf(stderr,"Fork visibility order serial=%llu tree=%u visible=%u source=%llu\n",
                                 destination->serial,index,count,tick ? 0ull : from->serial);
        std::fprintf(stderr,"Fork visibility sync=%u source=%llu serial=%llu tree=%u entries=%u visible=%u worker=%u start=%lld end=%lld checked=%u reused=%u branches=%u updated=%u moved=%u endpoint=%u\n",
                     destination->frame,tick ? 0ull : from->serial,destination->serial,index,tree.count,count,
                     packet->thread,packet->start,packet->end,unsigned(check),
                     selected_stats.reused,selected_stats.branches,selected_stats.updated,unsigned(selected_stats.moved),unsigned(tick && !destination->offer));
        return true;
    }
};
}
