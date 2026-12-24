// Leaf group gm: small map and heap routines. Original names are unknown for
// all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/foundation/hash_map_layout.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// Bucket index shared by the hash-map lookups below. The key is xored with
// 0xdeadbeef, masked to 31 bits and reduced through 0x1f31d: index =
// 0x41a7 * remainder - 0xb14 * quotient (32-bit wrap). A negative index gets
// 0x7fffffff added.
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

// Two list iterators per bucket: First is the stop marker, Start is where the
// search begins.
template <class Node>
struct Hash_Bucket {
    Node* First_0;
    Node* Start_8;
};
static_assert(sizeof(Hash_Bucket<foundation::HashMapNode<std::uint64_t, void*>>) == 0x10);

// Bucket walk shared by the lookups. Returns the node whose key equals `key`,
// or null. The comparisons use K's own signedness, as the originals do (signed
// jl/jle for int32 maps, jb/jae for uint32 maps).
template <class K, class V>
foundation::HashMapNode<K, V>* Find_Node(foundation::HashMapLayout<K, V>& map, K key) {
    using Node = foundation::HashMapNode<K, V>;
    auto* buckets = reinterpret_cast<Hash_Bucket<Node>*>(map.BucketsBegin);
    const std::uint64_t index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Node>& bucket = buckets[index & map.Mask];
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
    if (key > node->Key) {
        return nullptr;
    }
    if (node == nullptr) {
        node = map.Head;
    }
    if (node == map.Head) {
        return nullptr;
    }
    return node;
}

// ---- 0x1405a2120 -----------------------------------------------------------
// Original name unknown. Removes the root of a 1-based min-heap of pointers
// ordered by the float at +0xc of each element, and returns it (null when the
// heap is empty). The last element is moved to the root and sifted down; the
// vacated slot at the old last index is not cleared (as in the original).
struct Float_Key_Item {
    std::uint8_t Pad_0[0xc];
    float Key_c;
};
static_assert(offsetof(Float_Key_Item, Key_c) == 0xc);

struct Float_Key_Heap {
    std::uint8_t Pad_0[0x20];
    void** Items_20;
    std::uint8_t Pad_28[0x10];
    std::uint32_t Count_38;
};
static_assert(offsetof(Float_Key_Heap, Items_20) == 0x20);
static_assert(offsetof(Float_Key_Heap, Count_38) == 0x38);

float Float_Key_Of(void* item) {
    return static_cast<Float_Key_Item*>(item)->Key_c;
}

void* Heap_Pop_Min_Float_Key(void* self) {
    auto* heap = static_cast<Float_Key_Heap*>(self);
    if (heap->Count_38 < 1) {
        return nullptr;
    }
    void** items = heap->Items_20;
    void* top = items[1];
    items[1] = items[heap->Count_38];
    heap->Count_38 -= 1;

    std::uint32_t hole = 1;
    for (;;) {
        const std::uint32_t count = heap->Count_38;
        const std::uint32_t left = hole * 2;
        const std::uint32_t right = left + 1;
        std::uint32_t best = hole;
        if (left <= count && Float_Key_Of(items[hole]) > Float_Key_Of(items[left])) {
            best = left;
        }
        if (right <= count && Float_Key_Of(items[best]) > Float_Key_Of(items[right])) {
            best = right;
        }
        if (best == hole) {
            break;
        }
        void* moved = items[hole];
        items[hole] = items[best];
        items[best] = moved;
        hole = best;
    }
    return top;
}

// ---- 0x1405a9a30 -----------------------------------------------------------
// Original name unknown. Looks up a uint32 key in the map at +0x50. The key is
// (high << 16) + low, computed in 32 bits. Returns true when a node with that
// key exists.
struct Map_Owner_50 {
    std::uint8_t Pad_0[0x50];
    foundation::HashMapLayout<std::uint32_t, void*> Map_50;
};
static_assert(offsetof(Map_Owner_50, Map_50) == 0x50);

bool Map_Contains_Composed_U32_Key(void* self, std::uint32_t low, std::uint32_t high) {
    auto& map = static_cast<Map_Owner_50*>(self)->Map_50;
    const std::uint32_t key = (high << 16) + low;
    return Find_Node(map, key) != nullptr;
}

// ---- 0x140613af0 -----------------------------------------------------------
// Original name unknown. Looks an int32 key up in the map at +0x28. The
// mapped value is a pointer to an object whose float at +0x44 is a level.
// Returns true when the key is absent or that level is <= 0.
struct Level_Value_44 {
    std::uint8_t Pad_0[0x44];
    float Level_44;
};
static_assert(offsetof(Level_Value_44, Level_44) == 0x44);

struct Map_Owner_28 {
    std::uint8_t Pad_0[0x28];
    foundation::HashMapLayout<std::int32_t, void*> Map_28;
};
static_assert(offsetof(Map_Owner_28, Map_28) == 0x28);

bool Map_Level_At_Most_Zero_By_I32(void* self, std::int32_t key) {
    auto& map = static_cast<Map_Owner_28*>(self)->Map_28;
    auto* node = Find_Node(map, key);
    if (node == nullptr) {
        return true;
    }
    const float level = static_cast<Level_Value_44*>(node->Value)->Level_44;
    return 0.0f >= level;
}

// ---- 0x140662a60 -----------------------------------------------------------
// Original name unknown. The key is an int32 at +0x354 of the object at +0xb8
// of `source`. Looks it up in the map at +0x40 of `self`; on a hit stores the
// node's value (a pointer) into *out and returns true.
struct Key_Holder_354 {
    std::uint8_t Pad_0[0x354];
    std::int32_t Key_354;
};
static_assert(offsetof(Key_Holder_354, Key_354) == 0x354);

struct Key_Source_B8 {
    std::uint8_t Pad_0[0xb8];
    Key_Holder_354* Holder_b8;
};
static_assert(offsetof(Key_Source_B8, Holder_b8) == 0xb8);

struct Map_Owner_40 {
    std::uint8_t Pad_0[0x40];
    foundation::HashMapLayout<std::int32_t, void*> Map_40;
};
static_assert(offsetof(Map_Owner_40, Map_40) == 0x40);

bool Map_Find_Value_By_Source_Key(void* self, void* source, void** out) {
    auto& map = static_cast<Map_Owner_40*>(self)->Map_40;
    const std::int32_t key = static_cast<Key_Source_B8*>(source)->Holder_b8->Key_354;
    auto* node = Find_Node(map, key);
    if (node == nullptr) {
        return false;
    }
    *out = node->Value;
    return true;
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x1405a2120, leaf::Heap_Pop_Min_Float_Key);
REIMPL_REPLACE(0x1405a9a30, leaf::Map_Contains_Composed_U32_Key);
REIMPL_REPLACE(0x140613af0, leaf::Map_Level_At_Most_Zero_By_I32);
REIMPL_REPLACE(0x140662a60, leaf::Map_Find_Value_By_Source_Key);
namespace leaf { bool Map_Find_Value_By_Source_Key_Entry(void* self, void* source, void** out) { return Map_Find_Value_By_Source_Key(self, source, out); } }  // 0x140662a60
namespace leaf { bool Map_Contains_Composed_U32_Key_Entry(void* self, std::uint32_t low, std::uint32_t high) { return Map_Contains_Composed_U32_Key(self, low, high); } }  // 0x1405a9a30
