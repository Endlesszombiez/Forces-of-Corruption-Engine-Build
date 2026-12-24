// Leaf group jh (second file): sibling clones of identity-map, vector and
// behavior routines. Same instruction shapes as the recovered siblings; the
// differences (free sizes, node sizes, callees, offsets) are noted per function.

#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include <bit>
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

namespace {

// ---- 0x14067db30 and 0x14067dd00 -------------------------------------------
// Siblings 0x1400db820 (erase_identity_range) and 0x1400db9f0
// (clear_identity_map) for identity-map nodes of 0x58 bytes instead of 0x20.
// The original frees each node with the sized delete 0x140769c94 and the node
// size in edx; the sibling's FreeNode goes through 0x1407864b8 instead, so the
// free is written out here.
void Free_Identity_Node_58(foundation::IdentityNode* node) {
    reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::uint64_t{0x58});
}

// Schrage hash of the key, the same as foundation's HashWord.
std::int32_t Identity_Hash_Word(std::uint64_t key) {
    const std::uint32_t x = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::int64_t word = static_cast<std::int64_t>(x % 127773u) * 16807 -
                              static_cast<std::int64_t>(x / 127773u) * 2836;
    std::int64_t adjusted = word;
    if (word < 0) adjusted = word + 0x7fffffff;
    return static_cast<std::int32_t>(adjusted);
}

std::uint64_t Identity_Bucket_Index(foundation::IdentityMap* map, std::uint64_t key) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(Identity_Hash_Word(key))) & map->mask;
}

// Erases [first, last) from the map and returns last (same algorithm as the
// recovered erase_identity_range; only the node size differs).
foundation::IdentityNode* Erase_Identity_Range_58(foundation::IdentityMap* map, foundation::IdentityNode* first,
                                                  foundation::IdentityNode* last) {
    using foundation::IdentityBucket;
    using foundation::IdentityNode;
    if (first == last) return last;
    IdentityBucket* bucket_base = map->buckets;
    IdentityNode* predecessor = first->previous;
    IdentityNode* sentinel = map->sentinel;
    IdentityBucket* bucket = &bucket_base[Identity_Bucket_Index(map, first->key)];
    IdentityNode* original_first = bucket->first;
    IdentityNode* bucket_last = bucket->last;
    IdentityNode* node = first;
    IdentityNode* next;
    for (;;) {
        IdentityNode* removed = node;
        next = node->next;
        Free_Identity_Node_58(removed);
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
        bucket = &bucket_base[Identity_Bucket_Index(map, next->key)];
        bucket_last = bucket->last;
        for (;;) {
            IdentityNode* removed = next;
            next = next->next;
            Free_Identity_Node_58(removed);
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
REIMPL_REPLACE(0x14067db30, Erase_Identity_Range_58);

// 0x14067dd00: clear_identity_map for the 0x58-byte nodes. A small count takes
// the range erase (tail jump to 0x14067db30, so its result is returned).
// Otherwise every node is freed, the sentinel is reset, and the bucket storage
// is refilled with the sentinel pointer; the sentinel is then returned (rax
// still holds it at the ret). The empty-map path returns the caller's rax in
// the original, so nullptr is returned there.
foundation::IdentityNode* Clear_Identity_Map_58(foundation::IdentityMap* map) {
    using foundation::IdentityNode;
    if (map->count == 0) return nullptr;
    if (map->count < (map->bucket_count >> 3)) {
        return Erase_Identity_Range_58(map, map->sentinel->next, map->sentinel);
    }
    IdentityNode* sentinel = map->sentinel;
    sentinel->previous->next = nullptr;
    IdentityNode* node = sentinel->next;
    while (node != nullptr) {
        IdentityNode* next = node->next;
        Free_Identity_Node_58(node);
        node = next;
    }
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    map->count = 0;

    // Refill the bucket storage with the sentinel in (end - begin + 7) >> 3
    // eight-byte slots (0 when end < begin).
    const auto begin = reinterpret_cast<std::uintptr_t>(map->buckets);
    const auto end = reinterpret_cast<std::uintptr_t>(map->buckets_end);
    const std::uint64_t slots = begin > end ? 0 : (end - begin + 7) >> 3;
    const auto value = reinterpret_cast<std::uintptr_t>(sentinel);
    for (std::uint64_t i = 0; i < slots; ++i) {
        std::memcpy(reinterpret_cast<unsigned char*>(begin) + i * 8, &value, 8);
    }
    return sentinel;
}
REIMPL_REPLACE(0x14067dd00, Clear_Identity_Map_58);

// ---- 0x140690ce0 -----------------------------------------------------------
// Sibling of 0x14059fab0 (Tidy_Two_Buffer_Vectors). Same two byte vectors; the
// alignment masks are ~3 for the vector at +0x18 (sibling ~0x1f) and ~7 for the
// vector at +0 (sibling ~0xf).
struct TwoByteVectorsAlt {
    std::uint8_t* First00;
    std::uint8_t* Last08;
    std::uint8_t* End10;
    std::uint8_t* First18;
    std::uint8_t* Last20;
    std::uint8_t* End28;
};
static_assert(offsetof(TwoByteVectorsAlt, First18) == 0x18);
static_assert(offsetof(TwoByteVectorsAlt, End28) == 0x28);

void Tidy_Two_Byte_Vectors_Masked(TwoByteVectorsAlt* vectors) {
    if (vectors->First18 != nullptr) {
        const std::uint64_t bytes =
            (reinterpret_cast<std::uintptr_t>(vectors->End28) - reinterpret_cast<std::uintptr_t>(vectors->First18)) &
            ~std::uintptr_t{3};
        game_stl::Deallocate_Bytes(vectors->First18, bytes);
        vectors->First18 = nullptr;
        vectors->Last20 = nullptr;
        vectors->End28 = nullptr;
    }
    if (vectors->First00 != nullptr) {
        const std::uint64_t bytes =
            (reinterpret_cast<std::uintptr_t>(vectors->End10) - reinterpret_cast<std::uintptr_t>(vectors->First00)) &
            ~std::uintptr_t{7};
        game_stl::Deallocate_Bytes(vectors->First00, bytes);
        vectors->First00 = nullptr;
        vectors->Last08 = nullptr;
        vectors->End10 = nullptr;
    }
}
REIMPL_REPLACE(0x140690ce0, Tidy_Two_Byte_Vectors_Masked);

// ---- 0x14072a880 -----------------------------------------------------------
// Sibling of 0x1400c3c60 (Assign_Storage_Record50). Same 0x50-byte element
// vector; each old element is destroyed through 0x1407294d0 (not 0x1401cb250).
struct Record50Alt {
    std::uint8_t Unknown00[0x50];
};
static_assert(sizeof(Record50Alt) == 0x50);

void Assign_Storage_Record50_Via_7294d0(game_stl::Vector<Record50Alt>* vector, Record50Alt* first,
                                        std::uint64_t count, std::uint64_t capacity) {
    auto* old_first = vector->First;
    if (old_first != nullptr) {
        // The original captures Last before any Release callback can change it.
        auto* old_last = vector->Last;
        for (Record50Alt* record = old_first; record != old_last; ++record) {
            leaf::Destroy_Marshaller_Record_RD(static_cast<void*>(record));
        }
        // Reload storage bounds after callbacks; there is no second null gate.
        auto* storage = vector->First;
        const auto delta = reinterpret_cast<std::uintptr_t>(vector->End) - reinterpret_cast<std::uintptr_t>(storage);
        const auto old_capacity = static_cast<std::uint64_t>(std::bit_cast<std::int64_t>(delta) / 80);
        game_stl::Deallocate_Bytes(storage, old_capacity * 80);
    }
    // LEA/SHL in the original wraps address arithmetic to 64 bits.
    const auto start = reinterpret_cast<std::uintptr_t>(first);
    vector->First = first;
    vector->Last = reinterpret_cast<Record50Alt*>(start + count * 80);
    vector->End = reinterpret_cast<Record50Alt*>(start + capacity * 80);
}
REIMPL_REPLACE(0x14072a880, Assign_Storage_Record50_Via_7294d0);

// ---- 0x140635180 ------------------------------------------------------------
// HolsterWeaponBehaviorClass vtable slot 13 (argument taken; not declared in
// the class). Same body as the slot-9 Attach_To_Object (0x1406355c0), but the
// base step calls 0x14001fa90 (the empty routine) instead of the base attach.
struct HolsterSlot13Owner {
    std::uint8_t Unknown00[0x40];
    std::int32_t Unknown40;
    std::uint8_t Unknown44[0x0c];
    bool Unknown50;
};
static_assert(offsetof(HolsterSlot13Owner, Unknown40) == 0x40);
static_assert(offsetof(HolsterSlot13Owner, Unknown50) == 0x50);

void Holster_Slot13_Attach(void* self_void, void* object) {
    if (object == nullptr) return;
    auto* self = static_cast<HolsterSlot13Owner*>(self_void);
    // 0x14001fa90(self, object): empty routine, omitted.
    auto* object_bytes = static_cast<std::uint8_t*>(object);
    void* link = *reinterpret_cast<void**>(object_bytes + 0x2a0);
    if (link != nullptr) {
        void* world = game::Get_Hierarchy_Model(link);
        if (world != nullptr) {
            auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
            const char* name = reinterpret_cast<std::string*>(data + 0x2298)->c_str();
            self->Unknown40 = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(world, name));
            if (self->Unknown40 < 0) self->Unknown40 = -1;
        }
    }
    link = *reinterpret_cast<void**>(object_bytes + 0x2a0);
    if (self->Unknown40 >= 0 && link != nullptr) {
        void* world = game::Get_Hierarchy_Model(link);
        if (world != nullptr) {
            auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
            const float a = *reinterpret_cast<float*>(data + 0x22c8);
            const float b = *reinterpret_cast<float*>(data + 0x22c4);
            const float c = *reinterpret_cast<float*>(data + 0x22cc);
            const float zero = 0.0f;
            const float x1 = (((a * zero) + b) + (c * zero)) + zero;
            const float x2 = (((b * zero) + a) + (c * zero)) + zero;
            const float x3 = (((a * zero) + (b * zero)) + c) + zero;
            float matrix[12] = {1.0f, 0.0f, 0.0f, x1, 0.0f, 1.0f, 0.0f, x2, 0.0f, 0.0f, 1.0f, x3};
            leaf::Set_Bit1_Of_Byte_At(world, self->Unknown40, true);
            leaf::Store_Record_And_Set_Flag20(world, self->Unknown40, matrix);
            leaf::Stop_Object_State_Sounds_BT(object, 0.0f);
            self->Unknown50 = false;
        }
    }
}
REIMPL_REPLACE(0x140635180, Holster_Slot13_Attach);

}  // namespace

namespace leaf { void Tidy_Two_Byte_Vectors_Masked_KN_Entry(void* self) { Tidy_Two_Byte_Vectors_Masked(static_cast<TwoByteVectorsAlt*>(self)); } }  // 0x140690ce0
namespace leaf {
void Adopt_Marshaller_Record_Storage_Entry(void* self, void* first, std::uint64_t count, std::uint64_t capacity) {
    Assign_Storage_Record50_Via_7294d0(static_cast<game_stl::Vector<Record50Alt>*>(self), static_cast<Record50Alt*>(first), count, capacity);
}
}
