#pragma once
#include "cull_tree.hpp"
#include <vector>

namespace engine::graphics {
// Preorder nodes and their contiguous entries. Pointers refer exclusively to
// live objects and tree entries. No persisted pointers participate.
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
    // A null entry at Index is a captured object whose player membership
    // must be recreated. All other tree memberships stay untouched.
    struct Transfer { std::size_t Index; void* Object; float Bounds[6]; };
    std::vector<Transfer> Transfers;
};

// Caller has matched live entries and checked the geometry. Allocate all
// replacement banks before modifying any tree, including entry back-links.
bool Restore_Cull_Layouts(const std::vector<Cull_Layout>& layouts);
}
