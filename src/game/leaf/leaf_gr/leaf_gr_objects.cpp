// Leaf group gr: small routines on tables and records. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"

namespace leaf_gr {
namespace {

// ---- Element moves ------------------------------------------------------------
// Shared shape of the two range moves below: moving count records from index
// src to index dst. A table whose flags have bit 31 set moves the bytes with
// memmove. Otherwise an ascending copy runs when dst <= src and a descending
// copy runs when src < dst, so overlapping ranges are not clobbered.

// 20-byte record table (flags at +0x14, data pointer at +8).
struct Record20_Table {
    std::uint8_t Pad_0[8];
    std::uint8_t* Data_8;
    std::uint8_t Pad_10[4];
    std::uint32_t Flags_14;
};
static_assert(offsetof(Record20_Table, Data_8) == 0x8);
static_assert(offsetof(Record20_Table, Flags_14) == 0x14);

// Moves count 20-byte records from index src to index dst (original name unknown).
void Move_Record_Range_20(Record20_Table* table, std::int32_t dst, std::int32_t src,
                          std::uint32_t count) {
    if (count == 0) {
        return;
    }
    const auto n = static_cast<std::int32_t>(count);
    std::uint8_t* const data = table->Data_8;
    constexpr std::size_t kStride = 0x14;
    if ((table->Flags_14 & 0x80000000u) != 0) {
        std::memmove(data + static_cast<std::size_t>(dst) * kStride,
                     data + static_cast<std::size_t>(src) * kStride,
                     static_cast<std::size_t>(n) * kStride);
        return;
    }
    if (src < dst) {
        for (std::int32_t j = n - 1; j >= 0; --j) {
            std::memmove(data + static_cast<std::size_t>(dst + j) * kStride,
                         data + static_cast<std::size_t>(src + j) * kStride, kStride);
        }
    } else {
        for (std::int32_t k = 0; k < n; ++k) {
            std::memmove(data + static_cast<std::size_t>(dst + k) * kStride,
                         data + static_cast<std::size_t>(src + k) * kStride, kStride);
        }
    }
}

// ---- Story summary table --------------------------------------------------------

// Separate range-assignment entry. Both allocation modes own the three strings.
void Move_Story_Records(engine::story::Dialog_Record_Table* table,std::int32_t dst,
                        std::int32_t src,std::uint32_t count) {
    auto* data=table->Records.Data;
    for(std::uint32_t n=0;n<count;++n) {
        const auto offset=src<dst?count-1-n:n;
        leaf::Assign_Three_String_Record_CK(data+dst+offset,data+src+offset);
    }
}

engine::story::Dialog_Record* Find_Story_By_Tag(const statics::GameString* tag) {
    auto& records=engine::story::Dialog_Records_State();
    if(!tag)return nullptr;
    for(int i=0;i<records.Count;++i) {
        const auto& key=records.Data[i].Animation;
        if(key.Size==tag->Size && !std::memcmp(key.c_str(),tag->c_str(),key.Size))return records.Data+i;
    }
    return nullptr;
}

// ---- Name lookup map --------------------------------------------------------------

struct Name_Map_Node {
    Name_Map_Node* Link_0;
    Name_Map_Node* Prev_8;
    std::uint64_t Key_10;
    statics::GameString Value_18;
};
static_assert(offsetof(Name_Map_Node, Key_10) == 0x10);
static_assert(offsetof(Name_Map_Node, Value_18) == 0x18);

// Bucket of the hash map: First is the stop marker, Start is where the search begins.
struct Name_Map_Bucket {
    Name_Map_Node* First_0;
    Name_Map_Node* Start_8;
};
static_assert(sizeof(Name_Map_Bucket) == 0x10);

struct Name_Map {
    std::uint8_t Pad_0[0x10];
    Name_Map_Node* Head_10;
    std::uint8_t Pad_18[8];
    Name_Map_Bucket* Buckets_20;
    std::uint8_t Pad_28[0x10];
    std::uint64_t Mask_38;
};
static_assert(offsetof(Name_Map, Head_10) == 0x10);
static_assert(offsetof(Name_Map, Buckets_20) == 0x20);
static_assert(offsetof(Name_Map, Mask_38) == 0x38);

// Bucket index of a 64-bit key: the low 32 bits are xored with 0xdeadbeef and
// masked to 31 bits, then reduced through 0x1f31d. A negative index gets
// 0x7fffffff added.
std::int64_t Name_Map_Bucket_Index(std::uint64_t key) {
    const auto folded = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    const auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        return static_cast<std::int64_t>(index) + 0x7fffffff;
    }
    return index;
}

// Returns the node whose key equals key, or null.
Name_Map_Node* Find_Name_Node(Name_Map* map, std::uint64_t key) {
    Name_Map_Node* const head = map->Head_10;
    Name_Map_Bucket* const bucket =
        map->Buckets_20 + (Name_Map_Bucket_Index(key) & static_cast<std::int64_t>(map->Mask_38));
    Name_Map_Node* node = bucket->Start_8;
    if (node == head) {
        return nullptr;
    }
    std::uint64_t node_key = node->Key_10;
    if (key < node_key) {
        do {
            if (node == bucket->First_0) {
                return nullptr;
            }
            node = node->Prev_8;
        } while (key < node->Key_10);
        node_key = node->Key_10;
    }
    if (key > node_key) {
        return nullptr;
    }
    if (node == nullptr || node == head) {
        return nullptr;
    }
    return node;
}

// ---- Segment intersection --------------------------------------------------------

// 2D segment (a, b) against segment (c, d). The intersection point, t along
// a-b and u along c-d are written when their pointers are non-null, even when
// the segments do not meet inside both ranges. Returns true when both parameters
// lie in [0, 1]. A parallel pair (zero denominator) returns false and writes
// nothing (original name unknown).
bool Segment_Intersect_2D(const float* a, const float* b, const float* c, const float* d,
                          float* point, float* t_out, float* u_out) {
    const float dx = b[0] - a[0];
    const float dy = b[1] - a[1];
    const float denom = dx * (d[1] - c[1]) - (d[0] - c[0]) * dy;
    if (denom != 0.0f) {
        const float inv = 1.0f / denom;
        const float t = ((d[0] - c[0]) * (a[1] - c[1]) - (a[0] - c[0]) * (d[1] - c[1])) * inv;
        const float u = (dx * (a[1] - c[1]) - (a[0] - c[0]) * dy) * inv;
        if (point != nullptr) {
            point[0] = dx * t + a[0];
            point[1] = dy * t + a[1];
        }
        if (t_out != nullptr) {
            *t_out = t;
        }
        if (u_out != nullptr) {
            *u_out = u;
        }
        if (0.0f <= t && t <= 1.0f && 0.0f <= u && u <= 1.0f) {
            return true;
        }
    }
    return false;
}

// ---- Story summary removal -------------------------------------------------------

// Removes the first story summary whose tag equals the argument, after printing
// it. Original name unknown.
void Remove_Story_Summary_By_Tag(const statics::GameString* tag) {
    auto* record=Find_Story_By_Tag(tag);
    if(!record)return;
    leaf::Debug_Printf_RZ("\012---- Removing story summary %s, chapter %d, tag %s\012\012",
        record->Text.c_str(),record->ID,record->Animation.c_str());
    engine::story::Remove_Dialog_Record(static_cast<std::int32_t>(record-engine::story::Dialog_Records_State().Data));
}

void Mark_Story_Summary_Removed_By_Tag(const statics::GameString* tag) {
    if(auto* record=Find_Story_By_Tag(tag))record->Flags[0]=1;
}

// ---- Name lookup -------------------------------------------------------------------

// Copies the string stored under a 64-bit key into out and returns out. An
// unknown key yields "-BAD VALUE-" (original name unknown).
statics::GameString* Lookup_Name_By_U64(void* self, statics::GameString* out, std::uint64_t key) {
    Name_Map_Node* const node = Find_Name_Node(static_cast<Name_Map*>(self), key);
    if (node != nullptr) {
        leaf::Copy_String_Construct(out, &node->Value_18);
        return out;
    }
    std::memset(out, 0, 8);
    out->Capacity = 0xf;
    out->Size = 0xb;
    std::memcpy(out->Buffer, "-BAD VALUE-", 0xb);
    out->Buffer[0xb] = '\0';
    return out;
}

}  // namespace
}  // namespace leaf_gr

REIMPL_REPLACE(0x140495c90, leaf_gr::Segment_Intersect_2D);
REIMPL_REPLACE(0x14047e9e0, leaf_gr::Move_Story_Records);
REIMPL_REPLACE(0x1404a95e0, leaf_gr::Move_Record_Range_20);
REIMPL_REPLACE(0x14047eea0, leaf_gr::Remove_Story_Summary_By_Tag);
REIMPL_REPLACE(0x14047f5b0, leaf_gr::Mark_Story_Summary_Removed_By_Tag);
REIMPL_REPLACE(0x14046e590, leaf_gr::Lookup_Name_By_U64);
