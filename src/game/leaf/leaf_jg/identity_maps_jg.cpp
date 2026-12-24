#include "game/foundation/story_flags.hpp"
#include "game/foundation/memory.hpp"
// Leaf group jg: identity-map erase and clear routines for two node sizes.
// foundation::erase_identity_range and foundation::clear_identity_map (0x1400db820,
// 0x1400db9f0) are the 0x20-byte-node versions. The originals at 0x140023670,
// 0x140365d40, 0x14032f8d0 and 0x140365f10 are the same code for 0x38- and
// 0x18-byte nodes: only the sized delete (edx = node size) and the branch targets
// differ. The bodies below are copies of the foundation code with the node size
// as a template argument (the foundation helpers are in an anonymous namespace).
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "leaf_api_jg.hpp"

namespace {

using foundation::IdentityBucket;
using foundation::IdentityMap;
using foundation::IdentityNode;

// Same hash as the foundation routines (Schrage's method on the low 32 bits).
std::int32_t Identity_Hash_Word(std::uint64_t key) {
    const std::uint32_t x = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::int64_t word = static_cast<std::int64_t>(x % 127773u) * 16807 -
                              static_cast<std::int64_t>(x / 127773u) * 2836;
    std::int64_t adjusted = word;
    if (word < 0) adjusted = word + 0x7fffffff;
    return static_cast<std::int32_t>(adjusted);
}

// Deletes one node with the game's sized operator delete (edx = NodeSize).
template <std::size_t NodeSize>
void Delete_Identity_Node(IdentityNode* node) {
    foundation::Deallocate_Sized(node,NodeSize);
}

// Copy of foundation::erase_identity_range for nodes of NodeSize bytes.
template <std::size_t NodeSize>
IdentityNode* Erase_Identity_Range_Sized(IdentityMap* map, IdentityNode* first, IdentityNode* last) {
    if (first == last) return last;
    IdentityBucket* bucket_base = map->buckets;
    IdentityNode* predecessor = first->previous;
    IdentityNode* sentinel = map->sentinel;
    IdentityBucket* bucket = &bucket_base[Identity_Hash_Word(first->key) & map->mask];
    IdentityNode* original_first = bucket->first;
    IdentityNode* bucket_last = bucket->last;
    IdentityNode* node = first;
    IdentityNode* next;
    for (;;) {
        IdentityNode* removed = node;
        next = node->next;
        Delete_Identity_Node<NodeSize>(removed);
        --map->count;
        if (removed == bucket_last) {
            if (original_first == first) {
                bucket->first = sentinel;
                bucket->last = sentinel;
            } else {
                bucket->last = predecessor;
            }
            break;
        }
        if (next == last) {
            if (original_first == first) bucket->first = next;
            predecessor->next = next;
            next->previous = predecessor;
            return last;
        }
        node = next;
    }
    while (next != last) {
        bucket = &bucket_base[Identity_Hash_Word(next->key) & map->mask];
        bucket_last = bucket->last;
        for (;;) {
            IdentityNode* removed = next;
            next = next->next;
            Delete_Identity_Node<NodeSize>(removed);
            --map->count;
            if (removed == bucket_last) {
                bucket->first = sentinel;
                bucket->last = sentinel;
                break;
            }
            if (next == last) {
                bucket->first = next;
                predecessor->next = next;
                next->previous = predecessor;
                return last;
            }
        }
    }
    predecessor->next = next;
    next->previous = predecessor;
    return last;
}

// Copy of foundation::clear_identity_map for nodes of NodeSize bytes. The erase
// branch returns the erase result in rax in the original; the caller of clear
// ignores it, so this returns void like the foundation version.
template <std::size_t NodeSize>
void Clear_Identity_Map_Sized(IdentityMap* map) {
    if (map->count == 0) return;
    if (map->count < (map->bucket_count >> 3)) {
        Erase_Identity_Range_Sized<NodeSize>(map, map->sentinel->next, map->sentinel);
        return;
    }
    IdentityNode* sentinel = map->sentinel;
    sentinel->previous->next = nullptr;
    IdentityNode* node = sentinel->next;
    while (node != nullptr) {
        IdentityNode* next = node->next;
        Delete_Identity_Node<NodeSize>(node);
        node = next;
    }
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    map->count = 0;

    // Refill the bucket storage with the sentinel in (end - begin + 7) >> 3 slots
    // (0 when end < begin), as the original's rep stosq does.
    const auto begin = reinterpret_cast<std::uintptr_t>(map->buckets);
    const auto end = reinterpret_cast<std::uintptr_t>(map->buckets_end);
    const std::uint64_t slots = begin > end ? 0 : (end - begin + 7) >> 3;
    const auto value = reinterpret_cast<std::uintptr_t>(sentinel);
    for (std::uint64_t i = 0; i < slots; ++i) {
        *reinterpret_cast<std::uintptr_t*>(begin + i * 8) = value;
    }
}

}  // namespace

// 0x140023670 (0x38-byte nodes) and 0x140365d40 (0x18-byte nodes): erase.
REIMPL_REPLACE(0x140023670, (Erase_Identity_Range_Sized<0x38>));
REIMPL_REPLACE(0x140365d40, (Erase_Identity_Range_Sized<0x18>));
// 0x14032f8d0 (0x38-byte nodes) and 0x140365f10 (0x18-byte nodes): clear.
REIMPL_REPLACE(0x14032f8d0, (Clear_Identity_Map_Sized<0x38>));
namespace leaf {
// Entry point for the callers in other groups (0x140365f10, 0x18-byte nodes).
void Clear_Identity_Map_Node18(void* map) {
    Clear_Identity_Map_Sized<0x18>(static_cast<IdentityMap*>(map));
}
}  // namespace leaf
REIMPL_REPLACE(0x140365f10, leaf::Clear_Identity_Map_Node18);
namespace leaf { void* Erase_Identity_Range_Node38_KI(void* map, void* first, void* last) { return Erase_Identity_Range_Sized<0x38>(static_cast<foundation::IdentityMap*>(map), static_cast<foundation::IdentityNode*>(first), static_cast<foundation::IdentityNode*>(last)); } }  // 0x140023670

namespace leaf {void Clear_Story_Map_Node38(void* map){story::Operation operation(map);Clear_Identity_Map_Sized<0x38>(static_cast<IdentityMap*>(map));}}
