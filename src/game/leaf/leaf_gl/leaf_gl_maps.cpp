// Leaf group gl: hash-map lookups and one erase on maps that the original builds
// with the MSVC unordered_map layout (foundation::HashMapLayout). The original
// names are unknown for all of them; the names describe what each routine does.
//
// Hash and bucket walk are shared by every routine here and match the original
// exactly: the low 32 bits of the key are xored with 0xdeadbeef, masked to 31
// bits and reduced modulo 0x1f31d; the bucket is index & Mask, and each bucket
// holds two iterators (First stops the walk, Start is where it begins).

#include "core/hook.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/hash_map_layout.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// index = 0x41a7 * remainder - 0xb14 * quotient (32-bit wrap); a negative
// index gets 0x7fffffff added.
std::int32_t Hash_Bucket_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

template <class Node>
struct Hash_Bucket {
    Node* First_0;
    Node* Start_8;
};
static_assert(sizeof(Hash_Bucket<foundation::HashMapNode<std::int32_t, std::uint64_t>>) == 0x10);

// Finds the node whose key equals key, or returns null. The walk starts at the
// bucket's Start iterator and moves to Prev while key is smaller than the node's
// key (stopping at the bucket's First iterator). The node is accepted only when
// its key is not smaller than key and it is not the list sentinel.
template <class K, class V>
typename foundation::HashMapLayout<K, V>::Node* Find_Map_Node(foundation::HashMapLayout<K, V>& map, K key) {
    using Node = typename foundation::HashMapLayout<K, V>::Node;
    auto* buckets = reinterpret_cast<Hash_Bucket<Node>*>(map.BucketsBegin);
    const auto hash = static_cast<std::int64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Node>& bucket = buckets[static_cast<std::uint64_t>(hash) & map.Mask];
    Node* node = bucket.Start_8;
    if (node == map.Head) {
        return nullptr;
    }
    if (key < node->Key) {
        do {
            if (node == bucket.First_0) {
                return nullptr;
            }
            node = node->Prev;
        } while (key < node->Key);
    }
    if (node->Key < key) {
        return nullptr;
    }
    if (node == map.Head) {
        return nullptr;
    }
    return node;
}

// ---- Map with int32 keys at +0xe0 (sentinel +0xe8, count +0xf0, buckets +0xf8,
// mask +0x110). Each node is 0x38 bytes: Next, Prev, Key at +0x10 and a 0x20-byte
// value at +0x18 whose first qword is a pointer.
struct Entry_Value {
    void* Target_0;
    std::uint8_t Pad_8[0x18];
};
static_assert(sizeof(Entry_Value) == 0x20);

using Entry_Map = foundation::HashMapLayout<std::int32_t, Entry_Value>;
using Entry_Node = Entry_Map::Node;
static_assert(sizeof(Entry_Node) == 0x38);

struct Entry_Owner {
    std::uint8_t Pad_0[0xe0];
    Entry_Map Map_e0;
};
static_assert(offsetof(Entry_Owner, Map_e0) == 0xe0);

struct Entry_Query {
    std::uint8_t Pad_0[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(Entry_Query, Key_50) == 0x50);

// ---- 0x1404d6440 -----------------------------------------------------------
// Original name unknown. True when both arguments are non-null and the map
// entry for query->Key_50 holds target as its pointer value.
bool Entry_Map_Target_Equals(void* self, void* query_v, void* target) {
    if (query_v == nullptr || target == nullptr) {
        return false;
    }
    auto* owner = static_cast<Entry_Owner*>(self);
    const auto* query = static_cast<const Entry_Query*>(query_v);
    Entry_Node* node = Find_Map_Node(owner->Map_e0, query->Key_50);
    if (node == nullptr) {
        return false;
    }
    return node->Value.Target_0 == target;
}

// ---- 0x1404d2130 -----------------------------------------------------------
// Original name unknown. Removes node from the map at self and returns the
// next node through out (the return value is out). The bucket iterators are
// repointed around the node first: when Start is the node, it moves to the
// node's Prev (or to the sentinel when the node is also First); when only First
// is the node, it moves to the node's Next. The node is unlinked, the map count
// drops by one and the 0x38-byte node is freed with its size.
template <std::uint64_t NodeSize>
Entry_Node** Erase_Entry_Node(void* self, void* out_v, void* node_v) {
    // The map is `self` itself (sentinel +8, count +0x10, buckets +0x18,
    // mask +0x30), not the owner's map at +0xe0.
    auto& map = *static_cast<Entry_Map*>(self);
    auto** out = static_cast<Entry_Node**>(out_v);
    auto* node = static_cast<Entry_Node*>(node_v);
    auto* buckets = reinterpret_cast<Hash_Bucket<Entry_Node>*>(map.BucketsBegin);
    const auto hash = static_cast<std::int64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(node->Key)));
    Hash_Bucket<Entry_Node>& bucket = buckets[static_cast<std::uint64_t>(hash) & map.Mask];
    if (bucket.Start_8 == node) {
        if (bucket.First_0 == node) {
            bucket.First_0 = map.Head;
            bucket.Start_8 = map.Head;
        } else {
            bucket.Start_8 = node->Prev;
        }
    } else if (bucket.First_0 == node) {
        bucket.First_0 = node->Next;
    }
    Entry_Node* next = node->Next;
    map.Size -= 1;
    node->Prev->Next = next;
    next->Prev = node->Prev;
    game_stl::Game_Delete(node,NodeSize);
    *out = next;
    return out;
}

// ---- Map with int32 keys at child->Holder_1a0 + 0x10 (sentinel +0x18, buckets
// +0x28, mask +0x40). Node value at +0x14 is one float.
struct Float_Value {
    float Value_0;
};
static_assert(sizeof(Float_Value) == 4);

using Float_Map = foundation::HashMapLayout<std::int32_t, Float_Value>;
using Float_Node = Float_Map::Node;

struct Float_Holder {
    std::uint8_t Pad_0[0x10];
    Float_Map Map_10;
};
static_assert(offsetof(Float_Holder, Map_10) == 0x10);

struct Float_Child {
    std::uint8_t Pad_0[0x1a0];
    Float_Holder* Holder_1a0;
};
static_assert(offsetof(Float_Child, Holder_1a0) == 0x1a0);

struct Float_Parent {
    std::uint8_t Pad_0[0x28];
    Float_Child* Child_28;
};
static_assert(offsetof(Float_Parent, Child_28) == 0x28);

// ---- 0x14058bba0 -----------------------------------------------------------
// Original name unknown. True when the query object is non-null, its child and
// holder exist, and the map entry for query->Key_50 holds a value above zero
// (the comparison is ordered, so NaN is false).
bool Float_Map_Entry_Is_Positive(void* self, void* query_v) {
    if (query_v == nullptr) {
        return false;
    }
    auto* parent = static_cast<Float_Parent*>(self);
    Float_Holder* holder = parent->Child_28->Holder_1a0;
    if (holder == nullptr) {
        return false;
    }
    const auto* query = static_cast<const Entry_Query*>(query_v);
    Float_Node* node = Find_Map_Node(holder->Map_10, query->Key_50);
    if (node == nullptr) {
        return false;
    }
    return node->Value.Value_0 > 0.0f;
}

// ---- Ratio map (int32 keys) at +0x208 (sentinel +0x210, buckets +0x220, mask
// +0x238). Node value: numerator at +0x14, denominator at +0x18.
struct Ratio_Value {
    std::int32_t Numerator_0;
    std::int32_t Denominator_4;
};
static_assert(sizeof(Ratio_Value) == 8);

using Ratio_Map = foundation::HashMapLayout<std::int32_t, Ratio_Value>;
using Ratio_Node = Ratio_Map::Node;

struct Ratio_Owner {
    std::uint8_t Pad_0[0x208];
    Ratio_Map Map_208;
};
static_assert(offsetof(Ratio_Owner, Map_208) == 0x208);

// The key is read as a signed dword: the original compares it with jl/jle.
struct Ratio_Query {
    std::uint8_t Pad_0[0x11c];
    std::int32_t Key_11c;
};
static_assert(offsetof(Ratio_Query, Key_11c) == 0x11c);

// ---- 0x140588a90 -----------------------------------------------------------
// Original name unknown. A null query gives 0. Otherwise the entry for
// query->Key_11c gives numerator / denominator, and anything else (no entry or
// a zero denominator) gives 1.0 (the constant at 0x1407ffaf8).
float Ratio_Map_Lookup_Or_One(void* self, void* query_v) {
    if (query_v == nullptr) {
        return 0.0f;
    }
    auto* owner = static_cast<Ratio_Owner*>(self);
    const auto* query = static_cast<const Ratio_Query*>(query_v);
    Ratio_Node* node = Find_Map_Node(owner->Map_208, query->Key_11c);
    if (node != nullptr && node->Value.Denominator_4 != 0) {
        return static_cast<float>(node->Value.Numerator_0) / static_cast<float>(node->Value.Denominator_4);
    }
    return 1.0f;
}

// ---- Ratio map with 64-bit keys at +0x88 (sentinel +0x90, buckets +0xa0, mask
// +0xb8). Only the low 32 bits of the key pick the bucket. Node value:
// numerator at +0x18, denominator at +0x1c.
using Ratio64_Map = foundation::HashMapLayout<std::uint64_t, Ratio_Value>;
using Ratio64_Node = Ratio64_Map::Node;

struct Ratio64_Owner {
    std::uint8_t Pad_0[0x88];
    Ratio64_Map Map_88;
};
static_assert(offsetof(Ratio64_Owner, Map_88) == 0x88);

// ---- 0x140588b60 -----------------------------------------------------------
// Original name unknown. Same as Ratio_Map_Lookup_Or_One for a 64-bit key,
// except that there is no null-query check.
float Ratio_Map64_Lookup_Or_One(void* self, std::uint64_t key) {
    auto* owner = static_cast<Ratio64_Owner*>(self);
    Ratio64_Node* node = Find_Map_Node(owner->Map_88, key);
    if (node != nullptr && node->Value.Denominator_4 != 0) {
        return static_cast<float>(node->Value.Numerator_0) / static_cast<float>(node->Value.Denominator_4);
    }
    return 1.0f;
}

}  // namespace
float Ratio_Map64_Lookup_Or_One_GL(void* self, std::uint64_t key) {
    return Ratio_Map64_Lookup_Or_One(self, key);
}
bool Float_Map_Entry_Is_Positive_GL(void* self, void* query) {
    return Float_Map_Entry_Is_Positive(self, query);
}
}  // namespace leaf

REIMPL_REPLACE(0x1404d6440, leaf::Entry_Map_Target_Equals);
REIMPL_REPLACE(0x1404d2130, leaf::Erase_Entry_Node<0x38>);
// 0x140242370: the same erase on a map whose nodes are freed with size 0x20
// (sibling of 0x1404d2130; only the free size differs).
namespace leaf {void* Erase_Integer_Pointer_GL(void* map,void* output,void* node){return Erase_Entry_Node<0x20>(map,output,node);}}
REIMPL_REPLACE(0x140242370, leaf::Erase_Integer_Pointer_GL);
REIMPL_REPLACE(0x14058bba0, leaf::Float_Map_Entry_Is_Positive);
REIMPL_REPLACE(0x140588a90, leaf::Ratio_Map_Lookup_Or_One);
REIMPL_REPLACE(0x140588b60, leaf::Ratio_Map64_Lookup_Or_One);
