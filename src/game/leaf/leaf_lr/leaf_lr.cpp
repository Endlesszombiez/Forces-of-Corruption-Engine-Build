#include "game/gameobject/registry_resources.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/text/text_texture.hpp"
// Original names unknown except the RTTI-identified manager constructor.
#include "leaf_api_lr.hpp"
#include "core/hook.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <cmath>
#include <stdexcept>
#include <immintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string*);
namespace leaf_e { bool Refresh_Child_And_Get_Flag_Bit1(FlaggedChainOwner*); }
namespace leaf_ei { void* Init_Two_Subobjects_And_Counters(void*); }
namespace leaf {
bool Write_Field_Chunk_Record_LR_Entry(void*, void*); // 0x14027b830
void Tidy_Five_Strings_LR_Entry(void*); // 0x1402725b0
void Sort_Three_Records_LR_Entry(void*, void*, void*); // 0x1402c3280
void Median_Of_Three_Pointers_LR_Entry(void*, void*, void*, std::uint64_t); // 0x140298de0
std::uint32_t Take_Record_Slot_KK_Entry(std::int32_t, void**, std::int32_t*); // 0x1401803f0
std::uint64_t Append_Element48_Or_Grow_Entry(void*, std::uintptr_t); // 0x140341f00
}
namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
using game_stl::String;
struct Links { Links* Next; Links* Previous; };
FIELD(Links, Next, 0); FIELD(Links, Previous, 8);
struct Bucket { Links* First; Links* Last; };
FIELD(Bucket, First, 0); FIELD(Bucket, Last, 8);
// MSVC unordered-map header, established by the lookup and rehash helpers.
struct HashTable {
    std::uint32_t Unknown; float MaxLoad; Links* Head; std::uint64_t Size;
    Bucket* Buckets; Bucket* LastBucket; Bucket* EndBucket;
    std::uint64_t Mask, BucketCount;
};
FIELD(HashTable, MaxLoad, 4); FIELD(HashTable, Head, 8); FIELD(HashTable, Size, 0x10);
FIELD(HashTable, Buckets, 0x18); FIELD(HashTable, Mask, 0x30); FIELD(HashTable, BucketCount, 0x38);
struct SearchResult { Links* Before; Links* Found; };
FIELD(SearchResult, Before, 0); FIELD(SearchResult, Found, 8);
struct InsertResult { Links* Node; std::uint8_t Inserted; };
FIELD(InsertResult, Node, 0); FIELD(InsertResult, Inserted, 8);
struct NameNode { Links Link; String Key; std::uint64_t Value; };
FIELD(NameNode, Link, 0); FIELD(NameNode, Key, 0x10); FIELD(NameNode, Value, 0x30);
static_assert(sizeof(NameNode) == 0x38);
struct NameByte { String Key; std::uint8_t Value; };
FIELD(NameByte, Key, 0); FIELD(NameByte, Value, 0x20);
struct IdVectorNode { Links Link; std::int32_t Key; std::uint8_t Padding[4]; game_stl::Vector<void*> Value; };
FIELD(IdVectorNode, Link, 0); FIELD(IdVectorNode, Key, 0x10); FIELD(IdVectorNode, Value, 0x18);
static_assert(sizeof(IdVectorNode) == 0x30);

float Unsigned_Float(std::uint64_t value) {
    if (static_cast<std::int64_t>(value) >= 0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
std::uint64_t Growth(HashTable* table, std::uint64_t count) {
    float rounded = std::ceil(Unsigned_Float(count) / table->MaxLoad);
    // Match the two COMISS branches and CVTTSS2SI, including out-of-range input.
    constexpr float boundary = 9223372036854775808.0f; // 0x140800808
    std::uint64_t high = 0;
    if (rounded >= boundary) {
        rounded -= boundary;
        if (!(rounded >= boundary)) high = 0x8000000000000000ULL;
    }
    const auto converted = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(rounded))) + high;
    const auto minimum = converted > 8 ? converted : 8;
    auto buckets = table->BucketCount;
    if (buckets < minimum) {
        if (buckets < 0x200) buckets *= 8;
        if (buckets < minimum) buckets = minimum;
    }
    return buckets;
}
void Link_Node(HashTable* table, Links* node, Links* before, std::uint64_t hash, std::uint64_t oldSize) {
    auto* previous = before->Previous;
    table->Size = oldSize + 1;
    node->Next = before; node->Previous = previous;
    previous->Next = node; before->Previous = node;
    auto& bucket = table->Buckets[hash & table->Mask];
    if (bucket.First == table->Head) { bucket.First = node; bucket.Last = node; }
    else if (bucket.First == before) bucket.First = node;
    else if (bucket.Last == previous) bucket.Last = node;
}
template<int Kind>
void* Insert_Name(void* self, void* result, void* value) {
    auto* table = static_cast<HashTable*>(self);
    auto* out = static_cast<InsertResult*>(result);
    auto* key = static_cast<String*>(value);
    const auto hash = static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self), reinterpret_cast<std::string*>(key)));
    SearchResult found;
    leaf::Find_String_Hash_Position_KO(self, &found, key, hash);
    if (found.Found) { out->Node = found.Found; out->Inserted = 0; return result; }
    if (table->Size == 0x492492492492492ULL) {
        throw std::length_error("unordered_map/set too long");
    }
    auto* node = static_cast<NameNode*>(game_stl::Game_New(0x38));
    node->Key.Pointer = nullptr; node->Key.Size = 0; node->Key.Capacity = 0;
    std::memcpy(&node->Key, key, 16);
    std::memcpy(&node->Key.Size, &key->Size, 16);
    game_stl::Construct_Empty(key);
    if constexpr (Kind == 0) node->Value = 0;
    if constexpr (Kind == 1) *reinterpret_cast<std::uint32_t*>(&node->Value) = 0;
    if constexpr (Kind == 2) *reinterpret_cast<std::uint8_t*>(&node->Value) = static_cast<NameByte*>(value)->Value;
    try {
    auto size = table->Size;
    if (Unsigned_Float(size + 1) / Unsigned_Float(table->BucketCount) > table->MaxLoad) {
        const auto capacity = Growth(table, size + 1);
        if constexpr (Kind == 2) leaf::Rehash_String_Nodes_KV(self, capacity);
        else leaf::Rehash_String_Table_KU(self, capacity);
        auto* refreshed = static_cast<SearchResult*>(leaf::Find_String_Hash_Position_KO(self, &found, &node->Key, hash));
        found = *refreshed;
        size = table->Size;
    }
    Link_Node(table, &node->Link, found.Before, hash, size);
    }catch(...){game_stl::Tidy(&node->Key);game_stl::Game_Delete(node,0x38);throw;}
    out->Node = &node->Link; out->Inserted = 1;
    return result;
}
// Saver's three 0x30-byte records, eight dwords and flagged child.
struct SaveOwner {
    std::uint8_t Unknown[0x20]; std::uint32_t Words[8]; std::uint8_t Gap40[8];
    leaf_e::FlaggedChainOwner* Child; std::uint8_t Gap50[0x68]; std::uint8_t Records[3][0x30];
};
FIELD(SaveOwner, Words, 0x20); FIELD(SaveOwner, Child, 0x48); FIELD(SaveOwner, Records, 0xb8);
// Five-string value, precisely the fields released by 1402725b0.
struct FiveStrings {
    String First, Second, Third; std::uint8_t Gap60[0xe8]; String Fourth;
    std::uint8_t Gap168[0x10]; String Fifth;
};
FIELD(FiveStrings, First, 0); FIELD(FiveStrings, Second, 0x20); FIELD(FiveStrings, Third, 0x40);
FIELD(FiveStrings, Fourth, 0x148); FIELD(FiveStrings, Fifth, 0x178); static_assert(sizeof(FiveStrings) == 0x198);
struct MaskOwner { std::uint8_t Unknown[0x10]; std::int32_t Width, Height; };
FIELD(MaskOwner, Width, 0x10); FIELD(MaskOwner, Height, 0x14);
struct Pixel { std::uint8_t R, G, B, A; };
FIELD(Pixel, R, 0); FIELD(Pixel, G, 1); FIELD(Pixel, B, 2); FIELD(Pixel, A, 3);
static_assert(sizeof(Pixel) == 4);
std::uint8_t Scaled_Byte(std::uint8_t value, float scale) {
    return static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(value) * scale)));
}
// 48-byte command copied by 140341250: only the two final header bytes are flags.
struct Command {
    std::uint32_t Type, Object, Duration, ValueC, Value10;
    std::uint8_t Flag14, Flag15, Padding[2]; game_stl::Vector<String> Strings;
};
FIELD(Command, Type, 0); FIELD(Command, Object, 4); FIELD(Command, Duration, 8);
FIELD(Command, ValueC, 0xc); FIELD(Command, Value10, 0x10); FIELD(Command, Flag14, 0x14);
FIELD(Command, Flag15, 0x15); FIELD(Command, Strings, 0x18); static_assert(sizeof(Command) == 0x30);
struct CommandHolder { std::uint8_t Unknown[0x28]; void* Queue; };
FIELD(CommandHolder, Queue, 0x28);
struct CommandOwner { std::uint8_t Unknown[0x38]; CommandHolder* Holder; };
FIELD(CommandOwner, Holder, 0x38);
struct ObjectId { std::uint8_t Unknown[0x4c]; std::uint32_t Id; };
FIELD(ObjectId, Id, 0x4c);
void Tidy_Command(Command& command) {
    if (command.Strings.First) {
        for (auto* p = command.Strings.First; p != command.Strings.Last; ++p) game_stl::Tidy(p);
        game_stl::Free_Storage(&command.Strings);
    }
}
struct Record48 {
    std::uint32_t Id; std::uint8_t Padding4[4]; std::uint64_t Object;
    std::uint32_t Values[7]; std::uint8_t Flags[3], Padding2F;
};
FIELD(Record48, Id, 0); FIELD(Record48, Object, 8); FIELD(Record48, Values, 0x10); FIELD(Record48, Flags, 0x2c);
static_assert(sizeof(Record48) == 0x30);
struct RecordOwner { void* Vtable; Record48* Records; std::uint32_t Count, Capacity; };
FIELD(RecordOwner, Records, 8); FIELD(RecordOwner, Capacity, 0x14);
std::uint32_t Copy_Record(Record48& to, const Record48& from) {
    to.Id = from.Id; to.Object = from.Object;
    for (int i = 0; i != 7; ++i) to.Values[i] = from.Values[i];
    to.Flags[0] = from.Flags[0]; to.Flags[1] = from.Flags[1]; const auto last = from.Flags[2]; to.Flags[2] = last; return last;
}
struct FloatPair { float Key, Value; };
FIELD(FloatPair, Key, 0); FIELD(FloatPair, Value, 4); static_assert(sizeof(FloatPair) == 8);
struct FloatTriple { float Key, Value; std::uint32_t Tag; };
FIELD(FloatTriple, Key, 0); FIELD(FloatTriple, Value, 4); FIELD(FloatTriple, Tag, 8); static_assert(sizeof(FloatTriple) == 12);
template<class T> void Swap(T* a, T* b) { const T saved = *a; *a = *b; *b = saved; }
// UI quad input records (0x54 stride), and the shared 24-byte vertex format.
struct QuadRecord {
    std::uint32_t Unknown0; float X, Y; std::uint8_t UnknownC[0x10]; float HalfX, HalfY;
    std::uint8_t Unknown24[4]; float U, V, Width, Height; std::uint32_t Color;
    std::uint8_t FlipUV, FixedSize, Unknown3E[2]; float RadiusX, RadiusY;
    std::uint8_t Unknown48[8]; float Angle;
};
FIELD(QuadRecord, X, 4); FIELD(QuadRecord, Y, 8); FIELD(QuadRecord, HalfX, 0x1c); FIELD(QuadRecord, HalfY, 0x20);
FIELD(QuadRecord, U, 0x28); FIELD(QuadRecord, V, 0x2c); FIELD(QuadRecord, Width, 0x30); FIELD(QuadRecord, Height, 0x34);
FIELD(QuadRecord, Color, 0x38); FIELD(QuadRecord, FlipUV, 0x3c); FIELD(QuadRecord, FixedSize, 0x3d);
FIELD(QuadRecord, RadiusX, 0x40); FIELD(QuadRecord, RadiusY, 0x44); FIELD(QuadRecord, Angle, 0x50);
static_assert(sizeof(QuadRecord) == 0x54);
struct QuadOwner {
    std::uint8_t Unknown0[0x60]; float Left, Top, Right, Bottom; std::uint8_t Unknown70[0x70];
    void* Enabled; std::uint8_t UnknownE8[0x3d8]; std::uint8_t Flip;
};
FIELD(QuadOwner, Left, 0x60); FIELD(QuadOwner, Top, 0x64); FIELD(QuadOwner, Right, 0x68); FIELD(QuadOwner, Bottom, 0x6c);
FIELD(QuadOwner, Enabled, 0xe0); FIELD(QuadOwner, Flip, 0x4c0);
struct Vertex { float X, Y, Z; std::uint32_t Color; float U, V; };
FIELD(Vertex, X, 0); FIELD(Vertex, Y, 4); FIELD(Vertex, Z, 8); FIELD(Vertex, Color, 0xc); FIELD(Vertex, U, 0x10); FIELD(Vertex, V, 0x14);
static_assert(sizeof(Vertex) == 24);
struct Matrix34 { float M[3][4]; };
FIELD(Matrix34, M, 0); static_assert(sizeof(Matrix34) == 0x30);
struct FanOwner {
    std::uint8_t Unknown0[8]; float X, Y; std::uint8_t Unknown10[4]; float Width, Height;
    float U0, V0, U1, V1; std::int32_t Percent; float Scale; std::uint8_t Unknown34[4]; std::uint8_t Color[4];
};
FIELD(FanOwner, X, 8); FIELD(FanOwner, Y, 0xc); FIELD(FanOwner, Width, 0x14); FIELD(FanOwner, Height, 0x18);
FIELD(FanOwner, U0, 0x1c); FIELD(FanOwner, V0, 0x20); FIELD(FanOwner, U1, 0x24); FIELD(FanOwner, V1, 0x28);
FIELD(FanOwner, Percent, 0x2c); FIELD(FanOwner, Scale, 0x30); FIELD(FanOwner, Color, 0x38);
std::uint32_t Packed_Color(const FanOwner* owner) {
    return (std::uint32_t{owner->Color[0]} << 24) | (std::uint32_t{owner->Color[1]} << 16) |
           (std::uint32_t{owner->Color[2]} << 8) | owner->Color[3];
}
// ReferenceListClass<GameObjectClass>, RTTI 0x14085b948. The embedded sentinel
// and tail pointer are initialized without touching the padding at +0x3c.
struct ReferenceList {
    void* Vtable; void* Sentinel; void* Tail; std::uint64_t A, B, C;
    std::uint32_t Size, Ready; std::int32_t Index; std::uint8_t Padding3C[4]; void* Extra;
};
FIELD(ReferenceList, Vtable, 0); FIELD(ReferenceList, Sentinel, 8); FIELD(ReferenceList, Tail, 0x10);
FIELD(ReferenceList, A, 0x18); FIELD(ReferenceList, B, 0x20); FIELD(ReferenceList, C, 0x28);
FIELD(ReferenceList, Size, 0x30); FIELD(ReferenceList, Ready, 0x34); FIELD(ReferenceList, Index, 0x38); FIELD(ReferenceList, Extra, 0x40);
static_assert(sizeof(ReferenceList) == 0x48);
void Initialize_Reference_List(ReferenceList& list) {
    list.Tail = &list.Sentinel; list.Sentinel = &list.Sentinel; list.A = 0; list.B = 0; list.C = 0;
    list.Size = 0; list.Ready = 1; list.Index = -999; list.Extra = nullptr;
    gameobject::Install_Registry_Reference_List_Table(&list);
}
struct DynamicPointers { void* Vtable; void* Data; std::uint64_t Counts; };
FIELD(DynamicPointers, Vtable, 0); FIELD(DynamicPointers, Data, 8); FIELD(DynamicPointers, Counts, 0x10);
static_assert(sizeof(DynamicPointers) == 0x18);
void Initialize_Vector(DynamicPointers& vector, std::uintptr_t vtable) {
    gameobject::Install_Registry_Vector_Table(&vector,vtable==0x14085b960?gameobject::Registry_Vector::References:vtable==0x14085b988?gameobject::Registry_Vector::Conflicts:vtable==0x14085b998?gameobject::Registry_Vector::Creation:gameobject::Registry_Vector::Pointers); vector.Data = nullptr; vector.Counts = 0;
}
// GameObjectManagerClass, RTTI 0x14085b9a8; fields follow 14029a0c0.
struct ObjectManager {
    std::uint8_t SignalGenerator[0x18]; std::uint32_t State; std::uint8_t Gap1C[0xc];
    std::uint64_t A28, A30; ReferenceList All; HashTable Map;
    std::uint64_t A_C0, A_C8, A_D0, A_D8, A_E0;
    ReferenceList ListsE8[3]; std::uint64_t A1C0; ReferenceList Lists1C8[7];
    DynamicPointers Vectors3C0[3]; ReferenceList MultiList; DynamicPointers Vectors450[3];
    std::uint8_t Pair498[0xa8]; std::uint64_t A540, A548, A550, A558;
    ReferenceList Lists560[2]; DynamicPointers Creation;
    std::uint64_t A608, A610; std::int32_t Index618; std::uint32_t State61C, Mask620;
    std::int32_t Index624; std::uint32_t Seeds[3]; std::uint16_t Flags634; std::uint8_t Gap636[2];
    std::int32_t Index638; std::uint16_t Flags63C; std::uint8_t Enabled;
};
FIELD(ObjectManager, State, 0x18); FIELD(ObjectManager, A28, 0x28); FIELD(ObjectManager, A30, 0x30);
FIELD(ObjectManager, All, 0x38); FIELD(ObjectManager, Map, 0x80); FIELD(ObjectManager, A_C0, 0xc0);
FIELD(ObjectManager, A_C8, 0xc8); FIELD(ObjectManager, A_D0, 0xd0); FIELD(ObjectManager, A_D8, 0xd8); FIELD(ObjectManager, A_E0, 0xe0);
FIELD(ObjectManager, ListsE8, 0xe8); FIELD(ObjectManager, A1C0, 0x1c0); FIELD(ObjectManager, Lists1C8, 0x1c8);
FIELD(ObjectManager, Vectors3C0, 0x3c0); FIELD(ObjectManager, MultiList, 0x408); FIELD(ObjectManager, Vectors450, 0x450);
FIELD(ObjectManager, Pair498, 0x498); FIELD(ObjectManager, A540, 0x540); FIELD(ObjectManager, A548, 0x548);
FIELD(ObjectManager, A550, 0x550); FIELD(ObjectManager, A558, 0x558); FIELD(ObjectManager, Lists560, 0x560);
FIELD(ObjectManager, Creation, 0x5f0); FIELD(ObjectManager, A608, 0x608); FIELD(ObjectManager, A610, 0x610);
FIELD(ObjectManager, Index618, 0x618); FIELD(ObjectManager, State61C, 0x61c); FIELD(ObjectManager, Mask620, 0x620);
FIELD(ObjectManager, Index624, 0x624); FIELD(ObjectManager, Seeds, 0x628); FIELD(ObjectManager, Flags634, 0x634);
FIELD(ObjectManager, Index638, 0x638); FIELD(ObjectManager, Flags63C, 0x63c); FIELD(ObjectManager, Enabled, 0x63e);
struct PositionedObject { std::uint8_t Unknown[0x78]; float X, Y, Z; };
FIELD(PositionedObject, X, 0x78); FIELD(PositionedObject, Y, 0x7c); FIELD(PositionedObject, Z, 0x80);
float Distance_XY(const PositionedObject* object, const float* origin) {
    const float x = object->X - origin[0], y = object->Y - origin[1], z = object->Z - origin[2];
    return (x * x + y * y) + z * z;
}
float Distance_YX(const PositionedObject* object, const float* origin) {
    const float x = object->X - origin[0], y = object->Y - origin[1], z = object->Z - origin[2];
    return (y * y + x * x) + z * z;
}
// MSVC _Partition_by_median_guess_unchecked. The inclusive comparator for pairs
// is deliberate: COMISS/JAE treats equal keys differently from the triple sort.
template<class T, class Compare>
void* Partition(void* result, T* first, T* last, T* pivot, Compare less) {
    T* pend = pivot + 1;
    while (first < pivot && !less(pivot[-1], *pivot) && !less(*pivot, pivot[-1])) --pivot;
    while (pend < last && !less(*pend, *pivot) && !less(*pivot, *pend)) ++pend;
    T* right = pend; T* left = pivot;
    for (;;) {
        for (; right < last; ++right) {
            if (less(*right, *pivot)) continue;
            if (less(*pivot, *right)) break;
            if (pend != right) Swap(pend, right);
            ++pend;
        }
        for (; first < left; --left) {
            if (less(*pivot, left[-1])) continue;
            if (less(left[-1], *pivot)) break;
            --pivot;
            if (pivot != left - 1) Swap(pivot, left - 1);
        }
        if (left == first) {
            if (right == last) {
                auto** out = static_cast<void**>(result); out[0] = pivot; out[1] = pend; return result;
            }
            if (pend != right) Swap(pivot, pend);
            ++pend; Swap(pivot, right); ++pivot; ++right;
        } else {
            --left;
            if (right == last) {
                --pivot;
                if (left != pivot) Swap(left, pivot);
                --pend; Swap(pivot, pend);
            } else { Swap(right, left); ++right; }
        }
    }
}
} // namespace

namespace leaf {
void* Insert_Name_Pointer_LR(void* self, void* result, void* key) { return Insert_Name<0>(self, result, key); }
REIMPL_REPLACE(0x1402499d0, leaf::Insert_Name_Pointer_LR);
void* Insert_Name_Dword_LR(void* self, void* result, void* key) { return Insert_Name<1>(self, result, key); }
REIMPL_REPLACE(0x140250c60, leaf::Insert_Name_Dword_LR);
void* Insert_Name_Byte_LR(void* self, void* result, void* value) { return Insert_Name<2>(self, result, value); }
REIMPL_REPLACE(0x1402542d0, leaf::Insert_Name_Byte_LR);

std::uint8_t Save_Field_Records_LR(void* self, void* output) {
    auto* owner = static_cast<SaveOwner*>(self); auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = 1;
    for (std::uint32_t i = 0; i != 3; ++i) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(i));
        Write_Field_Chunk_Record_LR_Entry(owner->Records[i], output);
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    if (auto* child = owner->Child) {
        std::uint8_t high = child->Flags_30 >> 7;
        std::uint8_t active = leaf_e::Refresh_Child_And_Get_Flag_Bit1(child) || (child->Flags_30 & 0xd) != 0;
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(writer->Write(&active, 1, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); ok &= static_cast<std::uint8_t>(writer->Write(&high, 1, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(4));
    for (auto& word : owner->Words) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(writer->Write(&word, 4, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    return static_cast<std::uint8_t>(writer->End_Chunk()) & ok;
}
REIMPL_REPLACE(0x140264f50, leaf::Save_Field_Records_LR);

void Expand_Mask_RGBA_LR(void* self, const std::uint8_t* mask, void* output, std::int32_t pitch, float scale) {
 engine::text::Expand_Mask(self,mask,output,pitch,scale);
}
REIMPL_REPLACE(0x14026d120, leaf::Expand_Mask_RGBA_LR);

void* Delete_Five_String_Records_LR(void* self, std::uint32_t flags) {
    if (!(flags & 2)) {
        Tidy_Five_Strings_LR_Entry(self);
        if (flags & 1) game_stl::Game_Delete(self, 0x198);
        return self;
    }
    auto* count = static_cast<std::uint64_t*>(self) - 1;
    auto* end = static_cast<FiveStrings*>(self) + *count;
    for (auto remaining = *count; remaining; --remaining) {
        --end;
        game_stl::Tidy(&end->Fifth); game_stl::Tidy(&end->Fourth); game_stl::Tidy(&end->Third);
        game_stl::Tidy(&end->Second); game_stl::Tidy(&end->First);
    }
    if (flags & 1) game_stl::Game_Delete(count,*count*0x198+8);
    return count;
}
REIMPL_REPLACE(0x140272aa0, leaf::Delete_Five_String_Records_LR);

void Post_Object_Records_LR(void* self, void* object, std::int32_t mode, std::uint8_t flag) {
    auto* owner = static_cast<CommandOwner*>(self); auto* source = static_cast<ObjectId*>(object);
    Command first; first.Type = 0; first.Object = source->Id; first.Duration = 30; first.ValueC = 0;
    first.Value10 = 0; first.Flag14 = 0; first.Flag15 = 0; first.Strings = {};
    CommandHolder* holder = nullptr;
    if (owner->Holder) {
        Append_Element48_Or_Grow_Entry(owner->Holder->Queue, reinterpret_cast<std::uintptr_t>(&first));
        holder = owner->Holder;
    }
    Command second; second.Type = 6; second.Object = source->Id; second.Duration = 30; second.ValueC = 0;
    second.Value10 = 0; second.Flag14 = 0; second.Flag15 = 0; second.Strings = {};
    if (holder) Append_Element48_Or_Grow_Entry(holder->Queue, reinterpret_cast<std::uintptr_t>(&second));
    if ((mode == 0 && flag != 0) || (mode != 0 && flag == 0)) {
        Command third; third.Type = 1; third.Object = source->Id; third.Duration = 30; third.ValueC = 0;
        third.Value10 = 0; third.Flag14 = 0; third.Flag15 = 0; third.Strings = {};
        if (owner->Holder) Append_Element48_Or_Grow_Entry(owner->Holder->Queue, reinterpret_cast<std::uintptr_t>(&third));
        Tidy_Command(third);
    }
    Tidy_Command(second); Tidy_Command(first);
}
REIMPL_REPLACE(0x14028a080, leaf::Post_Object_Records_LR);

std::uint64_t Move_Records48_LR(void* self, std::int32_t destination, std::int32_t source, std::int32_t count) {
    auto* owner = static_cast<RecordOwner*>(self);
    if (count == 0) return 0; // Incoming RAX is undefined on this no-op path.
    if (owner->Capacity & 0x80000000u) {
        return reinterpret_cast<std::uint64_t>(std::memmove(owner->Records + destination, owner->Records + source, static_cast<std::size_t>(static_cast<std::int64_t>(count) * 48)));
    }
    std::uint64_t last = 0;
    if (source < destination) {
        const auto to = static_cast<std::int32_t>(static_cast<std::uint32_t>(destination) + count - 1);
        const auto from = static_cast<std::int32_t>(static_cast<std::uint32_t>(source) + count - 1);
        last = static_cast<std::uint32_t>(to);
        for (std::int64_t i = 0; i < count; ++i) last = Copy_Record(owner->Records[to - i], owner->Records[from - i]);
    } else {
        for (std::int64_t i = 0; i < count; ++i) last = Copy_Record(owner->Records[destination + i], owner->Records[source + i]);
    }
    return last;
}
REIMPL_REPLACE(0x1402b2fe0, leaf::Move_Records48_LR);

void* Partition_Float_Pairs_LR(void* result, void* begin, void* end) {
    auto* first = static_cast<FloatPair*>(begin); auto* last = static_cast<FloatPair*>(end);
    auto* middle = first + ((last - first) >> 1);
    Sort_Float_Pair_Median_KY(first, middle, last - 1);
    return Partition(result, first, last, middle, [](const FloatPair& a, const FloatPair& b) { return a.Key >= b.Key; });
}
REIMPL_REPLACE(0x1402c3300, leaf::Partition_Float_Pairs_LR);
void* Partition_Float_Triples_LR(void* result, void* begin, void* end, std::uint8_t) {
    auto* first = static_cast<FloatTriple*>(begin); auto* last = static_cast<FloatTriple*>(end);
    auto* middle = first + ((last - first) >> 1);
    if (last - first - 1 > 40) {
        const auto step = (last - first) >> 3;
        Sort_Three_Records_LR_Entry(first, first + step, first + step * 2);
        Sort_Three_Records_LR_Entry(middle - step, middle, middle + step);
        Sort_Three_Records_LR_Entry(last - 1 - step * 2, last - 1 - step, last - 1);
        Sort_Three_Records_LR_Entry(first + step, middle, last - 1 - step);
    } else Sort_Three_Records_LR_Entry(first, middle, last - 1);
    return Partition(result, first, last, middle, [](const FloatTriple& a, const FloatTriple& b) { return a.Key > b.Key; });
}
REIMPL_REPLACE(0x1402c3670, leaf::Partition_Float_Triples_LR);

void* Insert_Id_Vector_LR(void* self, void* result, const std::int32_t* key) {
    auto* table = static_cast<HashTable*>(self); auto* out = static_cast<InsertResult*>(result);
    const std::uint32_t mixed = (static_cast<std::uint32_t>(*key) ^ 0xdeadbeefu) & 0x7fffffffu;
    auto hashed = static_cast<std::int32_t>((mixed % 127773u) * 16807u - (mixed / 127773u) * 2836u);
    if (hashed < 0) hashed = static_cast<std::int32_t>(static_cast<std::uint32_t>(hashed) + 0x7fffffffu);
    const auto hash = static_cast<std::uint64_t>(static_cast<std::int64_t>(hashed));
    const auto search = [&](std::int32_t value) {
        SearchResult position{table->Head, nullptr};
        const auto& bucket = table->Buckets[hash & table->Mask];
        auto* node = reinterpret_cast<IdVectorNode*>(bucket.Last);
        if (&node->Link != table->Head) {
            while (value < node->Key) {
                if (&node->Link == bucket.First) { position.Before = &node->Link; return position; }
                node = reinterpret_cast<IdVectorNode*>(node->Link.Previous);
            }
            position.Before = node->Link.Next;
            if (node->Key >= value) position.Found = &node->Link;
        }
        return position;
    };
    auto found = search(*key);
    if (found.Found) { out->Node = found.Found; out->Inserted = 0; return result; }
    if (table->Size == 0x555555555555555ULL) {
        throw std::length_error("unordered_map/set too long");
    }
    auto* node = static_cast<IdVectorNode*>(game_stl::Game_New(0x30));
    node->Key = *key; node->Value = {};
    auto size = table->Size;
    if (Unsigned_Float(size + 1) / Unsigned_Float(table->BucketCount) > table->MaxLoad) {
        Rehash_Integer_Table_KU(self, Growth(table, size + 1));
        found = search(node->Key); size = table->Size;
    }
    Link_Node(table, &node->Link, found.Before, hash, size);
    out->Node = &node->Link; out->Inserted = 1; return result;
}
REIMPL_REPLACE(0x140299d70, leaf::Insert_Id_Vector_LR);

void* Partition_Object_Distance_LR(void* result, void* begin, void* end, const float* origin) {
    auto** first = static_cast<PositionedObject**>(begin); auto** last = static_cast<PositionedObject**>(end);
    auto** pivot = first + ((last - first) >> 1);
    const auto median = [&](PositionedObject** a, PositionedObject** b, PositionedObject** c) {
        Median_Of_Three_Pointers_LR_Entry(a,b,c,reinterpret_cast<std::uint64_t>(origin));
    };
    if (last - first - 1 > 40) {
        const auto step = (last - first) >> 3;
        median(first,first+step,first+step*2); median(pivot-step,pivot,pivot+step);
        median(last-1-step*2,last-1-step,last-1); median(first+step,pivot,last-1-step);
    } else median(first,pivot,last-1);
    auto** pend = pivot + 1;
    while (first < pivot) {
        auto* a = pivot[-1]; auto* b = *pivot;
        if (!a || !b || Distance_YX(b,origin) > Distance_XY(a,origin) || Distance_YX(a,origin) > Distance_YX(b,origin)) break;
        --pivot;
    }
    while (pend < last) {
        auto* a = *pend; auto* b = *pivot;
        if (!a || !b || Distance_YX(b,origin) > Distance_YX(a,origin) || Distance_YX(a,origin) > Distance_YX(b,origin)) break;
        ++pend;
    }
    auto** right = pend; auto** left = pivot;
    for (;;) {
        for (; right < last; ++right) {
            auto* p = *pivot; auto* r = *right;
            if (!p) continue;
            if (!r) break;
            if (Distance_YX(r,origin) > Distance_YX(p,origin)) continue;
            if (Distance_YX(p,origin) > Distance_XY(r,origin)) break;
            if (pend != right) Swap(pend,right);
            ++pend;
        }
        for (; first < left; --left) {
            auto* candidate = left[-1]; auto* p = *pivot;
            if (!candidate) continue;
            if (!p) break;
            if (Distance_YX(p,origin) > Distance_XY(candidate,origin)) continue;
            if (Distance_YX(candidate,origin) > Distance_YX(p,origin)) break;
            --pivot;
            if (pivot != left - 1) Swap(pivot,left-1);
        }
        if (left == first) {
            if (right == last) {
                auto** out = static_cast<void**>(result); out[0] = pivot; out[1] = pend; return result;
            }
            if (pend != right) Swap(pivot,pend);
            ++pend; Swap(pivot,right); ++pivot; ++right;
        } else {
            --left;
            if (right == last) {
                --pivot;
                if (left != pivot) Swap(left,pivot);
                --pend; Swap(pivot,pend);
            } else { Swap(right,left); ++right; }
        }
    }
}
REIMPL_REPLACE(0x1402990e0, leaf::Partition_Object_Distance_LR);

void* Construct_Game_Object_Manager_LR(void* self) {
    auto* object = static_cast<ObjectManager*>(self);
    game::Construct_Signal_Generator(self);
    gameobject::Install_Registry_Table(self);
    object->State = 0; object->A28 = 0; object->A30 = 0;
    Initialize_Reference_List(object->All);
    auto& map = object->Map;
    *reinterpret_cast<std::uint8_t*>(&map.Unknown) = 0; map.MaxLoad = 0;
    map.Head = nullptr; map.Size = 0;
    auto* head = static_cast<Links*>(game_stl::Game_New(0x20)); head->Next = head; head->Previous = head;
    map.Head = head; map.Buckets = nullptr; map.LastBucket = nullptr; map.EndBucket = nullptr;
    map.Mask = 7; map.BucketCount = 8; map.MaxLoad = 1.0f;
    Assign_Qword_Storage_KO(&map.Buckets, 16, reinterpret_cast<std::uint64_t>(head));
    object->A_C0 = 0; object->A_C8 = 0; object->A_D0 = 0; object->A_D8 = 0; object->A_E0 = 0;
    for (auto& list : object->ListsE8) Initialize_Reference_List(list);
    object->A1C0 = 0;
    for (auto& list : object->Lists1C8) Initialize_Reference_List(list);
    Initialize_Vector(object->Vectors3C0[0], 0x140800488);
    Initialize_Vector(object->Vectors3C0[1], 0x14085b960);
    Initialize_Vector(object->Vectors3C0[2], 0x140800488);
    Initialize_Reference_List(object->MultiList);
    engine::modes::Construct_Perception_List(&object->MultiList,engine::modes::Perception_List_Kind::Objects);
    Initialize_Vector(object->Vectors450[0], 0x140800488);
    Initialize_Vector(object->Vectors450[1], 0x14085b988);
    Initialize_Vector(object->Vectors450[2], 0x14085b988);
    leaf_ei::Init_Two_Subobjects_And_Counters(object->Pair498);
    object->A540 = 0; object->A548 = 0; object->A550 = 0; object->A558 = 0;
    Initialize_Reference_List(object->Lists560[0]); Initialize_Reference_List(object->Lists560[1]);
    Initialize_Vector(object->Creation, 0x14085b998);
    object->A608 = 0; object->A610 = 0; object->State61C = 0; object->Flags634 = 0; object->Flags63C = 0;
    object->Index618 = -1; object->Mask620 = 0x4ffffff; object->Index624 = -1;
    object->Seeds[0] = 0x5d5e0b6b; object->Seeds[1] = 0x5d5e0b6b; object->Seeds[2] = 0x5d5e0b6b;
    object->Index638 = -1; object->Enabled = 1; return self;
}
REIMPL_REPLACE(0x14029a0c0, leaf::Construct_Game_Object_Manager_LR);

std::uint32_t Build_Quad_Vertices_LR(void* self, void* input, std::int32_t* index) {
    auto* owner = static_cast<QuadOwner*>(self); auto* records = static_cast<game_stl::Vector<QuadRecord>*>(input);
    *index = -1;
    if (!owner->Enabled) return 0;
    const auto count = static_cast<std::int32_t>(records->Last - records->First);
    if (count == 0) return 0;
    void* storage;
    Take_Record_Slot_KK_Entry(static_cast<std::int32_t>(static_cast<std::uint32_t>(count) * 4), &storage, index);
    auto* output = static_cast<Vertex*>(storage);
    for (std::int64_t i = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1); i >= 0; --i, output += 4) {
        const auto& r = records->First[i];
        const float left = owner->Left, top = owner->Top;
        const float dx = owner->Right - left, dy = owner->Bottom - top;
        const float invX = 1.0f / dx, invY = 1.0f / dy;
        float centerX = (r.X - left) / dx, centerY = (r.Y - top) / dy;
        const auto flip = owner->Flip;
        if (flip) { centerX = 1.0f - centerX; centerY = 1.0f - centerY; }
        centerX = ((centerX - 0.5f) + centerX) - 0.5f;
        centerY = ((centerY - 0.5f) + centerY) - 0.5f;
        float x0, y0, x1, y1, x2, y2, x3, y3;
        if (r.FixedSize) {
            x0 = centerX - r.RadiusX; x1 = centerX - r.RadiusX;
            x2 = r.RadiusX + centerX; x3 = r.RadiusX + centerX;
            y0 = centerY - r.RadiusY; y1 = centerY - -r.RadiusY;
            y2 = r.RadiusY + centerY; y3 = -r.RadiusY + centerY;
        } else {
            float lowY = ((r.Y - r.HalfY) - top) * invY;
            float lowX = ((r.X - r.HalfX) - left) * invX;
            float a = lowX, b = lowY;
            if (flip) { a = 1.0f - lowX; b = 1.0f - lowY; }
            float highY = ((r.HalfY + r.Y) - top) * invY;
            x0 = ((a - 0.5f) + a) - 0.5f; y0 = ((b - 0.5f) + b) - 0.5f;
            a = highY;
            if (flip) { a = 1.0f - highY; lowX = 1.0f - lowX; }
            x1 = ((lowX - 0.5f) + lowX) - 0.5f; y1 = ((a - 0.5f) + a) - 0.5f;
            float highX = ((r.HalfX + r.X) - left) * invX;
            if (flip) {
                y2 = (1.0f - highY) + (1.0f - highY);
                x2 = (1.0f - highX) + (1.0f - highX);
                lowY = 1.0f - lowY; highX = 1.0f - highX;
            } else { x2 = highX + highX; y2 = highY + highY; }
            y2 -= 1.0f; x2 -= 1.0f;
            x3 = (highX + highX) - 1.0f; y3 = (lowY + lowY) - 1.0f;
        }
        // UCOMISS/JE also skips the rotation for an unordered angle.
        if (r.Angle > 0.0f || r.Angle < 0.0f) {
            Matrix34 matrix{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
            Rotate_Matrix_Z_BP(&matrix, r.Angle * 0x1.1df46ap-6f - 0x1.921fb6p+0f);
            if (flip) Rotate_Matrix_Z_BP(&matrix, (0x1.921fb6p+1f));
            const auto rotate = [&](float& x, float& y) {
                const float ax = x - centerX, ay = y - centerY;
                x = (matrix.M[0][1] * ay + matrix.M[0][0] * ax) + centerX;
                y = (matrix.M[1][1] * ay + matrix.M[1][0] * ax) + centerY;
            };
            rotate(x0,y0); rotate(x1,y1); rotate(x2,y2); rotate(x3,y3);
        }
        const float vBottom = r.V + r.Height;
        const float uRight = r.Width + r.U;
        const float u0 = r.FlipUV ? r.U + r.Width : r.U;
        const float v1 = r.FlipUV ? vBottom : r.V;
        const float u2 = r.FlipUV ? r.U : uRight;
        const float v3 = r.FlipUV ? r.V : vBottom;
        output[0] = {x0,y0,0,r.Color,u0,vBottom};
        output[1] = {x1,y1,0,r.Color,r.U,v1};
        output[2] = {x2,y2,0,r.Color,u2,r.V};
        output[3] = {x3,y3,0,r.Color,uRight,v3};
    }
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x14026ba90, leaf::Build_Quad_Vertices_LR);

void Build_Radial_Fan_LR(void*, void* self, void** vertices, void** indices, std::uint16_t* base) {
    auto* owner = static_cast<FanOwner*>(self);
    auto percent = owner->Percent;
    if (percent == 100) return;
    if (percent < 0) { percent = 0; owner->Percent = percent; }
    else if (percent > 100) { percent = 100; owner->Percent = percent; }
    auto* output = static_cast<Vertex*>(*vertices); auto* triangles = static_cast<std::uint16_t*>(*indices);
    const float width = owner->Width * owner->Scale, height = owner->Height * owner->Scale;
    const float du = owner->U1 - owner->U0, dv = owner->V1 - owner->V0;
    const float top = height / 2.0f + owner->Y, left = owner->X - width / 2.0f;
    // Exact UV pairs from original .rdata 85d6c0/e0/f0/d0/b0, in copy order.
    constexpr float points[10][2] = {{0.5f,0.5f},{0.5f,0},{1,0},{1,0.5f},
        {1,1},{0.5f,1},{0,1},{0,0.5f},{0,0},{0.5f,0}};
    constexpr std::uint8_t horizontal[8] = {1,0,0,1,1,0,0,1};
    const float step = 100.0f / 8.0f;
    const auto segment = _mm_cvttss_si32(_mm_set_ss(static_cast<float>(percent) / step));
    output[0] = {width * 0.5f + left, top - height * 0.5f, 0, Packed_Color(owner), du * 0.5f + owner->U0, dv * 0.5f + owner->V0};
    std::int32_t count = 1;
    for (std::int64_t point = segment + 1; point < 10; ++point, ++count) {
        const float px = points[point][0], py = points[point][1];
        float x = width * px + left, y = top - height * py;
        float u = du * px + owner->U0, v = dv * py + owner->V0;
        if (count == 1) {
            const float p = static_cast<float>(owner->Percent);
            const float fraction = (p - static_cast<float>(_mm_cvttss_si32(_mm_set_ss(p / step))) * step) / step;
            if (horizontal[segment]) {
                const float delta = (points[point + 1][0] - px) * fraction;
                u = (du * px + owner->U0) + delta * du;
                x = (width * px + left) + delta * width;
            } else {
                const float delta = (points[point + 1][1] - py) * fraction;
                v = (dv * py + owner->V0) + delta * dv;
                y = (top - height * py) - delta * height;
            }
        }
        output[count] = {x,y,0,Packed_Color(owner),u,v};
    }
    for (std::int64_t i = segment; i < 8; ++i) {
        triangles[0] = *base;
        triangles[1] = static_cast<std::uint16_t>((i + 1 - segment) + *base);
        triangles[2] = static_cast<std::uint16_t>((i + 2 - segment) + *base);
        triangles += 3;
    }
    *base = static_cast<std::uint16_t>(*base + count); *indices = triangles; *vertices = output + count;
}
REIMPL_REPLACE(0x1403078c0, leaf::Build_Radial_Fan_LR);
} // namespace leaf
