// Leaf group jq: ready-retry routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/core/camera_signal_trace.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// Bucket index of a dword key in a hashed map: (key ^ 0xdeadbeef) with the sign bit
// cleared, one Park-Miller step (a = 16807, m = 2^31 - 1) by Schrage's method
// (q = 127773, r = 2836), then masked with the bucket mask. The original divides by q
// with a magic multiply; that gives the plain quotient for every 31-bit input.
std::uint64_t Dword_Key_Bucket_Index(std::uint64_t mask, std::int32_t key) {
    const std::uint32_t seed = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = seed / 0x1f31du;
    const std::uint32_t remainder = seed % 0x1f31du;
    std::int32_t hash = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (hash < 0) hash += 0x7fffffff;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & mask;
}

// ---- 0x1402c07e0: erases the node of a dword key from a hashed map ------------------
// Buckets are {first, last} node pairs; nodes inside a bucket are sorted by key. The
// map's node list has a sentinel head at +0x08 and a count at +0x10.
struct Int_Key_Node_JQ;

struct Int_Key_Bucket_JQ {
    Int_Key_Node_JQ* First;
    Int_Key_Node_JQ* Last;
};
static_assert(sizeof(Int_Key_Bucket_JQ) == 0x10);

struct Int_Key_Node_JQ {
    Int_Key_Node_JQ* Next;         // +0x00
    Int_Key_Node_JQ* Prev;         // +0x08
    std::int32_t Key;              // +0x10
    std::uint8_t Unknown_14[0xc];  // +0x14..+0x1f (not read here)
};
static_assert(offsetof(Int_Key_Node_JQ, Key) == 0x10);
static_assert(sizeof(Int_Key_Node_JQ) == 0x20);

struct Int_Key_Map_JQ {
    std::uint8_t Pad_00[8];
    Int_Key_Node_JQ* Sentinel_08;   // +0x08 head sentinel of the node list
    std::uint64_t Count_10;         // +0x10
    Int_Key_Bucket_JQ* Buckets_18;  // +0x18
    std::uint8_t Pad_20[0x10];
    std::uint64_t Mask_30;          // +0x30
};
static_assert(offsetof(Int_Key_Map_JQ, Sentinel_08) == 0x08);
static_assert(offsetof(Int_Key_Map_JQ, Count_10) == 0x10);
static_assert(offsetof(Int_Key_Map_JQ, Buckets_18) == 0x18);
static_assert(offsetof(Int_Key_Map_JQ, Mask_30) == 0x30);

// Returns 1 when the key was found and its node freed, 0 otherwise.
std::uint32_t Erase_Dword_Key_Node(void* self, const std::int32_t* key_pointer) {
    auto* map = static_cast<Int_Key_Map_JQ*>(self);
    const std::int32_t key = *key_pointer;
    Int_Key_Bucket_JQ* bucket = &map->Buckets_18[Dword_Key_Bucket_Index(map->Mask_30, key)];
    Int_Key_Node_JQ* const sentinel = map->Sentinel_08;

    // Search from the bucket's last node backwards: the bucket is sorted by key.
    Int_Key_Node_JQ* node = bucket->Last;
    if (node == sentinel) return 0;
    if (node->Key > key) {
        for (;;) {
            if (node == bucket->First) return 0;
            node = node->Prev;
            if (!(key < node->Key)) break;
        }
    }
    if (node->Key < key) return 0;

    // Keep the bucket ends pointing at the right nodes (the sentinel when it empties).
    if (bucket->Last == node) {
        if (bucket->First == node) {
            bucket->First = sentinel;
            bucket->Last = sentinel;
        } else {
            bucket->Last = node->Prev;
        }
    } else if (bucket->First == node) {
        bucket->First = node->Next;
    }

    --map->Count_10;
    Int_Key_Node_JQ* const next = node->Next;
    Int_Key_Node_JQ* const prev = node->Prev;
    prev->Next = next;
    next->Prev = prev;
    game_stl::Game_Delete(node,0x20);
    return 1;
}

// ---- 0x1402408c0: looks a dword key up in the owner's map and detaches the found object ----
// The owner holds a flag byte at +0x08 (set once a key is found) and the map at +0x10.
struct Dword_Owner_JQ {
    std::uint8_t Pad_00[8];
    std::uint8_t Flag_08;  // set to 1 when the key is found
    std::uint8_t Pad_09[7];
    void* Map_10;          // hashed identity map keyed by dword
};
static_assert(offsetof(Dword_Owner_JQ, Flag_08) == 0x08);
static_assert(offsetof(Dword_Owner_JQ, Map_10) == 0x10);

struct Dword_Map_Head_JQ {
    std::uint8_t Pad_00[8];
    void* Sentinel_08;  // the map's end sentinel
};
static_assert(offsetof(Dword_Map_Head_JQ, Sentinel_08) == 0x08);

struct Dword_Node_Value_JQ {
    std::uint8_t Pad_00[0x18];
    void* Value_18;  // the object the node holds
};
static_assert(offsetof(Dword_Node_Value_JQ, Value_18) == 0x18);

// The original passes the key by address (the stack copy of its dword argument).
bool Find_Dword_Key_And_Detach(void* self, std::uint32_t key, void* object) {
    const auto trace = camera_signal_trace::Capture(self, key);
    camera_signal_trace::Write(trace, "detach-entry", object);
    auto* owner = static_cast<Dword_Owner_JQ*>(self);
    if (owner->Map_10 == nullptr) {
        camera_signal_trace::Write(trace, "detach-no-table", object);
        return false;
    }
    auto* map = static_cast<Dword_Map_Head_JQ*>(owner->Map_10);
    std::uint32_t key_copy = key;
    void* found = nullptr;
    leaf::Find_Node_By_Dword_Key_JK(map, &found, &key_copy);
    if (found == map->Sentinel_08) {
        camera_signal_trace::Write(trace, "detach-no-signal", object);
        return false;
    }
    owner->Flag_08 = 1;
    auto* node = static_cast<Dword_Node_Value_JQ*>(found);
    void* const removed = leaf::Detach_Intrusive_Membership_BP(node->Value_18, object);
    camera_signal_trace::Write(trace, "detach-return", object, found, reinterpret_cast<std::uintptr_t>(removed));
    return removed != nullptr;
}

// ---- 0x14025fab0: destroys the global object range and empties it ------------------------
// Begin and end of the range are globals; each object is 0xa0 bytes. The original sets the
// end global to the begin global in both branches.


}  // namespace

namespace leaf {

// 0x1402396e0: clears two game strings and two fields of a record. The original tidies the
// string at +0x20 first, then the one at +0x00.
struct Two_String_Record_JQ {
    statics::GameString Text_00;
    statics::GameString Text_20;
    std::uint64_t Qword_40;
    std::uint8_t Byte_48;
};
static_assert(offsetof(Two_String_Record_JQ, Text_20) == 0x20);
static_assert(offsetof(Two_String_Record_JQ, Qword_40) == 0x40);
static_assert(offsetof(Two_String_Record_JQ, Byte_48) == 0x48);



}  // namespace leaf

// ---- Registrations -------------------------------------------------------------------

REIMPL_REPLACE(0x1402c07e0, Erase_Dword_Key_Node);
REIMPL_REPLACE(0x1402408c0, Find_Dword_Key_And_Detach);
namespace leaf { bool Find_Dword_Key_And_Detach_Entry(void* self, std::uint32_t key, void* object) { return Find_Dword_Key_And_Detach(self, key, object); } }  // 0x1402408c0

namespace leaf { std::uint32_t Erase_Dword_Key_Node_Entry(void* self,const std::int32_t* key){return Erase_Dword_Key_Node(self,key);} }
