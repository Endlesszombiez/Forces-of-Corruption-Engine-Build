#pragma once

#include <cstdint>

namespace engine::ai::perception_detail {
// The native cache is a multimap keyed by a weak sum. Visit every
// equal-key node in WP order. A matching but invalid record, or a value
// requiring a user equality callback, must return to the native evaluator.
enum class Match { Different, Exact, Fallback };

template<class Node, class Compare>
const Node* Find_Literal(const Node* head, std::uint32_t key, Compare compare) {
    auto* first=head;
    for (auto* n=head->Parent; !n->Nil;) {
        if (n->Key<key) n=n->Right;
        else { first=n; n=n->Left; }
    }
    while (first!=head && first->Key==key) {
        switch (compare(*first)) {
            case Match::Exact: return first;
            case Match::Fallback: return nullptr;
            case Match::Different: break;
        }
        if (!first->Right->Nil) {
            first=first->Right;
            while (!first->Left->Nil) first=first->Left;
        } else {
            auto* parent=first->Parent;
            while (!parent->Nil && first==parent->Right) {
                first=parent;
                parent=parent->Parent;
            }
            first=parent;
        }
    }
    return nullptr;
}
}
