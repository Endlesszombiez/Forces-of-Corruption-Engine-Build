#pragma once
#include "game/render/box_batch.hpp"
#include "game/render/box_query.hpp"
#include <memory>
#include <new>

namespace engine::graphics {
// Walk eight successive distances in one direction together. Close neighbors
// tend to visit the same branches. Return matches in ring order, never in
// packet order. Scratch is owned by one Find_Free_Position call.
class Placement_Rays {
    using Node=Cull_Query_Node;
    using Entry=Cull_Query_Entry;
    using Owner=Cull_Query_Owner;
    static constexpr unsigned Rings=8, Angles=17, Capacity=32;
    using Boxes=float[Rings][Angles][6];
    struct Scratch {
        Boxes boxes;
        unsigned char counts[Rings][Angles];
        // Entry-major so the common first few matches fit in cache.
        Entry* entries[Capacity][Rings][Angles];
    };
    std::unique_ptr<Scratch> data;
    unsigned ring=Rings, direction=0, width=Angles;
    bool overflow=false;
    const Owner* source=nullptr;
    const Node* root=nullptr;
    std::uint64_t epoch=0;
    unsigned controls=0;

    struct Ray {
        Box_Packet halves[2];
        unsigned available=255;
        template<bool IsNode>
        unsigned Match(const float* bounds,unsigned active,unsigned& inside) const noexcept {
            unsigned lo=inside&15, hi=inside>>4;
            const unsigned a=halves[0].Matches<IsNode>(bounds,active&15,lo);
            const unsigned b=halves[1].Matches<IsNode>(bounds,active>>4,hi);
            if constexpr (IsNode) inside=lo|(hi<<4);
            return a|(b<<4);
        }
        bool Visit(const Node& node, unsigned active, unsigned inside, Scratch& out,
                   unsigned angle, unsigned depth) noexcept {
            // A previous sibling may have saturated some contained lanes.
            active&=available;
            if (!active) return true;
            inside&=active;
            if (depth>64) return false;
            if (!node.Left && !node.Right && node.Entries.First==node.Entries.Last) return true;
            active=Match<true>(node.Bounds,active,inside);
            if (!active) return true;
            for (auto** it=node.Entries.First;it!=node.Entries.Last;++it) {
                auto* entry=*it;
                unsigned hits=Match<false>(entry->Bounds,active,inside);
                while (hits) {
                    const unsigned r=std::countr_zero(hits);
                    auto& count=out.counts[r][angle];
                    if (count==Capacity) {
                        ++count; // One past capacity marks this query for scalar fallback.
                        available&=~(1u<<r);
                        active&=available;
                        if (!active) return true;
                        inside&=active;
                    } else {
                        out.entries[count++][r][angle]=entry;
                    }
                    hits&=hits-1;
                }
            }
            return (!node.Left || Visit(*node.Left,active,inside,out,angle,depth+1)) &&
                   (!node.Right || Visit(*node.Right,active,inside,out,angle,depth+1));
        }
    };

    // A scalar reverse preorder walk checks the complete published list
    // without modifying links, statistics, the model or placement state.
    static bool Check(const Node& node,const float* box,bool inside,Entry*& head,unsigned depth) noexcept {
        if (depth>64) return false;
        if (!inside) {
            const auto relation=Classify_Cull_Box(box,node.Bounds);
            if (relation==1) return true;
            inside=relation==2;
        }
        if (node.Right && !Check(*node.Right,box,inside,head,depth+1)) return false;
        if (node.Left && !Check(*node.Left,box,inside,head,depth+1)) return false;
        for (auto** it=node.Entries.Last;it!=node.Entries.First;) {
            auto* entry=*--it;
            if (inside || box_query::Overlaps(box,entry->Bounds)) {
                if (head!=entry) return false;
                head=entry->Query_Next;
            }
        }
        return true;
    }

public:
    bool Pending() const noexcept { return ring<Rings; }
    bool Overflowed() const noexcept { return overflow; }

    bool Prepare(const Owner& owner,const Boxes& boxes,const Node* local=nullptr,
                 unsigned angles=Angles) noexcept {
        ring=Rings;
        overflow=false;
        if (angles!=16 && angles!=Angles) return false;
        controls=_mm_getcsr()&~0x3fu;
        if (!owner.Root || (controls&_MM_MASK_MASK)!=_MM_MASK_MASK) return false;
        if (!data) data.reset(new(std::nothrow) Scratch);
        if (!data) return false;
        auto& out=*data;
        // The unused final direction may be uninitialized on 16-angle searches.
        for (unsigned r=0;r<Rings;++r)
            std::memcpy(out.boxes[r],boxes[r],angles*sizeof boxes[r][0]);
        std::memset(out.counts,0,sizeof out.counts);
        for (unsigned angle=0;angle<angles;++angle) {
            Ray ray;
            for (unsigned half=0;half<2;++half) {
                const unsigned r=half*4;
                ray.halves[half].Load(boxes[r][angle],boxes[r+1][angle],boxes[r+2][angle],boxes[r+3][angle]);
            }
            if (!ray.Visit(local ? *local : *owner.Root,255,0,out,angle,0)) return false;
        }
        source=&owner;
        root=owner.Root;
        epoch=Cull_Mutation;
        width=angles;
        ring=direction=0;
        return true;
    }
    bool Publish(Owner& owner,const void* box) noexcept {
        overflow=false;
        if (!Pending()) return false;
        const unsigned r=ring,a=direction;
        if (&owner!=source || epoch!=Cull_Mutation || owner.Root!=root ||
            (_mm_getcsr()&~0x3fu)!=controls || std::memcmp(box,data->boxes[r][a],sizeof(float)*6)) {
            ring=Rings;
            return false;
        }
        if (++direction==width) {
            direction=0;
            ++ring;
        }
        const unsigned count=data->counts[r][a];
        if (count>Capacity) {
            overflow=true;
            return false;
        }
        Entry* head=nullptr;
        for (unsigned i=0;i<count;++i) {
            auto* entry=data->entries[i][r][a];
            entry->Query_Next=head;
            head=entry;
        }
        owner.Results=head;
        ++Cull_Statistics().Box_Queries;
        return true;
    }
    bool Verify(const Owner& owner,const void* box) const noexcept {
        if (&owner!=source || epoch!=Cull_Mutation || owner.Root!=root || !root) return false;
        float query[6];
        std::memcpy(query,box,sizeof query);
        auto* head=owner.Results;
        return Check(*root,query,false,head,0) && !head;
    }
};
}
