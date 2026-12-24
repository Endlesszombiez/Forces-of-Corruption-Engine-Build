// Leaf group jv: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for these; the names describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"

#include <cstddef>
#include <cstdint>

// ---- Bucketed node list rehash (0x1400485a0) ---------------------------------------
// The map keeps every node of a doubly linked list (Next at +0x00, Prev at +0x08,
// signed key at +0x10) and a power-of-two array of bucket ranges (First, Last). Nodes
// are re-linked so that each bucket's nodes form one ascending run.

namespace {

struct Bucketed_Node {
    Bucketed_Node* Next;  // +0x00
    Bucketed_Node* Prev;  // +0x08
    std::int32_t Key;     // +0x10
};
static_assert(offsetof(Bucketed_Node, Key) == 0x10);

struct Bucket_Range {
    Bucketed_Node* First;  // +0x00
    Bucketed_Node* Last;   // +0x08
};
static_assert(sizeof(Bucket_Range) == 0x10);

struct Bucketed_Node_Map {
    std::uint8_t Unknown_00[0x08];
    Bucketed_Node* Head;            // +0x08 sentinel of the node list
    std::uint8_t Unknown_10[0x08];
    Bucket_Range* Buckets_First;    // +0x18
    Bucket_Range* Buckets_End;      // +0x20
    Bucket_Range* Buckets_Reserved; // +0x28 (set equal to the end)
    std::uint64_t Index_Mask;       // +0x30
    std::uint64_t Bucket_Count;     // +0x38
};
static_assert(offsetof(Bucketed_Node_Map, Head) == 0x08);
static_assert(offsetof(Bucketed_Node_Map, Buckets_First) == 0x18);
static_assert(offsetof(Bucketed_Node_Map, Buckets_End) == 0x20);
static_assert(offsetof(Bucketed_Node_Map, Index_Mask) == 0x30);
static_assert(offsetof(Bucketed_Node_Map, Bucket_Count) == 0x38);

// Bucket index of a key: (key ^ 0xdeadbeef) reduced modulo 0x7fffffff by the Schrage
// split (0x1f31d, 0x41a7, 0xb14), then masked with the bucket mask as a signed index.
std::uint64_t Bucketed_Index(std::uint32_t key, std::uint64_t mask) {
    const std::uint32_t u = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t split = (u % 0x1f31du) * 0x41a7u + (u / 0x1f31du) * static_cast<std::uint32_t>(-0xb14);
    std::int32_t value = static_cast<std::int32_t>(split);
    if (value < 0) {
        value = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 0x7fffffffu);
    }
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value)) & mask;
}

}  // namespace

// 0x1400485a0: re-buckets the node list of rcx (the map) for a requested bucket count rdx.
// The count becomes 2^(bsr(((rdx - 1) | 1)) + 1), so 0 gives 1. A request above 2^59 throws.
// Growing reallocates the ranges and fills them with the sentinel; otherwise the ranges are
// refilled. Nodes are then moved into bucket order.
void Rehash_Bucketed_Node_Map(void* object, std::uint64_t bucket_request) {
    auto* const map = static_cast<Bucketed_Node_Map*>(object);
    if (bucket_request > (std::uint64_t{1} << 59)) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800788));  // "invalid hash bucket count"
    }
    const std::uint64_t source = (bucket_request - 1) | 1;
    unsigned top = 63;
    while ((source >> top) == 0) {
        --top;
    }
    const std::uint64_t bucket_count = std::uint64_t{1} << ((top + 1) & 63);

    Bucketed_Node* const sentinel = map->Head;
    const std::uint64_t old_slots =
        static_cast<std::uint64_t>(reinterpret_cast<std::intptr_t>(map->Buckets_End) -
                                   reinterpret_cast<std::intptr_t>(map->Buckets_First)) >> 3;

    if (old_slots < bucket_count * 2) {
        if (bucket_count * 2 > 0x1fffffffffffffffull) {
            leaf::Throw_Bad_Array_New_Length_Entry();
        }
        const std::uint64_t bytes = bucket_count * 16;
        Bucket_Range* fresh = nullptr;
        if (bytes < 0x1000) {
            fresh = static_cast<Bucket_Range*>(reimpl::call<void*>(0x140769c58, bytes));
        } else {
            if (bytes + 0x27 <= bytes) {
                leaf::Throw_Bad_Array_New_Length_Entry();
            }
            void* const raw = reimpl::call<void*>(0x140769c58, bytes + 0x27);
            if (raw == nullptr) {
                reimpl::call<void>(0x1407711cc);
            }
            fresh = reinterpret_cast<Bucket_Range*>((reinterpret_cast<std::uintptr_t>(raw) + 0x27) &
                                                    ~std::uintptr_t{0x1f});
            reinterpret_cast<void**>(fresh)[-1] = raw;
        }
        if (old_slots != 0) {
            void* release = map->Buckets_First;
            std::uint64_t release_bytes = old_slots * 8;
            if (release_bytes > 0xfff) {
                release = reinterpret_cast<void**>(map->Buckets_First)[-1];
                release_bytes += 0x27;
                const std::uintptr_t gap = reinterpret_cast<std::uintptr_t>(map->Buckets_First) -
                                           reinterpret_cast<std::uintptr_t>(release);
                if (gap - 8 > 0x1f) {
                    reimpl::call<void>(0x1407711cc);
                }
            }
            reimpl::call<void>(0x140769c94, release, release_bytes);
        }
        Bucket_Range* const fresh_end = fresh + bucket_count;
        map->Buckets_First = fresh;
        map->Buckets_End = fresh_end;
        map->Buckets_Reserved = fresh_end;
        for (Bucket_Range* slot = fresh; slot != fresh_end; ++slot) {
            slot->First = sentinel;
            slot->Last = sentinel;
        }
    } else {
        Bucketed_Node* sentinel_copy = sentinel;
        leaf::Fill_Qwords_Alias_Checked_Entry(reinterpret_cast<std::uint64_t*>(map->Buckets_First),
                                                 reinterpret_cast<std::uint64_t*>(map->Buckets_End),
                                                 reinterpret_cast<const std::uint64_t*>(&sentinel_copy));
    }
    map->Index_Mask = bucket_count - 1;
    map->Bucket_Count = bucket_count;

    // Re-link every node. "current" walks the list from the first real node; a node whose
    // bucket is empty becomes its run, a node below the run's last key is inserted in key
    // order (searching backward), and a node at or above it is appended after the last.
    Bucketed_Node* current = sentinel->Next;
    for (;;) {
        Bucket_Range* bucket = nullptr;
        std::uint32_t key = 0;
        Bucketed_Node* following = nullptr;
        for (;;) {
            if (current == sentinel) {
                return;
            }
            key = static_cast<std::uint32_t>(current->Key);
            following = current->Next;
            bucket = &map->Buckets_First[Bucketed_Index(key, map->Index_Mask)];
            if (bucket->First != sentinel) {
                break;
            }
            bucket->First = current;
            bucket->Last = current;
            current = following;
        }

        if (static_cast<std::int32_t>(key) < bucket->Last->Key) {
            // Search backward from the last node for the insertion point.
            Bucketed_Node* candidate = bucket->Last;
            bool moved_to_front = false;
            do {
                if (bucket->First == candidate) {
                    // X becomes the first node of the run.
                    Bucketed_Node* const prev = current->Prev;
                    prev->Next = following;
                    Bucketed_Node* const moved_prev_slot = following->Prev;  // X
                    moved_prev_slot->Next = candidate;
                    Bucketed_Node* const before_first = candidate->Prev;
                    before_first->Next = current;
                    candidate->Prev = moved_prev_slot;
                    following->Prev = prev;
                    current->Prev = before_first;
                    bucket->First = current;
                    moved_to_front = true;
                    break;
                }
                candidate = candidate->Prev;
            } while (static_cast<std::int32_t>(key) < candidate->Key);
            if (moved_to_front) {
                current = following;
                continue;
            }
            // Insert X after candidate.
            Bucketed_Node* const successor = candidate->Next;
            Bucketed_Node* const prev = current->Prev;
            prev->Next = following;
            Bucketed_Node* const x_slot = following->Prev;  // X
            x_slot->Next = successor;
            Bucketed_Node* const before_successor = successor->Prev;
            before_successor->Next = current;
            successor->Prev = x_slot;
            following->Prev = prev;
            current->Prev = before_successor;
            current = following;
            continue;
        }

        // Append after the bucket's last node when that is not already the next node.
        Bucketed_Node* const after_last = bucket->Last->Next;
        if (after_last != current) {
            Bucketed_Node* const prev = current->Prev;
            prev->Next = following;
            Bucketed_Node* const x_slot = following->Prev;  // X
            x_slot->Next = after_last;
            Bucketed_Node* const last_before = after_last->Prev;
            last_before->Next = current;
            after_last->Prev = x_slot;
            following->Prev = prev;
            current->Prev = last_before;
        }
        bucket->Last = current;
        current = following;
    }
}

REIMPL_REPLACE(0x1400485a0, Rehash_Bucketed_Node_Map);

// ---- Heap of 28-byte records keyed by a float (0x14016c810) -----------------------
// Records are 0x1c bytes: two words, six dwords, the last dword at +0x18 is a float key.
// The routine is a make-heap over [first, last) in the max-heap order of the key: a hole
// sifts down along the larger child, then the value climbs until the parent's key is not
// below the value's key.

struct Keyed_Record {
    std::uint16_t Tag_00;    // +0x00
    std::uint16_t Tag_02;    // +0x02
    std::uint32_t Field_04;  // +0x04
    std::uint32_t Field_08;  // +0x08
    std::uint32_t Field_0c;  // +0x0c
    std::uint32_t Field_10;  // +0x10
    std::uint32_t Field_14;  // +0x14
    float Key_18;            // +0x18
};
static_assert(sizeof(Keyed_Record) == 0x1c);

// 0x14016c810: make-heap over the records [rcx, rdx). A right child is chosen when it is not
// greater than the left one (comiss with cmovbe: NaN also chooses the right child).
void Make_Heap_By_Keyed_Record(void* begin, void* end) {
    auto* const first = static_cast<Keyed_Record*>(begin);
    auto* const last = static_cast<Keyed_Record*>(end);
    const std::ptrdiff_t count = last - first;
    const std::ptrdiff_t bottom = (count - 1) >> 1;
    std::ptrdiff_t parent = count >> 1;
    if (parent <= 0) {
        return;
    }
    do {
        --parent;
        const Keyed_Record value = first[parent];
        std::ptrdiff_t hole = parent;
        while (hole < bottom) {
            const std::ptrdiff_t left = hole * 2 + 1;
            const std::ptrdiff_t right = left + 1;
            const std::ptrdiff_t child = !(first[right].Key_18 > first[left].Key_18) ? right : left;
            first[hole] = first[child];
            hole = child;
        }
        if (hole == bottom && (count & 1) == 0) {
            first[hole] = first[count - 1];
            hole = count - 1;
        }
        while (parent < hole) {
            const std::ptrdiff_t up = (hole - 1) >> 1;
            if (first[up].Key_18 <= value.Key_18) {
                break;
            }
            first[hole] = first[up];
            hole = up;
        }
        first[hole] = value;
    } while (parent > 0);
}

REIMPL_REPLACE(0x14016c810, Make_Heap_By_Keyed_Record);

namespace leaf {

void Rehash_Bucketed_Node_Map_Entry(void* object, std::uint64_t bucket_request) {
    Rehash_Bucketed_Node_Map(object, bucket_request);
}

void Make_Heap_By_Keyed_Record_Entry(void* begin, void* end) {
    Make_Heap_By_Keyed_Record(begin, end);
}

}  // namespace leaf
