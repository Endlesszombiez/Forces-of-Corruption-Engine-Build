#include "game/behaviors/indigenous_registry.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group js: ready-retry routines skipped by earlier workers. Original names are unknown
// for all of them; the names here describe the behaviour. REPORT.txt lists every address.

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"

// crc32.cpp (0x140215a30): crc of a byte range, extended from `previous`.
namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// ---- Hash buckets and nodes -----------------------------------------------------------
// Every bucket is a {first, last} pair of nodes of one sentinel-closed, key-sorted list.
// The list links are +0x00 (previous) and +0x08 (next); the sentinel is the list head.
template <typename Node>
struct Hash_Bucket {
    Node* First;
    Node* Last;
};
static_assert(sizeof(Hash_Bucket<int>) == 0x10);

// Node with a 32-bit key at +0x10 and a 64-bit value at +0x18.
struct Int_Node {
    Int_Node* Previous;
    Int_Node* Next;
    std::uint32_t Key;
    std::uint8_t Unknown_14[4];
    std::uint64_t Value;
};
static_assert(offsetof(Int_Node, Key) == 0x10);
static_assert(offsetof(Int_Node, Value) == 0x18);

// Walks one bucket for `key`. The key is compared as Key: signed for the int maps,
// unsigned for the name-hash map. Starts at the last node; while that node is above the key
// it steps towards the first node. Null for no match, an empty bucket, or the sentinel.
template <typename Key>
Int_Node* Find_Keyed_Node(const Hash_Bucket<Int_Node>* bucket, const Int_Node* sentinel, Key key) {
    Int_Node* node = bucket->Last;
    if (node == sentinel) return nullptr;
    if (static_cast<Key>(node->Key) > key) {
        for (;;) {
            if (node == bucket->First) return nullptr;
            node = node->Next;
            if (!(key < static_cast<Key>(node->Key))) break;
        }
    }
    if (static_cast<Key>(node->Key) < key) return nullptr;
    if (node == nullptr || node == sentinel) return nullptr;
    return node;
}

// Hash slot of a 31-bit key: the original's modulo-0x1f31d scrambling, folded into the
// positive range. The caller sign-extends it and applies the bucket mask.
std::int32_t Scrambled_Slot(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    std::int32_t slot = static_cast<std::int32_t>(folded % 0x1f31du) * 0x41a7 +
                        static_cast<std::int32_t>(folded / 0x1f31du) * -0xb14;
    if (slot < 0) slot += 0x7fffffff;
    return slot;
}

// ---- Int-keyed map with a global fallback --------------------------------------------
struct Int_Map {
    std::uint8_t Unknown_00[0x40];
    Int_Node* Sentinel;                 // +0x40
    std::uint8_t Unknown_48[8];
    Hash_Bucket<Int_Node>* Buckets;     // +0x50
    std::uint8_t Unknown_58[0x10];
    std::uint64_t Bucket_Mask;          // +0x68
};
static_assert(offsetof(Int_Map, Sentinel) == 0x40);
static_assert(offsetof(Int_Map, Buckets) == 0x50);
static_assert(offsetof(Int_Map, Bucket_Mask) == 0x68);

// Global map at 0x140b31918 (sentinel), 0x140b31928 (bucket array), 0x140b31940 (mask).
// The key is looked up in the map first, then in that global map.
std::uint64_t Find_Int_Keyed_Value(Int_Map* map, std::uint32_t key) {
    return engine::ai::Lookup_Perception_Value(map,key);
}

// ---- Name-hashed map ----------------------------------------------------------------
struct Name_Map {
    std::uint8_t Unknown_00[0x20];
    Int_Node* Sentinel;                 // +0x20
    std::uint8_t Unknown_28[8];
    Hash_Bucket<Int_Node>* Buckets;     // +0x30
    std::uint8_t Unknown_38[0x10];
    std::uint64_t Bucket_Mask;          // +0x48
};
static_assert(offsetof(Name_Map, Sentinel) == 0x20);
static_assert(offsetof(Name_Map, Buckets) == 0x30);
static_assert(offsetof(Name_Map, Bucket_Mask) == 0x48);

// Upper-cases a name with _strupr, hashes it with crc32 (seed 0) and returns the value
// stored under that hash. The copy is bounded to 255 characters; the original copies into a
// 256-byte stack buffer without a bound, which is undefined for longer names.
std::uint64_t Find_Upper_Name_Impl(Name_Map* map, const char* name) {
    char upper[256];
    std::size_t length = 0;
    while (length < 255 && name[length] != '\0') {
        upper[length] = name[length];
        ++length;
    }
    upper[length] = '\0';
    foundation::Uppercase(upper);

    const std::uint32_t hash = game::crc32_bytes(upper, static_cast<std::uint32_t>(length), 0u);
    const std::int32_t slot = Scrambled_Slot(hash);
    const auto index = static_cast<std::uint64_t>(static_cast<std::int64_t>(slot));

    Hash_Bucket<Int_Node>* bucket = map->Buckets + (index & map->Bucket_Mask);
    Int_Node* node = Find_Keyed_Node<std::uint32_t>(bucket, map->Sentinel, hash);
    return node != nullptr ? node->Value : 0;
}

// ---- String-keyed node list ---------------------------------------------------------
struct String_Node {
    String_Node* Previous;
    String_Node* Next;
    game_stl::String Key;
};
static_assert(offsetof(String_Node, Key) == 0x10);

struct String_Map {
    std::uint8_t Unknown_00[8];
    String_Node* Head;                  // +0x08
    std::uint8_t Unknown_10[8];
    Hash_Bucket<String_Node>* Buckets;  // +0x18
    std::uint8_t Unknown_20[0x10];
    std::uint64_t Bucket_Mask;          // +0x30
};
static_assert(offsetof(String_Map, Head) == 0x08);
static_assert(offsetof(String_Map, Buckets) == 0x18);
static_assert(offsetof(String_Map, Bucket_Mask) == 0x30);

struct Node_Range {
    String_Node* First;
    String_Node* Second;
};

// operator< of two game strings through the leaf helper (its first argument is unused).
bool String_Less(const String_Map* map, const void* first, const void* second) {
    return (leaf::String_Less_Skip_First_IY(const_cast<String_Map*>(map), const_cast<void*>(first),
                                            const_cast<void*>(second)) &
            0xffu) != 0;
}

// Splits one bucket around `key`. First is the bucket's first node (or the node before the
// match); Second is the node holding the key, or null when it is absent. An empty bucket
// gives (head, null).
Node_Range* Find_String_Bucket_Range(String_Map* map, Node_Range* out, const game_stl::String* key, std::uint64_t hash) {
    Hash_Bucket<String_Node>* bucket = map->Buckets + (hash & map->Bucket_Mask);
    String_Node* head = map->Head;
    String_Node* last = bucket->Last;
    if (last == head) {
        out->First = head;
        out->Second = nullptr;
        return out;
    }

    String_Node* first = bucket->First;
    String_Node* node = last;
    if (String_Less(map, key, &node->Key)) {
        for (;;) {
            if (node == first) {
                out->First = node;
                out->Second = nullptr;
                return out;
            }
            node = node->Next;
            if (!String_Less(map, key, &node->Key)) break;
        }
    }

    const bool node_below_key = String_Less(map, &node->Key, key);
    out->First = node->Previous;
    out->Second = node_below_key ? nullptr : node;
    return out;
}

// ---- Vectors of 0x18 and 0x28 records -------------------------------------------------
// Three-pointer span of 0x18-byte records (vector layout). Each buffer is freed with the
// game's allocator, its length rounded down to a multiple of 4 as the original does.
// 0x28-byte record: an 8-byte prefix and a game string at +0x08, destroyed through the
// string member destructor statics::Destroy_String_Member<8>.
struct Record28 {
    std::uint8_t Head[8];
    game_stl::String Text;
};
static_assert(sizeof(Record28) == 0x28);
static_assert(offsetof(Record28, Text) == 0x08);

// Replaces the storage of a vector of 0x28-byte records: destroys the old elements, frees
// the old buffer, then adopts `first` with `count` used entries and `capacity` slots.
void Replace_Record28_Storage(game_stl::Vector<Record28>* vector, Record28* first, std::uint64_t count,
                              std::uint64_t capacity) {
    if (vector->First != nullptr) {
        for (Record28* record = vector->First; record != vector->Last; ++record) {
            statics::Destroy_String_Member<0x8>(reinterpret_cast<std::uint8_t*>(record));
        }
        game_stl::Free_Storage(vector);
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
}

// ---- Keyed object lists ---------------------------------------------------------------
// Pointer list with its element count as a signed byte at +0x28 (the items pointer is at +0).
template <typename T>
struct Pointer_List {
    T** Items;
    std::uint8_t Unknown_08[0x20];
    std::int8_t Count;
};
static_assert(offsetof(Pointer_List<void>, Count) == 0x28);

// Objects are identified by the pointer at +0x298, which leads to a target record whose
// flag word is at +0x1694.
struct Flag_Target {
    std::uint8_t Unknown_00[0x1694];
    std::uint32_t Flags;
};
static_assert(offsetof(Flag_Target, Flags) == 0x1694);

struct Keyed_Object {
    std::uint8_t Unknown_00[0x298];
    Flag_Target* Target;
};
static_assert(offsetof(Keyed_Object, Target) == 0x298);

// Owner of a child list (+0x00), a target list (+0x08), a flag word (+0x10) and the cached
// copy of the flags (+0x14).
struct Flag_Owner {
    Pointer_List<void>* Children;
    Pointer_List<Keyed_Object>* Targets;
    std::uint32_t Flags;
    std::uint32_t Cached_Flags;
};
static_assert(offsetof(Flag_Owner, Flags) == 0x10);
static_assert(offsetof(Flag_Owner, Cached_Flags) == 0x14);

// ORs the seed with the child results (0x140397350) and the target flags, clears bit 0
// unless that leaves zero, and stores the result when it changed (setting the global
// dirty byte at 0x140a2bed8). Returns the recomputed flags (eax on every path; the
// tail-jump callers in leaf_dj return it).
std::uint32_t Recompute_Owner_Flags(Flag_Owner* owner, std::uint32_t seed) {
    std::uint32_t flags = seed;
    if (owner->Children != nullptr) {
        for (std::int32_t i = 0; i < owner->Children->Count; ++i) {
            flags |= leaf::Or_Of_Child_Results(owner->Children->Items[i]);
        }
    }
    if (owner->Targets != nullptr) {
        for (std::int32_t i = 0; i < owner->Targets->Count; ++i) {
            flags |= owner->Targets->Items[i]->Target->Flags;
        }
    }
    const std::uint32_t cleared = flags & 0xfffffffeu;
    const std::uint32_t result = cleared == 0 ? flags : cleared;
    if (result != owner->Cached_Flags) {
        owner->Cached_Flags = result;
        engine::modes::Collision_Grid().Dirty = 1;
    }
    return result;
}

// Flag recompute with bit 2 added to the seed when the argument is nonzero.
std::uint32_t Recompute_Owner_Flags_Bit2(Flag_Owner* owner, std::uint8_t add_bit2) {
    return Recompute_Owner_Flags(owner, add_bit2 != 0 ? (owner->Flags | 4u) : owner->Flags);
}

// Flag recompute seeded with the stored flags.
std::uint32_t Recompute_Owner_Flags_Plain_Impl(Flag_Owner* owner) {
    return Recompute_Owner_Flags(owner, owner->Flags);
}

// ---- String record with a tag -----------------------------------------------------------
// 0x28-byte record: a game string at +0x00 and a 32-bit tag at +0x20.
struct String_With_Tag {
    game_stl::String Text;
    std::int32_t Tag;
};
static_assert(offsetof(String_With_Tag, Tag) == 0x20);

// Copy constructor: a short source (size below 16) is copied as its 16-byte buffer, a longer
// one into a new block of capacity (size | 15) + 1 bytes. The tag is copied last.
String_With_Tag* Copy_String_Tag_Impl(String_With_Tag* dst, const String_With_Tag* src) {
    const char* source = src->Text.c_str();
    const std::uint64_t size = src->Text.Size;
    if (size < 0x10) {
        std::memcpy(dst->Text.Buffer, source, 16);
        dst->Text.Size = size;
        dst->Text.Capacity = 0xf;
    } else {
        std::uint64_t capacity = size | 0xf;
        if (capacity > 0x7fffffffffffffffu) capacity = 0x7fffffffffffffffu;
        void* block = game_stl::Allocate_Bytes(capacity + 1);
        dst->Text.Pointer = static_cast<char*>(block);
        std::memcpy(block, source, size + 1);
        dst->Text.Size = size;
        dst->Text.Capacity = capacity;
    }
    dst->Tag = src->Tag;
    return dst;
}

// Appends every global object (count at 0x140a43698, array at 0x140a43690) whose key is not
// already in the pointer vector. Growth goes through the recovered pointer-vector resize with
// capacity + max(capacity / 10, 10); the global array is re-read after each append.
void Merge_Global_Keyed_Objects(DynamicVectorClass<Keyed_Object*>* vector) {
    std::int32_t limit = behaviors::Indigenous_Spawners().Objects.ActiveCount;
    if (limit <= 0) return;
    Keyed_Object** items = reinterpret_cast<Keyed_Object**>(behaviors::Indigenous_Spawners().Objects.Vector);

    std::int32_t i = 0;
    do {
        Keyed_Object* candidate = items[i];
        std::int32_t size = vector->ActiveCount;
        bool found = false;
        for (std::int32_t j = 0; j < size; ++j) {
            if (candidate->Target == vector->Vector[j]->Target) {
                found = true;
                break;
            }
        }
        if (!found) {
            const std::int32_t capacity = vector->VectorMax;
            if (capacity <= size) {
                std::int32_t extra = capacity / 10;
                if (extra < 10) extra = 10;
                leaf::Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(extra + capacity), 0, 1);
                size = vector->ActiveCount;
            }
            vector->Vector[size] = candidate;
            vector->ActiveCount = vector->ActiveCount + 1;
            items = reinterpret_cast<Keyed_Object**>(behaviors::Indigenous_Spawners().Objects.Vector);
            limit = behaviors::Indigenous_Spawners().Objects.ActiveCount;
        }
    } while (++i < limit);
}

}  // namespace

// ---- Entry points (untyped object pointers; reached from other groups through reimpl::call) ----

namespace leaf {

std::uint64_t Find_Upper_Name_Entry(void* map, const char* name) {
    return Find_Upper_Name_Impl(static_cast<Name_Map*>(map), name);
}



std::uint32_t Recompute_Owner_Flags_Plain_Entry(void* owner) {
    return Recompute_Owner_Flags_Plain_Impl(static_cast<Flag_Owner*>(owner));
}

void* Copy_String_Tag_Entry(void* dst, const void* src) {
    return Copy_String_Tag_Impl(static_cast<String_With_Tag*>(dst), static_cast<const String_With_Tag*>(src));
}

}  // namespace leaf

// ---- Registrations -------------------------------------------------------------------

REIMPL_REPLACE(0x1404dd350, Find_Int_Keyed_Value);
REIMPL_REPLACE(0x14052ef90, leaf::Find_Upper_Name_Entry);
REIMPL_REPLACE(0x1404da0a0, Find_String_Bucket_Range);

REIMPL_REPLACE(0x14051eac0, Replace_Record28_Storage);
REIMPL_REPLACE(0x1405315e0, Merge_Global_Keyed_Objects);
REIMPL_REPLACE(0x14059f110, Recompute_Owner_Flags_Bit2);
REIMPL_REPLACE(0x14059f260, leaf::Recompute_Owner_Flags_Plain_Entry);
REIMPL_REPLACE(0x1405db3f0, leaf::Copy_String_Tag_Entry);

namespace leaf { void* Find_String_Bucket_Range_KZ_Entry(void* self, void* out, const void* key, std::uint64_t hash) { return Find_String_Bucket_Range(static_cast<String_Map*>(self), static_cast<Node_Range*>(out), static_cast<const game_stl::String*>(key), hash); } }  // 0x1404da0a0

namespace leaf {void Replace_Named_Value_Storage_JS(void* vector,void* first,std::uint64_t count,std::uint64_t capacity){Replace_Record28_Storage(static_cast<game_stl::Vector<Record28>*>(vector),static_cast<Record28*>(first),count,capacity);}}
