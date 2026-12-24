#include "leaf_api_ga.hpp"
// Leaf group ga: the game's own hash containers. Each bucket is a pair of node
// pointers {first, last} in a circular list whose sentinel head sits at
// map+0x8 (the empty bucket value). A key hashes to
//   Park_Miller_Hash(key) & mask
// where Park_Miller_Hash is (16807 * x) mod (2^31 - 1) for x = (key ^ 0xdeadbeef)
// & 0x7fffffff, computed by Schrage's method (quotient 127773, remainder 2836).
// The original names are unknown for all routines here; the names describe them.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// Schrage's method for (16807 * x) mod (2^31 - 1), as the original computes it
// (magic-number division by 127773, then the 2836 correction). A negative
// result gets 0x7fffffff added.
std::int32_t Park_Miller_Hash(std::uint32_t key) {
    const std::uint32_t x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::int32_t quotient = static_cast<std::int32_t>(x / 127773u);
    const std::int32_t remainder = static_cast<std::int32_t>(x % 127773u);
    std::int32_t hash = remainder * 16807 - quotient * 2836;
    if (hash < 0) hash += 0x7fffffff;
    return hash;
}

// ---- 0x1404d2200, 0x1404d6960, 0x1404e08e0: node map shared shape -------------
// Bucket = {first, last}. Map: sentinel at +0x8, count at +0x10, bucket storage
// [+0x18, +0x20) (the clear routine fills it qword by qword with the sentinel),
// mask at +0x30 (only the erase routine reads it).
template <typename Node>
struct Node_Bucket {
    Node* First_0;
    Node* Last_8;
};
static_assert(sizeof(Node_Bucket<void*>) == 0x10);

template <typename Node>
struct Node_Map {
    std::uint8_t Pad_0[8];
    Node* Sentinel_8;
    std::int64_t Count_10;
    Node_Bucket<Node>* Buckets_18;
    Node_Bucket<Node>* Bucket_End_20;
    std::uint8_t Pad_28[8];
    std::uint64_t Mask_30;
};
static_assert(offsetof(Node_Map<void*>, Sentinel_8) == 0x8);
static_assert(offsetof(Node_Map<void*>, Count_10) == 0x10);
static_assert(offsetof(Node_Map<void*>, Buckets_18) == 0x18);
static_assert(offsetof(Node_Map<void*>, Bucket_End_20) == 0x20);
static_assert(offsetof(Node_Map<void*>, Mask_30) == 0x30);

// Node of the 0x38-byte class. The object at +0x10 holds the int key at +0x50;
// the payload at +0x18 is destroyed through 0x1404d68c0.
struct Node38 {
    Node38* Next_0;
    Node38* Prev_8;
    void* Object_10;
    std::uint8_t Payload_18[0x20];
};
static_assert(sizeof(Node38) == 0x38);
static_assert(offsetof(Node38, Payload_18) == 0x18);

struct Keyed_Object_50 {
    std::uint8_t Pad_0[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(Keyed_Object_50, Key_50) == 0x50);

// Node of the 0x40-byte class; the payload string at +0x10 is tidied through
// 0x14001ec10.
struct Node40 {
    Node40* Next_0;
    Node40* Prev_8;
    std::uint8_t Payload_10[0x30];
};
static_assert(sizeof(Node40) == 0x40);
static_assert(offsetof(Node40, Payload_10) == 0x10);

}  // namespace

// ---- 0x1404d2200 ------------------------------------------------------------
// Original name unknown. Unlinks node r8 from its bucket, decrements the count,
// destroys the payload (0x1404d68c0) and frees the 0x38-byte node. The
// successor is stored through the hidden result pointer (rdx), which is also
// returned. The bucket is found from the int key at object+0x50 of the node's
// object at +0x10: ((int64)key ^ 0xdeadbeef) & mask.
namespace {
void* Hash_Erase_Node_Stride38(void* self, void* next_out, void* node_ptr) {
    auto* map = static_cast<Node_Map<Node38>*>(self);
    auto* node = static_cast<Node38*>(node_ptr);
    auto* object = static_cast<Keyed_Object_50*>(node->Object_10);
    const std::uint64_t slot =
        (static_cast<std::uint64_t>(static_cast<std::int64_t>(object->Key_50)) ^ 0xdeadbeefull) & map->Mask_30;
    Node_Bucket<Node38>* bucket = map->Buckets_18 + slot;

    if (bucket->Last_8 == node) {
        if (bucket->First_0 == node) {
            // The only node in the bucket: the bucket becomes empty.
            bucket->First_0 = map->Sentinel_8;
            bucket->Last_8 = map->Sentinel_8;
        } else {
            bucket->Last_8 = node->Prev_8;
        }
    } else if (bucket->First_0 == node) {
        bucket->First_0 = node->Next_0;
    }

    Node38* next = node->Next_0;
    map->Count_10 -= 1;
    node->Prev_8->Next_0 = next;
    next->Prev_8 = node->Prev_8;
    statics::Tidy_Pointer_Vector_Releasing<0x30>(reinterpret_cast<std::uint8_t***>(node->Payload_18));
    reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uint64_t{0x38});
    *static_cast<Node38**>(next_out) = next;
    return next_out;
}
REIMPL_REPLACE(0x1404d2200, Hash_Erase_Node_Stride38);
}  // namespace

// ---- 0x1404d6960 ------------------------------------------------------------
// Original name unknown. Clears a map of 0x38-byte nodes: when the count is
// nonzero, destroys and frees every node, resets the list to the sentinel,
// sets the count to 0 and refills the bucket storage [+0x18, +0x20) with the
// sentinel, one qword at a time (the count is computed in bytes + 7 >> 3, and
// is 0 when the range is inverted).
namespace {
void Hash_Clear_Stride38(void* self) {
    auto* map = static_cast<Node_Map<Node38>*>(self);
    if (map->Count_10 == 0) return;

    Node38* sentinel = map->Sentinel_8;
    sentinel->Prev_8->Next_0 = nullptr;
    for (Node38* node = sentinel->Next_0; node != nullptr;) {
        Node38* next = node->Next_0;
        statics::Tidy_Pointer_Vector_Releasing<0x30>(reinterpret_cast<std::uint8_t***>(node->Payload_18));
        reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uint64_t{0x38});
        node = next;
    }
    sentinel->Next_0 = sentinel;
    sentinel->Prev_8 = sentinel;
    map->Count_10 = 0;

    const std::uintptr_t begin = reinterpret_cast<std::uintptr_t>(map->Buckets_18);
    const std::uintptr_t end = reinterpret_cast<std::uintptr_t>(map->Bucket_End_20);
    std::uintptr_t words = 0;
    if (begin <= end) words = (end - begin + 7) >> 3;
    auto** slots = reinterpret_cast<Node38**>(begin);
    for (std::uintptr_t i = 0; i < words; ++i) slots[i] = sentinel;
}
REIMPL_REPLACE(0x1404d6960, Hash_Clear_Stride38);
}  // namespace

// ---- 0x1404e08e0 ------------------------------------------------------------
// Original name unknown. Same clear as 0x1404d6960 for a map of 0x40-byte nodes:
// each payload is tidied through 0x14001ec10 (a game string at +0x10) and the
// node is freed with size 0x40.
namespace {
void Hash_Clear_Stride40(void* self) {
    auto* map = static_cast<Node_Map<Node40>*>(self);
    if (map->Count_10 == 0) return;

    Node40* sentinel = map->Sentinel_8;
    sentinel->Prev_8->Next_0 = nullptr;
    for (Node40* node = sentinel->Next_0; node != nullptr;) {
        Node40* next = node->Next_0;
        statics::Destroy_String_Member<0x8>(node->Payload_10);
        reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uint64_t{0x40});
        node = next;
    }
    sentinel->Next_0 = sentinel;
    sentinel->Prev_8 = sentinel;
    map->Count_10 = 0;

    const std::uintptr_t begin = reinterpret_cast<std::uintptr_t>(map->Buckets_18);
    const std::uintptr_t end = reinterpret_cast<std::uintptr_t>(map->Bucket_End_20);
    std::uintptr_t words = 0;
    if (begin <= end) words = (end - begin + 7) >> 3;
    auto** slots = reinterpret_cast<Node40**>(begin);
    for (std::uintptr_t i = 0; i < words; ++i) slots[i] = sentinel;
}
REIMPL_REPLACE(0x1404e08e0, Hash_Clear_Stride40);
}  // namespace

// ---- 0x1404d3570 ------------------------------------------------------------
// Original name unknown. Looks up the int key at object+0x11c in the map at
// this (sentinel +0xa8, buckets +0xb8, mask +0xd0; node: link +0x8, key +0x10,
// count +0x14). The bucket list is ordered by key: the search walks from the
// last node toward the first while the key is smaller, and succeeds only on an
// equal key. Returns true when the found node's count is positive.
namespace {
struct Count_Node {
    std::uint8_t Pad_0[8];
    Count_Node* Prev_8;
    std::int32_t Key_10;
    std::int32_t Count_14;
};
static_assert(offsetof(Count_Node, Key_10) == 0x10);
static_assert(offsetof(Count_Node, Count_14) == 0x14);

struct Count_Bucket {
    Count_Node* First_0;
    Count_Node* Last_8;
};

struct Count_Map {
    std::uint8_t Pad_0[0xa8];
    Count_Node* Sentinel_a8;
    std::uint8_t Pad_b0[8];
    Count_Bucket* Buckets_b8;
    std::uint8_t Pad_c0[0xd0 - 0xc0];
    std::uint64_t Mask_d0;
};
static_assert(offsetof(Count_Map, Sentinel_a8) == 0xa8);
static_assert(offsetof(Count_Map, Buckets_b8) == 0xb8);
static_assert(offsetof(Count_Map, Mask_d0) == 0xd0);

struct Count_Key_Holder {
    std::uint8_t Pad_0[0x11c];
    std::int32_t Key_11c;
};
static_assert(offsetof(Count_Key_Holder, Key_11c) == 0x11c);

bool Find_Node_Count_Positive(void* self, const void* object) {
    auto* map = static_cast<Count_Map*>(self);
    const std::int32_t key = static_cast<const Count_Key_Holder*>(object)->Key_11c;
    const std::uint64_t slot =
        static_cast<std::uint64_t>(Park_Miller_Hash(static_cast<std::uint32_t>(key))) & map->Mask_d0;
    Count_Bucket* bucket = map->Buckets_b8 + slot;

    Count_Node* node = bucket->Last_8;
    if (node == map->Sentinel_a8) return false;
    if (key < node->Key_10) {
        do {
            if (node == bucket->First_0) return false;
            node = node->Prev_8;
        } while (key < node->Key_10);
    }
    // Only an equal key counts as found.
    if (node->Key_10 < key) return false;
    if (node == nullptr) node = map->Sentinel_a8;
    if (node == map->Sentinel_a8) return false;
    return node->Count_14 > 0;
}
REIMPL_REPLACE(0x1404d3570, Find_Node_Count_Positive);
}  // namespace

namespace leaf {
bool Find_Node_Count_Positive_GA(void* self, const void* object) {
    return Find_Node_Count_Positive(self, object);
}
}  // namespace leaf

// ---- 0x140559b60 ------------------------------------------------------------
// Original name unknown. Same bucket search as 0x1404d3570 for a pointer-sized
// key (the bucket comes from the low dword of the key; comparisons are unsigned
// 64-bit). Returns the node's payload at +0x18, or null when the key is absent.
// Map: sentinel +0x90, buckets +0xa0, mask +0xb8; node: link +0x8, key +0x10.
namespace {
struct Payload_Node {
    std::uint8_t Pad_0[8];
    Payload_Node* Prev_8;
    std::uint64_t Key_10;
    std::uint8_t Payload_18[0x20];
};
static_assert(offsetof(Payload_Node, Key_10) == 0x10);
static_assert(offsetof(Payload_Node, Payload_18) == 0x18);

struct Payload_Bucket {
    Payload_Node* First_0;
    Payload_Node* Last_8;
};

struct Payload_Map {
    std::uint8_t Pad_0[0x90];
    Payload_Node* Sentinel_90;
    std::uint8_t Pad_98[8];
    Payload_Bucket* Buckets_a0;
    std::uint8_t Pad_a8[0xb8 - 0xa8];
    std::uint64_t Mask_b8;
};
static_assert(offsetof(Payload_Map, Sentinel_90) == 0x90);
static_assert(offsetof(Payload_Map, Buckets_a0) == 0xa0);
static_assert(offsetof(Payload_Map, Mask_b8) == 0xb8);

void* Payload_Map_Find_By_Key(void* self, std::uintptr_t key) {
    auto* map = static_cast<Payload_Map*>(self);
    const std::uint64_t slot =
        static_cast<std::uint64_t>(Park_Miller_Hash(static_cast<std::uint32_t>(key))) & map->Mask_b8;
    Payload_Bucket* bucket = map->Buckets_a0 + slot;

    Payload_Node* node = bucket->Last_8;
    if (node == map->Sentinel_90) return nullptr;
    if (node->Key_10 > key) {
        do {
            if (node == bucket->First_0) return nullptr;
            node = node->Prev_8;
        } while (key < node->Key_10);
    }
    if (node->Key_10 < key) return nullptr;
    return static_cast<void*>(node->Payload_18);
}
REIMPL_REPLACE(0x140559b60, Payload_Map_Find_By_Key);
}  // namespace

namespace leaf {
void* Find_Payload_By_Key_GA(void* self,const void* key) {
    return Payload_Map_Find_By_Key(self,reinterpret_cast<std::uintptr_t>(key));
}
}
