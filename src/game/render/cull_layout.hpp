#pragma once
#include "cull_tree.hpp"
#include <vector>

namespace engine::graphics {
// Preorder nodes and their contiguous entries. Pointers refer exclusively to
// the freshly attached tree. They are never persisted or retained on return.
struct Cull_Layout {
    struct Node {
        std::uint32_t Children, Size;
        float Bounds[6];
    };
    Cull_Tree* Tree = nullptr;
    std::uint32_t Depth, Dirty, Relocations;
    float Time;
    std::vector<Node> Nodes;
    std::vector<Cull_Query_Entry*> Entries;
};

// Caller has matched live entries and checked the geometry. Allocate all
// replacement banks before modifying any tree, including entry back-links.
bool Restore_Cull_Layouts(const std::vector<Cull_Layout>& layouts);
}
