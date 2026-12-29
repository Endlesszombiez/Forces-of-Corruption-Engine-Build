#pragma once
#include "game/render/cull_tree.hpp"
#include <cmath>

namespace engine::graphics {
namespace box_query {
// Entries have no children. Only the disjoint result is needed here.
// Keep strict ordered comparisons so touching and unordered axes overlap.
inline bool Overlaps(const float* a, const float* b) noexcept {
    for (unsigned i = 0; i < 3; ++i)
        if (std::fabs(b[i] - a[i]) > a[i + 3] + b[i + 3]) return false;
    return true;
}

inline void Visit(Cull_Query_Owner& owner, const Cull_Query_Node& node, const float* box, bool inside) {
    if (node.Entries.First == node.Entries.Last && !node.Left && !node.Right) return;
    if (!inside) {
        const auto relation = Classify_Cull_Box(box, node.Bounds);
        if (relation == 1) return;
        inside = relation == 2;
    }
    // The original collects in preorder and then prepends each match.
    // Query_Next is independent of tree membership. No callbacks run here.
    for (auto** it = node.Entries.First; it != node.Entries.Last; ++it) {
        auto* entry = *it;
        if (inside || Overlaps(box, entry->Bounds)) {
            entry->Query_Next = owner.Results;
            owner.Results = entry;
        }
    }
    if (node.Left) Visit(owner, *node.Left, box, inside);
    if (node.Right) Visit(owner, *node.Right, box, inside);
}
}

inline void Build_Cull_Box_Chain(Cull_Query_Owner& owner, const float* box) {
    owner.Results = nullptr;
    box_query::Visit(owner, *owner.Root, box, false);
    ++Cull_Statistics().Box_Queries;
}
}
