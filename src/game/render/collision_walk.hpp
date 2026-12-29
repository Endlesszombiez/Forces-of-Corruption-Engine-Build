#pragma once
#include "game/render/mesh_collision.hpp"
#include <atomic>
#include <cmath>
#include <cstring>
#include <memory>
#include <new>
#include <xmmintrin.h>

namespace engine::graphics::collision_walk {
// Mesh records are immutable between publication and Clear. Keep the
// accelerated form out of the game ABI and invalidate on replacement even
// when the loader reuses both the tree and its record allocation.
bool Enabled();
constexpr unsigned Slots = 1024;
inline std::atomic<std::uint64_t> revisions[Slots]{};
inline unsigned Slot(const void* tree) noexcept {
    const auto bits = reinterpret_cast<std::uintptr_t>(tree) >> 4;
    return (bits ^ (bits >> 10)) & (Slots - 1);
}
inline void Invalidate(const void* tree) noexcept {
    revisions[Slot(tree)].fetch_add(1, std::memory_order_relaxed);
}

struct Node {
    float bounds[6];
    unsigned escape;
    std::uint16_t count, index;
};
static_assert(sizeof(Node) == 32);
struct Walk {
    const Node* nodes;
    unsigned size;
};

// Emit the exact left-first walk. An outside branch advances to its
// successor in one step. No sorting, ray shortening or triangle merging.
class Compiler {
    const Mesh_Collision_Data& tree;
    Node* nodes;
    unsigned used = 0;

    bool Emit(unsigned index, const float* lo, const float* hi, unsigned depth) noexcept {
        if (depth == 64 || index >= tree.Records.size() || used >= tree.Records.size()) return false;
        Quantized_Mesh_Node src;
        std::memcpy(&src, tree.Records.First + index, sizeof src);
        Node& out = nodes[used++];
        float low[3], high[3];
        for (unsigned a=0; a<3; ++a) {
            const float span = hi[a] - lo[a];
            low[a] = float(src.Minimum[a])*0.003921568859368563f*span + lo[a];
            high[a] = float(src.Maximum[a])*0.003921568859368563f*span + lo[a];
            out.bounds[a] = (high[a]+low[a])*.5f;
            out.bounds[a+3] = std::fabs(high[a]-low[a])*.5f;
        }
        out.index = src.Index;
        out.count = src.Count;
        if (!src.Count && (!Emit(src.Index,low,high,depth+1) ||
                           !Emit(std::uint16_t(src.Index+1),low,high,depth+1))) return false;
        out.escape = used;
        return true;
    }
public:
    Compiler(const Mesh_Collision_Data& t, Node* n) : tree(t), nodes(n) {}
    unsigned Build() noexcept { return Emit(0,tree.Origin,tree.Extents,0) ? used : 0; }
};

class Cache {
    struct Entry {
        const Mesh_Collision_Data* tree;
        const Mesh_Geometry_Record* records;
        std::uint64_t revision;
        unsigned controls, accesses, size, allocated;
        std::unique_ptr<Node[]> nodes;
    };
    Entry entries[Slots]{};
    unsigned allocated = 0;
    static constexpr unsigned Budget = (16u << 20) / sizeof(Node);
public:
    Walk Find(const Mesh_Collision_Data& tree) noexcept {
        const auto count = tree.Records.size();
        const auto controls = _mm_getcsr() & ~0x3fu;
        if (count < 3 || count > 16384 || (controls & _MM_MASK_MASK) != _MM_MASK_MASK) return {};
        const auto slot = Slot(&tree);
        auto& e = entries[slot];
        const auto revision = revisions[slot].load(std::memory_order_relaxed);
        if (e.tree != &tree || e.records != tree.Records.First ||
            e.revision != revision || e.controls != controls) {
            allocated -= e.allocated;
            e = {&tree,tree.Records.First,revision,controls,0,0,0,{}};
        }
        // Cold geometry stays packed. Bound work on large trees and cap
        // thread-local storage. Failed compiles return to the packed path,
        // which diagnoses malformed nodes only if the ray reaches them.
        if (e.accesses < 8 && ++e.accesses == 8 && count <= Budget - allocated) {
            e.nodes.reset(new (std::nothrow) Node[count]);
            if (e.nodes) {
                e.size = Compiler(tree,e.nodes.get()).Build();
                if (e.size) {
                    e.allocated = static_cast<unsigned>(count);
                    allocated += e.allocated;
                } else e.nodes.reset();
            }
        }
        return {e.nodes.get(),e.size};
    }
};
inline Walk Find(const Mesh_Collision_Data& tree) noexcept {
    static thread_local Cache cache;
    return cache.Find(tree);
}
}
