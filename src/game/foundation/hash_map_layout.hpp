#pragma once
// MSVC std::unordered_map<K, V> layout for maps that original code builds
// and that recovered code reads (traits, list, bucket vector, mask, max
// index; 0x40 bytes). The map operations stay original code: each
// instantiation has its own operator[] and clear.
#include "game/foundation/memory.hpp"
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"

namespace foundation {

template <class K, class V>
struct HashMapNode {
    HashMapNode* Next;
    HashMapNode* Prev;
    K Key;
    V Value;
};

template <class K, class V>
struct HashMapLayout {
    using Node = HashMapNode<K, V>;
    std::uint8_t Traits;     // empty hasher / key compare
    float MaxLoadFactor;
    Node* Head;              // list sentinel
    std::uint64_t Size;
    Node** BucketsBegin;     // vector of list iterators (two per bucket)
    Node** BucketsEnd;
    Node** BucketsCapacity;
    std::uint64_t Mask;
    std::uint64_t MaxIndex;

    // Inlined default constructor: a new sentinel node, 8 buckets (16
    // iterators) at the sentinel through the vector assign 0x140048250.
    void Construct() {
        Traits = 0;
        MaxLoadFactor = 0.0f;
        Head = nullptr;
        Size = 0;
        auto* head = static_cast<Node*>(foundation::Allocate(std::uint64_t{sizeof(Node)}));
        head->Next = head;
        head->Prev = head;
        Head = head;
        BucketsBegin = nullptr;
        BucketsEnd = nullptr;
        BucketsCapacity = nullptr;
        Mask = 7;
        MaxIndex = 8;
        MaxLoadFactor = 1.0f;
        leaf::Assign_Qword_Storage_KO(&BucketsBegin, std::uint64_t{0x10}, reinterpret_cast<std::uint64_t>(Head));
    }
};
static_assert(sizeof(HashMapLayout<int, int>) == 0x40);
static_assert(sizeof(HashMapNode<int, int>) == 0x18);

}  // namespace foundation
