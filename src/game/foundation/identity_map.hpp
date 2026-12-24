#pragma once
// Identity map: hash map from a 64-bit identity (a saved or live pointer) to a
// 64-bit value. Layout (0x40 bytes):
//   +0x04 maximum_load (float), +0x08 sentinel (list head), +0x10 count,
//   +0x18 bucket storage (vector begin, end, capacity), +0x30 mask,
//   +0x38 bucket_count.
// Nodes (0x20 bytes) form one circular doubly linked list: next (+0x00) runs
// toward larger keys, previous (+0x08). Each bucket owns a contiguous range of
// that list, [first, last] (16 bytes), keyed by hash & mask, with keys ascending
// inside the range. An empty bucket has first == sentinel.
#include <cstdint>

namespace foundation {

struct IdentityNode {
    IdentityNode* next;      // +0x00
    IdentityNode* previous;  // +0x08
    std::uint64_t key;       // +0x10
    std::uint64_t value;     // +0x18
};
static_assert(sizeof(IdentityNode) == 0x20);

struct IdentityBucket {
    IdentityNode* first;  // lowest key in the bucket
    IdentityNode* last;   // highest key in the bucket
};

struct IdentityMap {
    std::uint32_t opaque_00;     // +0x00 (not used by these routines)
    float maximum_load;          // +0x04
    IdentityNode* sentinel;      // +0x08
    std::uint64_t count;         // +0x10
    IdentityBucket* buckets;     // +0x18 (vector begin; 2 pointers per bucket)
    IdentityBucket* buckets_end; // +0x20
    IdentityBucket* buckets_capacity;  // +0x28
    std::uint64_t mask;          // +0x30
    std::uint64_t bucket_count;  // +0x38
};
static_assert(sizeof(IdentityMap) == 0x40);

// Result of get_or_create / try_insert: the node, and whether it was inserted.
struct IdentityInsertResult {
    IdentityNode* node;
    bool inserted;
};

// The mode flag remains external;live and saved map storage is owned by
// reference_identity_maps.cpp.

// 0x1401ff780: looks up `key`. Writes the node, or the sentinel if absent, to
// *out and returns out.
IdentityNode** find_identity(IdentityMap* map, IdentityNode** out, const std::uint64_t* key);
// 0x1401ff2b0: returns the node for key, inserting one with value 0 if absent.
IdentityInsertResult* get_or_create_identity(IdentityMap* map, IdentityInsertResult* out,
                                             const std::uint64_t* key);
// 0x1401ff510: inserts pair[0] -> pair[1] if pair[0] is absent; otherwise returns the existing node.
IdentityInsertResult* try_insert_identity(IdentityMap* map, IdentityInsertResult* out,
                                          const std::uint64_t* pair);
// 0x1401ffa90: grows the bucket count when the load would exceed maximum_load.
void grow_identity_buckets(IdentityMap* map);
// 0x1400db660: rebuilds the bucket table with the next power-of-two count >= requested.
void rebuild_identity_buckets(IdentityMap* map, std::uint64_t requested);
// 0x1400db820: erases [first, last) and returns last.
IdentityNode* erase_identity_range(IdentityMap* map, IdentityNode* first, IdentityNode* last);
// 0x1400db9f0: removes every node.
void clear_identity_map(IdentityMap* map);
// 0x1401fe2d0: registers saved -> live in the selected live map (no-op if already there).
void register_saved_identity(std::uint64_t saved, std::uint64_t live);
// 0x1401fec80: records a saved identity in the selected saved map with value 0.
void note_saved_identity(std::uint64_t saved);
// 0x1401feb70: membership in the selected saved map,including identity zero.
bool contains_saved_identity(std::uint64_t saved);

// Owned standalone lifecycle and the recovered uint64-key/int32-value entry.
void Initialize_Identity_Map(IdentityMap* map);
void Destroy_Identity_Map(IdentityMap* map) noexcept;
void* Insert_Identity_Dword(void* map,void* output,const void* pair);

#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {
// One-shot observer at sentinel/bucket allocation boundaries,for reentry tests.
void Observe_Identity_Map_Initialization(std::uint32_t prior_allocations,void(*observer)()) noexcept;
}
#endif
}  // namespace foundation
