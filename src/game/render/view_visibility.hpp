#pragma once
#include "cull_queries.hpp"
#include "frustum_test.hpp"
#include "frame_tape.hpp"
#include <cstdio>

namespace engine::graphics::visibility {
// Dense preorder indices, in the original traversal order including hidden
// subtrees. Only arena-owned arrays and values cross the publication fence.
struct Tree {
    static constexpr unsigned limit=8192;
    struct Node {
        float bounds[6];
        unsigned first,count,after,children;
    };
    struct Box { float values[6]; };
    Camera_Frustum view;
    Node* nodes;
    Box* boxes;
    unsigned* visible;
    unsigned size,count,accepted;

    bool Copy(frames::Tape& tape,const Cull_Query_Node* root,unsigned entries,const void* planes) noexcept {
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
        nodes=tape.Optional<Node>(n);
        boxes=entries ? tape.Optional<Box>(entries) : nullptr;
        visible=entries ? tape.Optional<unsigned>(entries) : nullptr;
        if (!nodes || (entries && (!boxes || !visible))) return false;
        size=count=accepted=0;
        auto capture=[&](auto&& visit,const Cull_Query_Node* p)->bool {
            const auto length=p->Entries.size();
            if (length>entries-count || size==n) return false;
            auto& node=nodes[size++];
            node.first=count;
            node.count=static_cast<unsigned>(length);
            node.children=unsigned(!!p->Left)+2*unsigned(!!p->Right);
            std::memcpy(node.bounds,p->Bounds,sizeof node.bounds);
            for (auto** e=p->Entries.First;e!=p->Entries.Last;++e)
                std::memcpy(boxes[count++].values,(*e)->Bounds,sizeof(Box));
            if (p->Left && !visit(visit,p->Left)) return false;
            if (p->Right && !visit(visit,p->Right)) return false;
            node.after=size;
            return true;
        };
        return capture(capture,root) && count==entries && size==n;
    }
    // Graphics worker only. Skip rejected subtrees in O(1), keep the
    // ancestor plane mask and the native fully-contained shortcut.
    void Classify() noexcept {
        accepted=0;
        auto visit=[&](auto&& recurse,unsigned index,unsigned mask,bool inside)->unsigned {
            const auto& node=nodes[index];
            if (!node.count && !node.children) return node.after;
            const auto state=inside ? 2u : Test_Frustum_Box(&view,node.bounds,&mask);
            if (state==1) return node.after;
            for (unsigned i=node.first;i<node.first+node.count;++i) {
                auto local=mask;
                if (state==2 || Test_Frustum_Box(&view,boxes[i].values,&local)!=1)
                    visible[accepted++]=i;
            }
            unsigned next=index+1;
            while (next<node.after) next=recurse(recurse,next,mask,state==2);
            return next;
        };
        visit(visit,0,0,false);
    }

    // Rebind numeric ordinals on ACT only. Check exact topology and bounds
    // before touching a link. A callback can move an entry between the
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
                if (found<accepted && visible[found]==j) selected[found++]=entry;
            }
            return (!p->Left || visit(visit,p->Left)) && (!p->Right || visit(visit,p->Right));
        };
        return match(match,owner.Root) && next==size && found==accepted;
    }
};
struct Snapshot {
    Tree trees[2];
    unsigned thread;
    long long start,end;
    static bool Publish(frames::Tape& tape,const Cull_Query_Owner* a,unsigned n,
                        const Cull_Query_Owner* b,unsigned m,const Camera_Geometry& camera) noexcept {
        if (!a || !b || tape.visibility || tape.view_source || tape.source ||
            !tape.world.through || tape.offer || tape.rejected) return false;
        const auto saved=tape.optional_used;
        auto* data=tape.Optional<Snapshot>();
        // Outside the reusable command range. A later identical-camera
        // resample must never write the first display's visibility results.
        if (!data || !data->trees[0].Copy(tape,a->Root,n,camera.Frustum) ||
            !data->trees[1].Copy(tape,b->Root,m,camera.FullFrustum) ||
            !tape.Push("ClassifyNextView",[data](IDirect3DDevice9*) noexcept {
                data->thread=GetCurrentThreadId();
                data->start=frames::Stamp();
                for (auto& tree:data->trees) tree.Classify();
                data->end=frames::Stamp();
                return S_OK;
            })) {
            tape.optional_used=saved;
            return false;
        }
        tape.visibility=data;
        return true;
    }
};

struct Collection;
inline thread_local Collection* current=nullptr;
struct Collection {
    Collection* outer=current;
    const void* scene;
    const void* context;
    const void* owners[2];
    const frames::Tape* destination;
    unsigned visited=0;
    Collection(const void* layer,const void* ctx,const void* fixed,const void* dynamic,
               const frames::Tape* tape) noexcept
        : scene(layer),context(ctx),owners{fixed,dynamic},destination(tape) {
        current=tape && tape==frames::capturing && tape->view_open && tape->view_source ? this : nullptr;
    }
    Collection(const Collection&)=delete;
    ~Collection() { current=outer; }

    bool Bind(const void* layer,const void* ctx,const void* planes,Cull_Query_Owner& owner) noexcept {
        if (visited>=2 || &owner!=owners[visited] || layer!=scene || context!=ctx ||
            destination!=frames::capturing || !destination->view_open) return false;
        const auto index=visited++;
        const auto& from=*destination->view_source;
        const auto* packet=static_cast<const Snapshot*>(from.visibility);
        const auto miss=[&](const char* why){
            std::fprintf(stderr,"Fork visibility miss serial=%llu tree=%u reason=%s\n",destination->serial,index,why);
            return false;
        };
        if (!packet) return miss("missing");
        if (from.serial+1!=destination->serial || from.frame!=destination->frame ||
            from.generation!=destination->generation || from.device!=destination->device ||
            ((from.controls^_mm_getcsr())&~63u) || packet->thread==GetCurrentThreadId() ||
            packet->thread!=from.result.thread || !packet->end) return miss("generation");
        const auto& tree=packet->trees[index];
        // Scratch is only live until linking, before any callbacks.
        static thread_local Cull_Query_Entry* selected[Tree::limit];
        if (!tree.Resolve(owner,planes,selected)) return miss("changed");
        owner.Results=nullptr;
        for (unsigned i=0;i<tree.accepted;++i) {
            selected[i]->Query_Next=owner.Results;
            owner.Results=selected[i];
        }
        std::fprintf(stderr,"Fork visibility sync=%u source=%llu serial=%llu tree=%u entries=%u visible=%u worker=%u start=%lld end=%lld\n",
                     from.frame,from.serial,destination->serial,index,tree.count,tree.accepted,
                     packet->thread,packet->start,packet->end);
        return true;
    }
};
}
