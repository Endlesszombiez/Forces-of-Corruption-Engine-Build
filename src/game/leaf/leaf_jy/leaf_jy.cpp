#include "game/modes/land_pathfinder.hpp"
// Leaf group jy: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"

namespace {

using foundation::IdentityBucket;
using foundation::IdentityMap;
using foundation::IdentityNode;

// ---- Identity map helpers (same hash, buckets and list as foundation/identity_map.cpp) ----

// Bucket hash: the low 32 bits of the key, xor 0xdeadbeef, masked to 31 bits, reduced modulo
// 2147483647 with the Schrage split (127773 / 2836) and biased back to non-negative.
std::int32_t Hash_Word(std::uint64_t key) {
    const std::uint32_t x = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::int64_t word = static_cast<std::int64_t>(x % 127773u) * 16807 -
                              static_cast<std::int64_t>(x / 127773u) * 2836;
    std::int64_t adjusted = word;
    if (word < 0) adjusted = word + 0x7fffffff;
    return static_cast<std::int32_t>(adjusted);
}

IdentityBucket& Bucket_For(IdentityMap* map, std::uint64_t key) {
    return map->buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Word(key))) &
                        map->mask];
}

// Moves node (whose successor is next) so that it sits directly before `before`.
void Splice_Node_Before(IdentityNode* node, IdentityNode* next, IdentityNode* before) {
    IdentityNode* previous = node->previous;
    previous->next = next;
    IdentityNode* next_previous = next->previous;
    next_previous->next = before;
    IdentityNode* before_previous = before->previous;
    before_previous->next = node;
    before->previous = next_previous;
    next->previous = previous;
    node->previous = before_previous;
}

// Bucket vector storage of `bytes` bytes. Blocks under 0x1000 bytes come straight from
// operator new (zero bytes give null); larger blocks get 0x27 extra bytes, are aligned to
// 0x20, and keep the raw pointer in the qword before the aligned address.
std::uint64_t* Allocate_Bucket_Storage(std::uint64_t bytes) {
    if (bytes < 0x1000) {
        if (bytes == 0) return nullptr;
        return static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c58, bytes));
    }
    if (bytes + 0x27 <= bytes) leaf::Throw_Bad_Array_New_Length_Entry();  // length_error
    void* const raw = reimpl::call<void*>(0x140769c58, bytes + 0x27);
    if (raw == nullptr) reimpl::call<void>(0x1407711cc);          // invalid parameter tail
    const std::uintptr_t aligned =
        (reinterpret_cast<std::uintptr_t>(raw) + 0x27) & ~std::uintptr_t{0x1f};
    auto* storage = reinterpret_cast<std::uint64_t*>(aligned);
    storage[-1] = reinterpret_cast<std::uintptr_t>(raw);
    return storage;
}

// Frees bucket storage of `qwords` qwords (nothing when zero), the inverse of the above.
void Free_Bucket_Storage(std::uint64_t* begin, std::uint64_t qwords) {
    if (qwords == 0) return;
    std::uint64_t bytes = qwords * 8;
    void* block = begin;
    if (bytes >= 0x1000) {
        const std::uintptr_t raw = reinterpret_cast<std::uintptr_t*>(begin)[-1];
        bytes += 0x27;
        if (reinterpret_cast<std::uintptr_t>(begin) - raw - 8 > 0x1f) reimpl::call<void>(0x1407711cc);
        block = reinterpret_cast<void*>(raw);
    }
    reimpl::call<void>(0x140769c94, block, bytes);
}

// ---- 0x14051ed80: identity map bucket rebuild with inline storage handling ------------
// Called with the requested bucket count (rdx). Grows the bucket vector to 2 * count
// qwords (new storage when the current size is smaller, otherwise the existing range is
// refilled), sets mask and bucket count, then relinks every node into its bucket in key
// order. Same relink as rebuild_identity_buckets (0x1400db660); only the storage differs.
void Rebuild_Identity_Buckets_Inline(IdentityMap* map, std::uint64_t requested) {
    if (requested > (std::uint64_t{1} << 59)) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800788));  // "invalid hash bucket count"
    }
    IdentityNode* const sentinel = map->sentinel;
    const std::uint64_t bits = (requested - 1) | 1;
    unsigned highest = 0;
    for (std::uint64_t remainder = bits; remainder >>= 1;) ++highest;
    const std::uint64_t count = std::uint64_t{1} << ((highest + 1) & 63);

    auto* const begin = reinterpret_cast<std::uint64_t*>(map->buckets);
    const std::int64_t size_qwords =
        (reinterpret_cast<std::int64_t>(map->buckets_end) - reinterpret_cast<std::int64_t>(map->buckets)) >> 3;
    const std::uint64_t slots = count * 2;
    if (static_cast<std::uint64_t>(size_qwords) < slots) {
        if (slots > 0x1fffffffffffffffu) leaf::Throw_Bad_Array_New_Length_Entry();  // length_error
        std::uint64_t* const storage = Allocate_Bucket_Storage(slots * 8);
        if (size_qwords != 0) Free_Bucket_Storage(begin, static_cast<std::uint64_t>(size_qwords));
        map->buckets = reinterpret_cast<IdentityBucket*>(storage);
        map->buckets_end = reinterpret_cast<IdentityBucket*>(storage + slots);
        map->buckets_capacity = reinterpret_cast<IdentityBucket*>(storage + slots);
        for (std::uint64_t* p = storage; p != storage + slots; ++p) {
            *p = reinterpret_cast<std::uintptr_t>(sentinel);
        }
    } else {
        std::uint64_t* const end = reinterpret_cast<std::uint64_t*>(map->buckets_end);
        for (std::uint64_t* p = begin; p != end; ++p) {
            *p = reinterpret_cast<std::uintptr_t>(sentinel);
        }
    }
    map->mask = count - 1;
    map->bucket_count = count;

    IdentityNode* node = sentinel->next;
    while (node != sentinel) {
        IdentityNode* const next = node->next;
        IdentityBucket& bucket = Bucket_For(map, node->key);
        if (bucket.first == sentinel) {
            bucket.first = node;
            bucket.last = node;
        } else if (node->key >= bucket.last->key) {
            IdentityNode* const before = bucket.last->next;
            if (before != node) Splice_Node_Before(node, next, before);
            bucket.last = node;
        } else {
            // Walk back from the last node until a smaller-or-equal key or the first node.
            IdentityNode* position = bucket.last;
            for (;;) {
                if (bucket.first == position) {
                    Splice_Node_Before(node, next, position);
                    bucket.first = node;
                    break;
                }
                position = position->previous;
                if (node->key >= position->key) {
                    Splice_Node_Before(node, next, position->next);
                    break;
                }
            }
        }
        node = next;
    }
}

// ---- 0x140539750: chunk writer for the owner's header, flags and record list ---------
// Owner layout: header dword at +0x00 (written as its 4 bytes), a vector of 12-byte
// records at +0x08 (begin) and +0x10 (end), a dword at +0x50 and two bytes at +0x54 and
// +0x55. Chunk 0 holds micro chunks 0 (header), 2 (+0x54), 3 (+0x55) and 4 (+0x50); chunk 1
// holds one micro chunk 1 per record with its three dwords. Every call is made and every
// result is ANDed in (no short circuit). Returns the AND of all results with End_Chunk.
struct Triple_Record_Jy {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
};
static_assert(sizeof(Triple_Record_Jy) == 12);

struct Triple_Owner_Jy {
    std::uint32_t Header_00;           // +0x00
    std::uint8_t Unknown_04[4];        // +0x04
    Triple_Record_Jy* Records_Begin;   // +0x08
    Triple_Record_Jy* Records_End;     // +0x10
    std::uint8_t Unknown_18[0x38];     // +0x18
    std::uint32_t Word_50;             // +0x50
    std::uint8_t Flag_54;              // +0x54
    std::uint8_t Flag_55;              // +0x55
};
static_assert(offsetof(Triple_Owner_Jy, Records_Begin) == 0x08);
static_assert(offsetof(Triple_Owner_Jy, Records_End) == 0x10);
static_assert(offsetof(Triple_Owner_Jy, Word_50) == 0x50);
static_assert(offsetof(Triple_Owner_Jy, Flag_54) == 0x54);
static_assert(offsetof(Triple_Owner_Jy, Flag_55) == 0x55);

std::int64_t Triple_Record_Count(const Triple_Owner_Jy* owner) {
    return (reinterpret_cast<std::intptr_t>(owner->Records_End) -
            reinterpret_cast<std::intptr_t>(owner->Records_Begin)) / 12;
}

bool Write_Owner_Chunks(Triple_Owner_Jy* owner, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok = ok & writer->Begin_Micro_Chunk(0);
    ok = ok & writer->Write(owner, 4, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    ok = ok & writer->Begin_Micro_Chunk(2);
    ok = ok & writer->Write(&owner->Flag_54, 1, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    ok = ok & writer->Begin_Micro_Chunk(3);
    ok = ok & writer->Write(&owner->Flag_55, 1, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    ok = ok & writer->Begin_Micro_Chunk(4);
    ok = ok & writer->Write(&owner->Word_50, 4, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    ok = ok & writer->End_Chunk();
    ok = ok & writer->Begin_Chunk(1);

    if (Triple_Record_Count(owner) != 0) {
        std::uint64_t index = 0;
        do {
            Triple_Record_Jy* const record = owner->Records_Begin + index;
            ok = ok & writer->Begin_Micro_Chunk(1);
            ok = ok & writer->Write(&record->A, 4, nullptr);
            ok = ok & writer->Write(&record->B, 4, nullptr);
            ok = ok & writer->Write(&record->C, 4, nullptr);
            ok = ok & writer->End_Micro_Chunk();
            ++index;
        } while (index < static_cast<std::uint64_t>(Triple_Record_Count(owner)));
    }
    return writer->End_Chunk() & ok;
}

// ---- Generic bucket map (identity map layout, 0x40 bytes) -----------------------------
// Nodes are any type with next, previous and key; each bucket is a contiguous range of the
// node list (first..last) selected by Hash_Word(key) & mask.
template <class Node>
struct Bucket_Jy {
    Node* first;  // lowest key in the bucket (sentinel when empty)
    Node* last;   // highest key in the bucket
};

template <class Node>
struct Bucket_Map_Jy {
    std::uint32_t opaque_00;               // +0x00
    float max_load;                        // +0x04
    Node* sentinel;                        // +0x08
    std::uint64_t count;                   // +0x10
    Bucket_Jy<Node>* buckets_begin;        // +0x18
    Bucket_Jy<Node>* buckets_end;          // +0x20
    Bucket_Jy<Node>* buckets_capacity;     // +0x28
    std::uint64_t mask;                    // +0x30
    std::uint64_t bucket_count;            // +0x38
};
static_assert(sizeof(Bucket_Map_Jy<int>) == 0x40);

template <class Node>
Bucket_Jy<Node>& Bucket_Of(Bucket_Map_Jy<Node>* map, std::uint64_t key) {
    return map->buckets_begin[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Word(key))) &
                              map->mask];
}

// Erases the node range [first, last) and returns last. Each removed node goes through
// free_node and decrements count; a bucket whose whole range is erased becomes empty, a
// bucket whose range is cut keeps its first or last node. Follows the original's walk:
// the first bucket is handled, then each later bucket that the range reaches.
template <class Node>
Node* Erase_Bucket_Range_Jy(Bucket_Map_Jy<Node>* map, Node* first, Node* last, void (*free_node)(Node*)) {
    if (first == last) return last;
    Node* const predecessor = first->previous;
    Node* const sentinel = map->sentinel;
    Bucket_Jy<Node>& first_bucket = Bucket_Of(map, first->key);
    Node* const original_first = first_bucket.first;
    Node* const bucket_last = first_bucket.last;
    Node* next = first->next;
    free_node(first);
    --map->count;
    Node* removed = first;
    Node* node = next;
    while (removed != bucket_last) {
        node = next;
        if (node == last) {
            if (original_first == first) first_bucket.first = node;
            predecessor->next = node;
            node->previous = predecessor;
            return last;
        }
        next = node->next;
        free_node(node);
        --map->count;
        removed = node;
    }
    Node* tail = predecessor;
    if (original_first == first) {
        first_bucket.first = sentinel;
        tail = sentinel;
    }
    first_bucket.last = tail;
    node = next;
    while (node != last) {
        Bucket_Jy<Node>& bucket = Bucket_Of(map, node->key);
        Node* const bucket_end = bucket.last;
        next = node->next;
        free_node(node);
        --map->count;
        Node* erased = node;
        for (;;) {
            node = next;
            if (erased == bucket_end) break;
            if (node == last) {
                bucket.first = node;
                predecessor->next = node;
                node->previous = predecessor;
                return last;
            }
            next = node->next;
            free_node(node);
            --map->count;
            erased = node;
        }
        bucket.first = sentinel;
        bucket.last = sentinel;
    }
    predecessor->next = node;
    node->previous = predecessor;
    return last;
}

// ---- Chain map node (0x28 bytes): key and a head that owns a chain of 0x18 entries ----
struct Chain_Entry_Jy {
    Chain_Entry_Jy* next;             // +0x00
    std::uint8_t unknown_08[0x10];    // +0x08
};
static_assert(sizeof(Chain_Entry_Jy) == 0x18);

struct Chain_Head_Jy {
    Chain_Entry_Jy* first;            // +0x00
    std::uint64_t* last_link;         // +0x08 (the qword cleared before the chain is freed)
    std::uint8_t unknown_10[8];       // +0x10
};
static_assert(sizeof(Chain_Head_Jy) == 0x18);

struct Chain_Map_Node_Jy {
    Chain_Map_Node_Jy* next;          // +0x00
    Chain_Map_Node_Jy* previous;      // +0x08
    std::uint64_t key;                // +0x10
    Chain_Head_Jy* head;              // +0x18
    std::uint8_t unknown_20[8];       // +0x20
};
static_assert(sizeof(Chain_Map_Node_Jy) == 0x28);
static_assert(offsetof(Chain_Map_Node_Jy, key) == 0x10);

// Frees a chain map node the way 0x14055cfb0 does: clears the qword the head's link points
// at, frees the chain entries from the first, then the head (0x18) and the node (0x28).
void Free_Chain_Map_Node(Chain_Map_Node_Jy* node) {
    Chain_Head_Jy* const head = node->head;
    *head->last_link = 0;
    Chain_Entry_Jy* entry = head->first;
    while (entry != nullptr) {
        Chain_Entry_Jy* const next = entry->next;
        reimpl::call<void>(0x140769c94, static_cast<void*>(entry), std::uint64_t{0x18});
        entry = next;
    }
    reimpl::call<void>(0x140769c94, static_cast<void*>(head), std::uint64_t{0x18});
    reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uint64_t{0x28});
}

// ---- 0x140560600: erase [first, last) from a chain map; returns last --------------------
Chain_Map_Node_Jy* Erase_Chain_Map_Range(Bucket_Map_Jy<Chain_Map_Node_Jy>* map, Chain_Map_Node_Jy* first,
                                         Chain_Map_Node_Jy* last) {
    Erase_Bucket_Range_Jy(map, first, last, &Free_Chain_Map_Node);
    return last;
}

// ---- 0x140562ab0: reads the chunk groups of a model-like object ----------------------
// Chunks 2, 3 and 4 hold micro chunks with id 0 that fill three groups: 0x4d dwords
// (first group), 0x4d dwords (second group) and 0x4d bytes (third group). One running index
// is shared by the micro loops of a chunk, so the groups are filled in order while the index
// is below 0x4d. Chunk 2 fills first, then second, then third; chunk 3 second then third;
// chunk 4 third only. Every micro chunk is read and closed (the index test does not skip
// the id read). Returns 1.
struct Chunk_Groups_Jy {
    std::uint8_t unknown_00[8];
    std::uint32_t first_group[0x4d];    // +0x08
    std::uint32_t second_group[0x4d];   // +0x13c
    std::uint8_t third_group[0x4d];     // +0x270
};
static_assert(offsetof(Chunk_Groups_Jy, first_group) == 0x08);
static_assert(offsetof(Chunk_Groups_Jy, second_group) == 0x13c);
static_assert(offsetof(Chunk_Groups_Jy, third_group) == 0x270);

void Read_Group_Micro_Chunks_Jy(ChunkReaderClass* reader, std::int32_t* index, void* group,
                                std::int32_t element_size) {
    bool more = reader->Open_Micro_Chunk();
    while (more) {
        const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
        if (micro_id == 0 && *index < 0x4d) {
            reader->Read(static_cast<std::uint8_t*>(group) + *index * element_size, element_size, nullptr);
            ++*index;
        }
        reader->Close_Micro_Chunk();
        more = reader->Open_Micro_Chunk();
    }
}

std::uint32_t Read_Chunk_Groups_Jy(Chunk_Groups_Jy* owner, ChunkReaderClass* reader) {
    bool more = reader->Open_Chunk();
    while (more) {
        const std::uint32_t chunk_id = reader->Cur_Chunk_Id();
        if (chunk_id == 2) {
            std::int32_t index = 0;
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->first_group, 4);
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->second_group, 4);
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->third_group, 1);
        } else if (chunk_id == 3) {
            std::int32_t index = 0;
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->second_group, 4);
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->third_group, 1);
        } else if (chunk_id == 4) {
            std::int32_t index = 0;
            Read_Group_Micro_Chunks_Jy(reader, &index, owner->third_group, 1);
        }
        reader->Close_Chunk();
        more = reader->Open_Chunk();
    }
    return 1;
}

// ---- 0x140585970: identity-map insert of a key/value pair ----------------------------
// Looks up the key's bucket from its last node back to the first. An equal key returns the
// existing node (the new 0x20-byte node is freed). Otherwise the map grows first when
// (count + 1) / bucket count exceeds maximum_load (and is not equal to it); the position is
// searched again (no equal key can appear then), the node is linked in front of that
// position, and the bucket's first and last are updated.
IdentityBucket& Identity_Bucket_Jy(IdentityMap* map, std::uint64_t key) {
    return map->buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Word(key))) & map->mask];
}

// Returns the node that a new `key` goes in front of (the sentinel for an empty bucket, the
// first node when the key is below every node). *equal receives the node with the same key,
// or null.
IdentityNode* Identity_Position_Jy(IdentityMap* map, std::uint64_t key, IdentityNode** equal) {
    IdentityNode* const sentinel = map->sentinel;
    IdentityBucket& bucket = Identity_Bucket_Jy(map, key);
    *equal = nullptr;
    IdentityNode* before = sentinel;
    IdentityNode* candidate = bucket.last;
    if (candidate == sentinel) return before;
    while (key < candidate->key) {
        before = candidate;
        if (candidate == bucket.first) return before;
        candidate = candidate->previous;
    }
    before = candidate->next;
    if (key <= candidate->key) *equal = candidate;
    return before;
}

foundation::IdentityInsertResult* Insert_Identity_Pair_Jy(IdentityMap* map, foundation::IdentityInsertResult* out,
                                                         const std::uint64_t* pair) {
    auto* const node = static_cast<IdentityNode*>(reimpl::call<void*>(0x140769c58, std::uint64_t{sizeof(IdentityNode)}));
    const std::uint64_t key = pair[0];
    node->key = key;
    node->value = pair[1];
    IdentityNode* const sentinel = map->sentinel;
    const std::uint64_t hash_index = static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Word(key)));

    IdentityNode* equal = nullptr;
    IdentityNode* before = Identity_Position_Jy(map, key, &equal);
    if (equal != nullptr) {
        reimpl::call<void>(0x1407864b8, static_cast<void*>(node), std::uint64_t{sizeof(IdentityNode)});
        out->node = equal;
        out->inserted = false;
        return out;
    }

    if (map->count == 0x7ffffffffffffff) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800768));  // "unordered_map/set too long"
    }
    const float load = static_cast<float>(static_cast<std::int64_t>(map->count + 1)) /
                       static_cast<float>(map->bucket_count);
    if (map->maximum_load <= load && load != map->maximum_load) {
        foundation::grow_identity_buckets(map);
        IdentityNode* unused_equal = nullptr;
        before = Identity_Position_Jy(map, key, &unused_equal);
    }

    IdentityNode* const previous = before->previous;
    map->count += 1;
    node->next = before;
    node->previous = previous;
    previous->next = node;
    before->previous = node;

    IdentityBucket& bucket = map->buckets[hash_index & map->mask];
    if (bucket.first == sentinel) {
        bucket.first = node;
        bucket.last = node;
    } else if (bucket.first == before) {
        bucket.first = node;
    } else if (bucket.last == previous) {
        bucket.last = node;
    }
    out->node = node;
    out->inserted = true;
    return out;
}

// ---- 0x1405a9bf0 / 0x1405a9e80: median-of-nine pivot over 8-byte records ---------------
// Records are ordered by a float key; the original compares with `a <= b && b != a`, which is
// `a < b` for every value (NaN compares false in both). Sorting three records uses the same
// two-step network everywhere: if a < b swap(a, b); if b < c { swap(b, c); if a < b swap(a, b) }.
// With n records (n = last - first) and step = (n + 1) >> 3, records below 41 are ordered by
// that network on (first, middle, last); larger ranges sort the triples (first, first + step,
// first + 2 step), (middle - step, middle, middle + step), (last - 2 step, last - step, last)
// and then (first + step, middle, last - step) in that order.
struct Key_Value_Jy {
    float key;    // +0x00
    float value;  // +0x04
};
static_assert(sizeof(Key_Value_Jy) == 8);

struct Value_Key_Jy {
    std::uint32_t value;  // +0x00
    float key;            // +0x04
};
static_assert(sizeof(Value_Key_Jy) == 8);

template <class Record>
void Sort_Three_Records_Jy(Record* a, Record* b, Record* c) {
    if (a->key < b->key) {
        const Record swap = *a;
        *a = *b;
        *b = swap;
    }
    if (b->key < c->key) {
        const Record swap = *b;
        *b = *c;
        *c = swap;
        if (a->key < b->key) {
            const Record swap_ab = *a;
            *a = *b;
            *b = swap_ab;
        }
    }
}

template <class Record>
void Median_Of_Nine_Records_Jy(Record* first, Record* middle, Record* last) {
    const std::ptrdiff_t count = last - first;
    if (count < 0x29) {
        Sort_Three_Records_Jy(first, middle, last);
        return;
    }
    const std::ptrdiff_t step = (count + 1) >> 3;
    Sort_Three_Records_Jy(first, first + step, first + 2 * step);
    Sort_Three_Records_Jy(middle - step, middle, middle + step);
    Sort_Three_Records_Jy(last - 2 * step, last - step, last);
    Sort_Three_Records_Jy(first + step, middle, last - step);
}

void Median_Of_Key_Value_Jy(Key_Value_Jy* first, Key_Value_Jy* middle, Key_Value_Jy* last) {
    Median_Of_Nine_Records_Jy(first, middle, last);
}

void Median_Of_Value_Key_Jy(Value_Key_Jy* first, Value_Key_Jy* middle, Value_Key_Jy* last) {
    Median_Of_Nine_Records_Jy(first, middle, last);
}

// ---- 0x1405c66a0: two offset segment checks along a direction ------------------------
// Tests the segment from position to position + direction-rotated offset (r = radius) in
// the Path check singleton (0x1403b7cb0) for the two sides, each with a second check of
// the lengthened segment when the first one clears. The first check starts at the point
// (x, y) and the segment ends at (-dy * r + x, dx * r + y); the other side mirrors it. The
// path check is the 0x1405a4c10 step (store field 128, clear the distance and flag at +0x148,
// then leaf::Check_Path_Segment_CM with distance -1). Every float op keeps the original order.
struct Vec3_Jy {
    float x;
    float y;
    float z;
};
static_assert(sizeof(Vec3_Jy) == 12);

struct Path_Check_Object_Jy {
    std::uint8_t unknown_000[0x128];
    std::int32_t field_128;      // +0x128
    std::uint8_t unknown_12c[0x148 - 0x12c];
    std::uint8_t flag_148;       // +0x148
};
static_assert(offsetof(Path_Check_Object_Jy, field_128) == 0x128);
static_assert(offsetof(Path_Check_Object_Jy, flag_148) == 0x148);

// The 0x1405a4c10 step (see above).
bool Check_Path_Segment_With_Field_Jy(void* self, const Vec3_Jy* start, const Vec3_Jy* end,
                                      std::int32_t field_128, float* clear_distance) {
    auto* object = static_cast<Path_Check_Object_Jy*>(self);
    object->field_128 = field_128;
    *clear_distance = 0.0f;
    object->flag_148 = 0;
    return leaf::Check_Path_Segment_CM(self, reinterpret_cast<const float*>(start),
                                       reinterpret_cast<const float*>(end), -1.0f, clear_distance);
}

void Test_Offset_Segments_Jy(const float* position, float radius, const float* direction,
                             std::int32_t field_128, std::uint8_t* first_clear, std::uint8_t* second_clear) {
    *first_clear = 1;
    *second_clear = 1;
    const float neg_dy = -direction[1];
    const float dx = direction[0];
    float clear = 0.0f;

    Vec3_Jy a{position[0], position[1], 0.0f};
    Vec3_Jy b{neg_dy * radius + a.x, a.y + dx * radius, 0.0f};
    bool ok = Check_Path_Segment_With_Field_Jy(engine::modes::Land_Pathfinder(),
                                               &a, &b, field_128, &clear);
    if (!ok) {
        *first_clear = 0;
    } else if (*first_clear != 0) {
        a.z = 0.0f;
        a.x = (neg_dy * radius + position[0]) - radius * direction[0];
        a.y = (dx * radius + position[1]) - radius * direction[1];
        b.x = radius * 2.0f * direction[0] + a.x;
        b.y = radius * 2.0f * direction[1] + a.y;
        b.z = 0.0f;
        ok = Check_Path_Segment_With_Field_Jy(engine::modes::Land_Pathfinder(),
                                              &a, &b, field_128, &clear);
        *first_clear = ok ? 1 : 0;
    }

    a.x = position[0];
    a.y = position[1];
    a.z = 0.0f;
    b.y = a.y - dx * radius;
    b.x = a.x - neg_dy * radius;
    b.z = 0.0f;
    ok = Check_Path_Segment_With_Field_Jy(engine::modes::Land_Pathfinder(),
                                          &a, &b, field_128, &clear);
    if (!ok) {
        *second_clear = 0;
    } else if (*second_clear != 0) {
        a.z = 0.0f;
        a.y = (position[1] - dx * radius) - radius * direction[1];
        a.x = (position[0] - neg_dy * radius) - radius * direction[0];
        b.y = radius * 2.0f * direction[1] + a.y;
        b.x = a.x + radius * 2.0f * direction[0];
        b.z = 0.0f;
        ok = Check_Path_Segment_With_Field_Jy(engine::modes::Land_Pathfinder(),
                                              &a, &b, field_128, &clear);
        *second_clear = ok ? 1 : 0;
    }
}

// ---- 0x140615210: chunk writer for a record of seven dwords, a byte and a qword ----------
// Chunk 0x1e holds micro chunks 0x1f..0x25 (the seven dwords at +0x28..+0x40), 0x26 (the byte
// at +0x44) and, only when the qword at +0x48 is non-zero, micro chunk 0x27 (the qword). Every
// call is made and every result is ANDed in; the chunk ends with End_Chunk.
struct Record_Chunk_Jy {
    std::uint8_t unknown_00[0x28];
    std::uint32_t words_28[7];   // +0x28 .. +0x40
    std::uint8_t byte_44;        // +0x44
    std::uint64_t qword_48;      // +0x48 (written only when non-zero)
};
static_assert(offsetof(Record_Chunk_Jy, words_28) == 0x28);
static_assert(offsetof(Record_Chunk_Jy, byte_44) == 0x44);
static_assert(offsetof(Record_Chunk_Jy, qword_48) == 0x48);

// One micro chunk holding a single field: Begin_Micro_Chunk(id), Write, End_Micro_Chunk.
bool Write_Micro_Field_Jy(ChunkWriterClass* writer, std::uint8_t id, const void* source, std::int32_t bytes) {
    bool ok = writer->Begin_Micro_Chunk(id);
    ok = ok & writer->Write(source, bytes, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    return ok;
}

bool Write_Record_Chunk_Jy(Record_Chunk_Jy* record, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0x1e);
    for (std::uint32_t index = 0; index < 7; ++index) {
        ok = ok & Write_Micro_Field_Jy(writer, static_cast<std::uint8_t>(0x1f + index),
                                       &record->words_28[index], 4);
    }
    ok = ok & Write_Micro_Field_Jy(writer, 0x26, &record->byte_44, 1);
    if (record->qword_48 != 0) {
        ok = ok & Write_Micro_Field_Jy(writer, 0x27, &record->qword_48, 8);
    }
    return writer->End_Chunk() & ok;
}

// ---- 0x140695a40: chunk writer for an identity record -----------------------------------
// Chunk 0 holds micro chunk 0xd (the record's own address, 8 bytes), 0xc (the address + 0x10,
// or 0 for a null record, 8 bytes), 3, 4 and 5 (qwords at +0x28, +0x30, +0x38), 7 and 9 (dwords
// at +0x40 and +0x44), 10 (byte at +0x48), 0xb (dword from the sub record at +0x20, 0 when
// absent) and 0xf (dword at +0x54). The two identities are noted in the saved identity map
// right after their micro chunk is closed. Every call is made; returns the AND of all results.
struct Sub_Record_Identity_Jy {
    std::uint8_t unknown_000[0x11c];
    std::uint32_t value_11c;  // +0x11c
};
static_assert(offsetof(Sub_Record_Identity_Jy, value_11c) == 0x11c);

struct Identity_Record_Jy {
    std::uint8_t unknown_00[0x20];
    Sub_Record_Identity_Jy* sub_20;  // +0x20
    std::uint64_t qword_28;          // +0x28
    std::uint64_t qword_30;          // +0x30
    std::uint64_t qword_38;          // +0x38
    std::uint32_t dword_40;          // +0x40
    std::uint32_t dword_44;          // +0x44
    std::uint8_t byte_48;            // +0x48
    std::uint8_t unknown_49[0x54 - 0x49];
    std::uint32_t dword_54;          // +0x54
};
static_assert(offsetof(Identity_Record_Jy, sub_20) == 0x20);
static_assert(offsetof(Identity_Record_Jy, qword_28) == 0x28);
static_assert(offsetof(Identity_Record_Jy, dword_40) == 0x40);
static_assert(offsetof(Identity_Record_Jy, byte_48) == 0x48);
static_assert(offsetof(Identity_Record_Jy, dword_54) == 0x54);

bool Write_Identity_Record_Jy(Identity_Record_Jy* record, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    std::uint64_t saved = reinterpret_cast<std::uintptr_t>(record);
    ok = ok & Write_Micro_Field_Jy(writer, 0xd, &saved, 8);
    foundation::note_saved_identity(saved);
    saved = record == nullptr ? 0 : reinterpret_cast<std::uintptr_t>(record) + 0x10;
    ok = ok & Write_Micro_Field_Jy(writer, 0xc, &saved, 8);
    foundation::note_saved_identity(saved);
    ok = ok & Write_Micro_Field_Jy(writer, 3, &record->qword_28, 8);
    ok = ok & Write_Micro_Field_Jy(writer, 4, &record->qword_30, 8);
    ok = ok & Write_Micro_Field_Jy(writer, 5, &record->qword_38, 8);
    ok = ok & Write_Micro_Field_Jy(writer, 7, &record->dword_40, 4);
    ok = ok & Write_Micro_Field_Jy(writer, 9, &record->dword_44, 4);
    ok = ok & Write_Micro_Field_Jy(writer, 10, &record->byte_48, 1);
    std::uint32_t sub_value = 0;
    if (record->sub_20 != nullptr) sub_value = record->sub_20->value_11c;
    ok = ok & Write_Micro_Field_Jy(writer, 0xb, &sub_value, 4);
    ok = ok & Write_Micro_Field_Jy(writer, 0xf, &record->dword_54, 4);
    return writer->End_Chunk() & ok;
}


// ---- 0x1406b53d0: micro-chunk writer for a record with three four-dword groups -------------
// Notes the record's own address as a saved identity first, then writes micro chunks with no
// chunk around them: 4 (the address, 8 bytes), 0/1/2 (the three four-dword groups at +0x28,
// +0x38, +0x48, through leaf::Write_Four_Dwords_In_Micro_Chunk), 3 (dword at +0x58), 5 (+0x00),
// 6 (+0x04, +0x08), 7 (+0x0c, +0x10), 8 (+0x14), 9 (+0x18), 10 (+0x1c), 0xb (+0x20, +0x24).
// Every call is made; returns the AND of all results.
struct Four_Group_Record_Jy {
    std::uint32_t words_00[10];   // +0x00 .. +0x24
    std::uint32_t group_28[4];    // +0x28
    std::uint32_t group_38[4];    // +0x38
    std::uint32_t group_48[4];    // +0x48
    std::uint32_t dword_58;       // +0x58
};
static_assert(offsetof(Four_Group_Record_Jy, group_28) == 0x28);
static_assert(offsetof(Four_Group_Record_Jy, group_38) == 0x38);
static_assert(offsetof(Four_Group_Record_Jy, group_48) == 0x48);
static_assert(offsetof(Four_Group_Record_Jy, dword_58) == 0x58);

// One micro chunk holding two dwords: Begin_Micro_Chunk(id), Write, Write, End_Micro_Chunk.
bool Write_Micro_Pair_Jy(ChunkWriterClass* writer, std::uint8_t id, const std::uint32_t* first,
                         const std::uint32_t* second) {
    bool ok = writer->Begin_Micro_Chunk(id);
    ok = ok & writer->Write(first, 4, nullptr);
    ok = ok & writer->Write(second, 4, nullptr);
    ok = ok & writer->End_Micro_Chunk();
    return ok;
}

bool Write_Four_Group_Record_Jy(Four_Group_Record_Jy* record, ChunkWriterClass* writer) {
    std::uint64_t saved = reinterpret_cast<std::uintptr_t>(record);
    foundation::note_saved_identity(saved);
    bool ok = Write_Micro_Field_Jy(writer, 4, &saved, 8);
    ok = ok & leaf::Write_Four_Dwords_In_Micro_Chunk(writer, 0, record->group_28);
    ok = ok & leaf::Write_Four_Dwords_In_Micro_Chunk(writer, 1, record->group_38);
    ok = ok & leaf::Write_Four_Dwords_In_Micro_Chunk(writer, 2, record->group_48);
    ok = ok & Write_Micro_Field_Jy(writer, 3, &record->dword_58, 4);
    ok = ok & Write_Micro_Field_Jy(writer, 5, &record->words_00[0], 4);
    ok = ok & Write_Micro_Pair_Jy(writer, 6, &record->words_00[1], &record->words_00[2]);
    ok = ok & Write_Micro_Pair_Jy(writer, 7, &record->words_00[3], &record->words_00[4]);
    ok = ok & Write_Micro_Field_Jy(writer, 8, &record->words_00[5], 4);
    ok = ok & Write_Micro_Field_Jy(writer, 9, &record->words_00[6], 4);
    ok = ok & Write_Micro_Field_Jy(writer, 10, &record->words_00[7], 4);
    ok = ok & Write_Micro_Pair_Jy(writer, 0xb, &record->words_00[8], &record->words_00[9]);
    return ok;
}

}  // namespace

REIMPL_REPLACE(0x14051ed80, Rebuild_Identity_Buckets_Inline);
REIMPL_REPLACE(0x140539750, Write_Owner_Chunks);
REIMPL_REPLACE(0x140560600, Erase_Chain_Map_Range);
REIMPL_REPLACE(0x140562ab0, Read_Chunk_Groups_Jy);
REIMPL_REPLACE(0x140585970, Insert_Identity_Pair_Jy);
REIMPL_REPLACE(0x1405a9bf0, Median_Of_Key_Value_Jy);
REIMPL_REPLACE(0x1405a9e80, Median_Of_Value_Key_Jy);
REIMPL_REPLACE(0x1405c66a0, Test_Offset_Segments_Jy);
REIMPL_REPLACE(0x140615210, Write_Record_Chunk_Jy);
REIMPL_REPLACE(0x1406b53d0, Write_Four_Group_Record_Jy);
REIMPL_REPLACE(0x140695a40, Write_Identity_Record_Jy);
namespace leaf { bool Write_Four_Group_Record_MD_Entry(void* self, void* writer) { return ::Write_Four_Group_Record_Jy(static_cast<Four_Group_Record_Jy*>(self), static_cast<ChunkWriterClass*>(writer)); } }  // 0x1406b53d0
