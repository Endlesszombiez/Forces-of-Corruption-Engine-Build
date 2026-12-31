#pragma once
#include "game/render/box_batch.hpp"
#include <cmath>
#include <memory>
#include <new>

namespace engine::graphics {
// After several unsuccessful rings, restrict subsequent box searches to a
// square around the spawn. The original cull tree may be loose or have
// entries outside parent bounds. Preserve every node classification and
// the entire subtree wherever strict containment is possible.
class Placement_Region {
    using Node = Cull_Query_Node;
    using Entry = Cull_Query_Entry;
    static constexpr unsigned Max_Nodes = 1024, Max_Entries = 4096;
    struct Index {
        Node nodes[Max_Nodes];
        Entry* entries[Max_Entries];
        unsigned used, count;
        float low[3], high[3], extent[3];
        const Cull_Query_Owner* source;
        const Node* source_root;
        std::uint64_t epoch;
        Node* root;

        bool Outside(const float* b) const noexcept {
            for (unsigned i = 0; i < 3; ++i) {
                // Minimize the same rounded subtraction as Box_Batch over
                // the closed interval. Never reject touching or unordered.
                const float nearest = b[i] < low[i] ? low[i] : (b[i] > high[i] ? high[i] : b[i]);
                if (std::fabs(b[i] - nearest) > extent[i] + b[i+3]) return true;
            }
            return false;
        }
        bool Copy(Node* node, Node*& output) noexcept {
            output = nullptr;
            if (!node || Outside(node->Bounds)) return true;
            const auto* b = node->Bounds;
            if (extent[0] > b[3] && extent[1] > b[4] && extent[2] > b[5]) {
                output = node;
                return true;
            }
            if (used == Max_Nodes) return false;
            auto& copy = nodes[used++];
            auto** begin = entries + count;
            for (auto** it = node->Entries.First; it != node->Entries.Last; ++it) {
                if (Outside((*it)->Bounds)) continue;
                if (count == Max_Entries) return false;
                entries[count++] = *it;
            }
            copy.Entries = {begin, entries + count, entries + count};
            if (!Copy(node->Left,copy.Left) || !Copy(node->Right,copy.Right)) return false;
            if (begin == copy.Entries.Last && !copy.Left && !copy.Right) {
                --used;
                return true;
            }
            std::memcpy(copy.Bounds,b,sizeof copy.Bounds);
            output = &copy;
            return true;
        }
        bool Covers(const float* box) const noexcept {
            for (unsigned i = 0; i < 3; ++i)
                if (!(box[i] >= low[i] && box[i] <= high[i] && box[i+3] <= extent[i])) return false;
            return true;
        }
    };
    std::unique_ptr<Index> index;
    unsigned batches = 0;
    float rings = 12;
    bool disabled = false;
    template<class Covered>
    const Node* Select_Region(Cull_Query_Owner& owner, const float* first,
                              const float* origin, float step, Covered covered) noexcept {
        if (!index) {
            index.reset(new (std::nothrow) Index);
            if (!index) { disabled = true; return owner.Root; }
            index->root = nullptr;
        }
        auto& region = *index;
        if (region.root && (region.source != &owner || region.source_root != owner.Root ||
                            region.epoch != Cull_Mutation)) {
            disabled = true;
            return owner.Root;
        }
        if (region.root) {
            if (covered(region)) return region.root;
            rings *= 2;
        }
        for (unsigned i = 0; i < 2; ++i) {
            region.low[i] = origin[i] - step*rings;
            region.high[i] = origin[i] + step*rings;
            region.extent[i] = step;
        }
        region.low[2] = region.high[2] = first[2];
        region.extent[2] = first[5];
        region.used = region.count = 0;
        region.source = &owner;
        region.source_root = owner.Root;
        region.epoch = Cull_Mutation;
        if (!covered(region)) { disabled = true; return owner.Root; }
        if (!region.Copy(owner.Root, region.root) || !region.root || region.root == owner.Root) {
            disabled = true;
            return owner.Root;
        }
        return region.root;
    }
public:
    const Node* Select(Cull_Query_Owner& owner, const float boxes[4][6],
                       const float* origin, float step) noexcept {
        if (disabled || ++batches <= 8) return owner.Root;
        return Select_Region(owner,boxes[0],origin,step,[&](const Index& region) {
            for (unsigned i=0;i<4;++i) if (!region.Covers(boxes[i])) return false;
            return true;
        });
    }
    const Node* Select_Rays(Cull_Query_Owner& owner, const float (&boxes)[8][17][6],
                            const float* origin, float step, unsigned angles=17) noexcept {
        if (disabled || (angles!=16 && angles!=17)) return owner.Root;
        return Select_Region(owner,boxes[0][0],origin,step,[&](const Index& region) {
            for (const auto& ring:boxes)
                for (unsigned a=0;a<angles;++a) if (!region.Covers(ring[a])) return false;
            return true;
        });
    }
};
}
