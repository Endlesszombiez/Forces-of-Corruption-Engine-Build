#include <cstring>
// Leaf group jr: ready-retry routines (see src/game/leaf/READY_ROUND.txt). Original names
// are unknown for all of them; the names here describe the behaviour. REPORT.txt lists the
// addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

// CRC-32 of a byte range (0x140215a30, game/crc32.cpp).
namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// ---- Shared hash-bucket lookup --------------------------------------------------
// Buckets are {first, last} node pairs. Nodes are chained through ListNode, and the
// lookups walk from a bucket's last node towards its first through Prev (+0x08).

struct Hash_Bucket {
    game_stl::ListNode* First;
    game_stl::ListNode* Last;
};
static_assert(sizeof(Hash_Bucket) == 0x10);

// Bucket of a 32-bit key: Park-Miller Schrage step on (key ^ 0xdeadbeef) & 0x7fffffff, the
// result folded to non-negative, then masked by the bucket count.
std::uint64_t Bucket_Slot(std::uint32_t key, std::uint64_t mask) {
    const std::uint32_t x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t word = (x % 127773u) * 16807u - (x / 127773u) * 2836u;
    const std::int32_t signed_word = static_cast<std::int32_t>(word);
    const std::int32_t index =
        signed_word < 0 ? static_cast<std::int32_t>(word + 0x7fffffffu) : signed_word;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(index)) & mask;
}

// Searches one bucket for the node whose key equals `key`. Returns `sentinel` when the key is
// absent. Node keys are compared as Key (unsigned for the 0x140328370 map, signed for the
// 0x14041a8d0 map), which is the only difference between the two original loops.
template <class Node, class Key>
game_stl::ListNode* Find_In_Bucket(game_stl::ListNode* sentinel, const Hash_Bucket* bucket, Key key) {
    game_stl::ListNode* const first = bucket->First;
    game_stl::ListNode* node = bucket->Last;
    if (node == sentinel) return sentinel;
    if (static_cast<Key>(reinterpret_cast<Node*>(node)->Key_10) > key) {
        do {
            if (node == first) return sentinel;
            node = node->Prev;
        } while (key < static_cast<Key>(reinterpret_cast<Node*>(node)->Key_10));
    }
    if (static_cast<Key>(reinterpret_cast<Node*>(node)->Key_10) < key) return sentinel;
    return node != nullptr ? node : sentinel;
}

// ---- 0x140328370: name -> 64-bit value ---------------------------------------------

struct Named_Value_Node {
    game_stl::ListNode Link;      // +0x00 (Next, Prev)
    std::uint32_t Key_10;         // +0x10 CRC-32 of the name
    std::uint32_t Unknown_14;     // +0x14
    std::uint64_t Value_18;       // +0x18
};
static_assert(offsetof(Named_Value_Node, Key_10) == 0x10);
static_assert(offsetof(Named_Value_Node, Value_18) == 0x18);
static_assert(sizeof(Named_Value_Node) == 0x20);

struct Named_Value_Map {
    std::uint8_t Unknown_00[0x68];
    game_stl::ListNode* Sentinel_68;     // list end pointer that bucket ends compare against
    std::uint8_t Unknown_70[0x8];
    Hash_Bucket* Buckets_78;
    std::uint8_t Unknown_80[0x10];
    std::uint64_t Bucket_Mask_90;
};
static_assert(offsetof(Named_Value_Map, Sentinel_68) == 0x68);
static_assert(offsetof(Named_Value_Map, Buckets_78) == 0x78);
static_assert(offsetof(Named_Value_Map, Bucket_Mask_90) == 0x90);

// Value stored under the CRC of the name (length = low dword of the string size), or 0.
std::uint64_t Find_Named_Value_By_Crc(Named_Value_Map* self, const statics::GameString* name) {
    const std::uint32_t crc =
        game::crc32_bytes(name->c_str(), static_cast<std::uint32_t>(name->Size), 0u);
    game_stl::ListNode* const sentinel = self->Sentinel_68;
    const Hash_Bucket* const bucket = &self->Buckets_78[Bucket_Slot(crc, self->Bucket_Mask_90)];
    game_stl::ListNode* const node = Find_In_Bucket<Named_Value_Node, std::uint32_t>(sentinel, bucket, crc);
    if (node == sentinel) return 0;
    return reinterpret_cast<Named_Value_Node*>(node)->Value_18;
}

// ---- 0x14041a8d0: signed 32-bit key -> three dwords ----------------------------------

struct Triple_Node {
    game_stl::ListNode Link;      // +0x00
    std::int32_t Key_10;          // +0x10
    std::uint32_t Triple_14[3];   // +0x14..0x1b
};
static_assert(offsetof(Triple_Node, Key_10) == 0x10);
static_assert(offsetof(Triple_Node, Triple_14) == 0x14);
static_assert(sizeof(Triple_Node) == 0x20);

struct Triple_Map {
    std::uint8_t Unknown_00[0x108];
    game_stl::ListNode* Sentinel_108;
    std::uint8_t Unknown_110[0x8];
    Hash_Bucket* Buckets_118;
    std::uint8_t Unknown_120[0x10];
    std::uint64_t Bucket_Mask_130;
};
static_assert(offsetof(Triple_Map, Sentinel_108) == 0x108);
static_assert(offsetof(Triple_Map, Buckets_118) == 0x118);
static_assert(offsetof(Triple_Map, Bucket_Mask_130) == 0x130);

struct Keyed_Object_41a8d0 {
    std::uint8_t Unknown_00[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(Keyed_Object_41a8d0, Key_50) == 0x50);

// Copies the three dwords of the node with key `object->Key_50`; false when absent or null.
bool Find_Triple_By_Key(Triple_Map* self, const Keyed_Object_41a8d0* object, std::uint32_t* out) {
    if (object == nullptr) return false;
    const std::int32_t key = object->Key_50;
    game_stl::ListNode* const sentinel = self->Sentinel_108;
    const Hash_Bucket* const bucket = &self->Buckets_118[Bucket_Slot(static_cast<std::uint32_t>(key), self->Bucket_Mask_130)];
    game_stl::ListNode* const node = Find_In_Bucket<Triple_Node, std::int32_t>(sentinel, bucket, key);
    if (node == sentinel) return false;
    const auto* found = reinterpret_cast<const Triple_Node*>(node);
    out[0] = found->Triple_14[0];
    out[1] = found->Triple_14[1];
    out[2] = found->Triple_14[2];
    return true;
}

// ---- Record copies (0x14040d880, 0x14040ade0, 0x14037e2e0) -------------------------

// 0x64-byte record copied field by field by 0x14040d880 and 0x14040ade0 (no padding).
struct Record_64 {
    std::uint32_t Words_00[10];   // 0x00..0x27
    std::uint32_t Dwords_28[4];   // 0x28..0x37: two qwords, kept as dwords so the layout has no padding
    std::uint32_t Words_38[9];    // 0x38..0x5b
    std::uint8_t Bytes_5c[8];     // 0x5c..0x63
};
static_assert(offsetof(Record_64, Dwords_28) == 0x28);
static_assert(offsetof(Record_64, Words_38) == 0x38);
static_assert(offsetof(Record_64, Bytes_5c) == 0x5c);
static_assert(sizeof(Record_64) == 0x64);

// Assigns one 0x64-byte record and returns the destination (0x14040d880).
Record_64* Copy_Record_64(Record_64* dst, const Record_64* src) {
    *dst = *src;
    return dst;
}

// Records of 0x68 bytes; only the 0x64-byte body is copied.
struct Record_68 {
    Record_64 Body;
    std::uint32_t Padding_64;
};
static_assert(sizeof(Record_68) == 0x68);

// Copies the bodies of the records in [first, last) to dest and returns the end of the
// destination range (0x14040ade0).
Record_68* Copy_Record_64_Range(const Record_68* first, const Record_68* last, Record_68* dest) {
    for (; first != last; ++first, ++dest) dest->Body = first->Body;
    return dest;
}

// 0x74-byte record: four dwords, four dwords, then 21 dwords (0x14037e2e0 copies it in
// three steps, the middle one through 0x1401f9320, which is a bit copy of four dwords).
struct Record_74 {
    std::uint32_t Words_00[4];
    std::uint32_t Words_10[4];
    std::uint32_t Words_20[21];
};
static_assert(sizeof(Record_74) == 0x74);

Record_74* Copy_Record_74(Record_74* dst, const Record_74* src) {
    // The original, including its four-word helper, transfers one DWORD at a
    // time in ascending order. Stage each word separately to retain overlaps.
    auto* out = reinterpret_cast<std::uint8_t*>(dst);
    auto* in = reinterpret_cast<const std::uint8_t*>(src);
    for (std::size_t offset = 0; offset < sizeof(Record_74); offset += sizeof(std::uint32_t)) {
        std::uint32_t word;
        std::memcpy(&word, in + offset, sizeof(word));
        std::memcpy(out + offset, &word, sizeof(word));
    }
    return dst;
}

// ---- 0x140469ff0: chunk block of a text and a dword pair --------------------------

struct Text_Pair_Block {
    std::uint8_t Unknown_000[0x420];
    statics::GameString* Text_420;     // +0x420, null when absent
    std::uint8_t Unknown_428[0x10];
    std::int32_t Value_438;            // +0x438, written as four bytes
    std::uint8_t Unknown_43c[0x10];
    std::int32_t Pair_44c[2];          // +0x44c, saved by foundation::save_dword_pair
};
static_assert(offsetof(Text_Pair_Block, Text_420) == 0x420);
static_assert(offsetof(Text_Pair_Block, Value_438) == 0x438);
static_assert(offsetof(Text_Pair_Block, Pair_44c) == 0x44c);

// Writes the block into the open chunk writer. Every call is made even after a failure; the
// result is the AND of all of them (micro chunks 0, 2 and the pair id 1).
bool Write_Text_And_Pair_Block(Text_Pair_Block* self, ChunkWriterClass* writer) {
    if (writer == nullptr) return false;
    const bool begin_first = writer->Begin_Micro_Chunk(0);
    const bool wrote_value = writer->Write(&self->Value_438, 4, nullptr);
    const bool end_first = writer->End_Micro_Chunk();
    const bool saved_pair = foundation::save_dword_pair(self->Pair_44c, writer, 1);
    bool result = begin_first & wrote_value & end_first & saved_pair;
    if (self->Text_420 != nullptr) {
        const bool begin_text = writer->Begin_Micro_Chunk(2);
        const bool wrote_text = writer->Write_String(self->Text_420->c_str(), nullptr);
        const bool end_text = writer->End_Micro_Chunk();
        result = result & begin_text & wrote_text & end_text;
    }
    return result;
}

// ---- 0x140477ab0: intersection of two keys' masks, then best subset ---------------

// Looks up the masks of `third` and `second` (third first, as the original), ANDs them and
// tail-jumps to Find_Best_Mask_Value; its rax is the result.
std::int32_t Find_Mask_Intersection_Value(void* self, std::uint32_t second, std::uint32_t third) {
    const std::uint32_t third_mask = leaf::Find_I32_Value_By_Key_JL(self, third);
    const std::uint32_t second_mask = leaf::Find_I32_Value_By_Key_JL(self, second);
    return leaf::Find_Best_Mask_Value(self, second_mask & third_mask);
}

// ---- 0x1404779e0: best subset mask over the list of masks --------------------------

struct Keyed_Part_1688 {
    std::uint8_t Unknown_0000[0x1688];
    std::uint32_t Key_1688;
};
static_assert(offsetof(Keyed_Part_1688, Key_1688) == 0x1688);

struct Owner_298 {
    std::uint8_t Unknown_0000[0x298];
    Keyed_Part_1688* Part_298;
};
static_assert(offsetof(Owner_298, Part_298) == 0x298);

// List node: Next at +0x00, Prev at +0x08, value at +0x10, mask at +0x14.
struct Mask_Node {
    game_stl::ListNode Link;
    std::uint32_t Value_10;
    std::uint32_t Mask_14;
};
static_assert(offsetof(Mask_Node, Value_10) == 0x10);
static_assert(offsetof(Mask_Node, Mask_14) == 0x14);

struct Mask_List_Owner {
    std::uint8_t Unknown_00[0x10];
    game_stl::ListNode* Head_10;   // sentinel node of the mask list
};
static_assert(offsetof(Mask_List_Owner, Head_10) == 0x10);

// Ands the masks of all owners' keys, then returns the value of the list node whose mask
// is a subset of that and has the most bits (the first one wins ties). 0xffffffff when no
// node qualifies, as the original starts from.
std::uint32_t Find_Best_Subset_Mask_Value(Mask_List_Owner* self, game_stl::Vector<Owner_298*>* owners) {
    std::uint32_t allowed = 0xffffffffu;
    const std::uint64_t count = owners->size();
    for (std::uint64_t i = 0; i < count; ++i) {
        allowed &= leaf::Find_I32_Value_By_Key_JL(self, owners->First[i]->Part_298->Key_1688);
    }
    std::uint32_t best_value = 0xffffffffu;
    std::uint32_t best_bits = 0;
    game_stl::ListNode* const head = self->Head_10;
    for (game_stl::ListNode* node = head->Next; node != head; node = node->Next) {
        const auto* entry = reinterpret_cast<const Mask_Node*>(node);
        const std::uint32_t mask = entry->Mask_14;
        if ((mask & allowed) == mask && mask != 0) {
            std::uint32_t bits = 0;
            for (std::uint32_t rest = mask; rest != 0; rest >>= 1) bits += rest & 1u;
            if (best_bits < bits) {
                best_value = entry->Value_10;
                best_bits = bits;
            }
        }
    }
    return best_value;
}

// ---- 0x140496460: erase a node from a hashed list ----------------------------------

struct Hash_Tree_Map_496460 {
    std::uint8_t Unknown_00[0x8];
    game_stl::List Nodes_08;       // Head at +0x08 (sentinel pointer), Size at +0x10
    Hash_Bucket* Buckets_18;
    std::uint8_t Unknown_20[0x10];
    std::uint64_t Bucket_Mask_30;
};
static_assert(offsetof(Hash_Tree_Map_496460, Nodes_08) == 0x08);
static_assert(offsetof(Hash_Tree_Map_496460, Buckets_18) == 0x18);
static_assert(offsetof(Hash_Tree_Map_496460, Bucket_Mask_30) == 0x30);

// 0x38-byte node: list link, an 8-byte key at +0x10 and the 0x28-byte tree object that
// starts at +0x10 (tidied by leaf::Tidy_Tree_Map_JK before the node is freed).
struct Hash_Tree_Node_496460 {
    game_stl::ListNode Link;
    std::uint8_t Key_10[8];
    std::uint8_t Tree_18[0x20];
};
static_assert(offsetof(Hash_Tree_Node_496460, Key_10) == 0x10);
static_assert(sizeof(Hash_Tree_Node_496460) == 0x38);

// Unlinks `node` from its bucket and from the list, tidies its tree, frees it and writes the
// following node to *out. The hash is FNV-1a over the eight key bytes.
game_stl::ListNode** Erase_Hashed_Tree_Node(Hash_Tree_Map_496460* self, game_stl::ListNode** out,
                                            Hash_Tree_Node_496460* node) {
    std::uint64_t hash = 0xcbf29ce484222325ull;
    for (const std::uint8_t byte : node->Key_10) hash = (hash ^ byte) * 0x100000001b3ull;
    Hash_Bucket* const bucket = &self->Buckets_18[hash & self->Bucket_Mask_30];
    game_stl::ListNode* const link = &node->Link;
    game_stl::ListNode* const head = self->Nodes_08.Head;
    if (bucket->Last == link) {
        if (bucket->First == link) {
            bucket->First = head;
            bucket->Last = head;
        } else {
            bucket->Last = link->Prev;
        }
    } else if (bucket->First == link) {
        bucket->First = link->Next;
    }
    game_stl::ListNode* const next = link->Next;
    --self->Nodes_08.Size;
    link->Prev->Next = next;
    next->Prev = link->Prev;
    leaf::Tidy_Tree_Map_JK(node->Key_10);
    game_stl::Game_Delete(node, 0x38);
    *out = next;
    return out;
}

}  // namespace

namespace leaf {

// Entry points for callers in other groups (declared in leaf_api_jr.hpp).
std::uint64_t Find_Named_Value_By_Crc_JR(void* self, const void* name) {
    return Find_Named_Value_By_Crc(static_cast<Named_Value_Map*>(self),
                                   static_cast<const statics::GameString*>(name));
}

void* Copy_Record_64_JR(void* dst, const void* src) {
    return Copy_Record_64(static_cast<Record_64*>(dst), static_cast<const Record_64*>(src));
}

}  // namespace leaf

REIMPL_REPLACE(0x140328370, leaf::Find_Named_Value_By_Crc_JR);
REIMPL_REPLACE(0x14041a8d0, Find_Triple_By_Key);
REIMPL_REPLACE(0x14040d880, leaf::Copy_Record_64_JR);
REIMPL_REPLACE(0x14040ade0, Copy_Record_64_Range);
REIMPL_REPLACE(0x14037e2e0, Copy_Record_74);
REIMPL_REPLACE(0x140469ff0, Write_Text_And_Pair_Block);
REIMPL_REPLACE(0x140477ab0, Find_Mask_Intersection_Value);
REIMPL_REPLACE(0x1404779e0, Find_Best_Subset_Mask_Value);
REIMPL_REPLACE(0x140496460, Erase_Hashed_Tree_Node);

namespace leaf {
std::int32_t Movement_Mask_Intersection_JR(void* self,std::uint32_t second,std::uint32_t third){return Find_Mask_Intersection_Value(self,second,third);}
std::uint32_t Movement_Best_Selected_Mask_JR(void* self,void* owners){return Find_Best_Subset_Mask_Value(static_cast<Mask_List_Owner*>(self),static_cast<game_stl::Vector<Owner_298*>*>(owners));}
}

namespace leaf {
void* Copy_Record_Bodies104_Range_JR(const void* first, const void* last, void* destination) {
    return Copy_Record_64_Range(static_cast<const Record_68*>(first), static_cast<const Record_68*>(last), static_cast<Record_68*>(destination));
}
}
namespace leaf {void* Copy_Line_Segment116_JR(void* dst,const void* src){return ::Copy_Record_74(static_cast<Record_74*>(dst),static_cast<const Record_74*>(src));}}
