#pragma once
#include "game/render/cull_queries.hpp"
#include <bit>
#include <cstring>
#include <emmintrin.h>

namespace engine::graphics {
// Owner-thread lookahead only. A transform read can update a parent pose and
// move entries, even when the cull tree's relocation count doesn't change.
inline thread_local std::uint64_t Cull_Mutation = 0;

struct Box_Packet {
    __m128 centers[3], extents[3];

    void Load(const float* a,const float* b,const float* c,const float* d) noexcept {
        for (unsigned i=0;i<3;++i) {
            centers[i]=_mm_setr_ps(a[i],b[i],c[i],d[i]);
            extents[i]=_mm_setr_ps(a[i+3],b[i+3],c[i+3],d[i+3]);
        }
    }

    // Each SIMD lane is a different query against the same tree node.
    // Only strict ordered separation rejects a lane. Containment also
    // needs strict ordered comparisons, as in Classify_Cull_Box.
    template<bool Node>
    unsigned Matches(const float* b, unsigned active, unsigned& inside) const noexcept {
        const unsigned partial = active & ~inside;
        if (!partial) return active;
        __m128 outside = _mm_setzero_ps(), contained = _mm_castsi128_ps(_mm_set1_epi32(-1));
        for (unsigned i = 0; i < 3; ++i) {
            const auto distance = _mm_and_ps(_mm_castsi128_ps(_mm_set1_epi32(0x7fffffff)),
                                             _mm_sub_ps(_mm_set1_ps(b[i]), centers[i]));
            const auto extent = _mm_set1_ps(b[i + 3]);
            outside = _mm_or_ps(outside, _mm_cmpgt_ps(distance, _mm_add_ps(extents[i], extent)));
            if constexpr (Node)
                contained = _mm_and_ps(contained, _mm_cmpgt_ps(_mm_sub_ps(extents[i], extent), distance));
        }
        const unsigned remaining = partial & ~unsigned(_mm_movemask_ps(outside));
        if constexpr (Node) inside |= remaining & unsigned(_mm_movemask_ps(contained));
        return inside | remaining;
    }
};

class Box_Batch : private Box_Packet {
    static constexpr unsigned Width = 4, Capacity = 96;
    struct Lane {
        float Box[6];
        unsigned Count;
        Cull_Query_Entry* Entries[Capacity];
    };
    Lane lanes[Width];
    const Cull_Query_Owner* source;
    std::uint64_t epoch;
    unsigned next = Width;

    bool Visit(const Cull_Query_Node& node, unsigned active, unsigned inside) noexcept {
        if (node.Entries.First == node.Entries.Last && !node.Left && !node.Right) return true;
        active = Matches<true>(node.Bounds, active, inside);
        if (!active) return true;
        for (auto** it = node.Entries.First; it != node.Entries.Last; ++it) {
            auto* entry = *it;
            unsigned hits = Matches<false>(entry->Bounds, active, inside);
            while (hits) {
                auto& lane = lanes[std::countr_zero(hits)];
                if (lane.Count == Capacity) return false;
                lane.Entries[lane.Count++] = entry;
                hits &= hits - 1;
            }
        }
        return (!node.Left || Visit(*node.Left, active, inside)) &&
               (!node.Right || Visit(*node.Right, active, inside));
    }

public:
    // No callbacks or writes to the tree, query links or statistics here.
    // On overflow the caller can run the original query immediately.
    bool Prepare(const Cull_Query_Owner& owner, const float boxes[Width][6], const Cull_Query_Node* root = nullptr) noexcept {
        next = Width;
        for (unsigned i = 0; i < Width; ++i) {
            lanes[i].Count = 0;
            std::memcpy(lanes[i].Box, boxes[i], sizeof lanes[i].Box);
        }
        Load(boxes[0],boxes[1],boxes[2],boxes[3]);
        if (!Visit(root ? *root : *owner.Root, 15, 0)) return false;
        source = &owner;
        epoch = Cull_Mutation;
        next = 0;
        return true;
    }

    bool Publish(Cull_Query_Owner& owner, const void* box) noexcept {
        if (next == Width) return false;
        auto& lane = lanes[next];
        if (&owner != source || epoch != Cull_Mutation || std::memcmp(box, lane.Box, sizeof lane.Box)) {
            next = Width;
            return false;
        }
        ++next;
        owner.Results = nullptr;
        for (unsigned i = 0; i < lane.Count; ++i) {
            auto* entry = lane.Entries[i];
            entry->Query_Next = owner.Results;
            owner.Results = entry;
        }
        ++Cull_Statistics().Box_Queries;
        return true;
    }
};
}
