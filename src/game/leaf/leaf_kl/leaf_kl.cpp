#include "game/maps/catalog.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_case.hpp"
// Ready-retry leaf group kl. Original routine names are unknown.
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "core/hook.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <intrin.h>
#include <xmmintrin.h>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace game { std::uint32_t crc32_bytes(const void*, std::uint32_t, std::uint32_t) noexcept; }
namespace {
#define FIELD_CHECK(T, F, O) static_assert(offsetof(T, F) == O)
// Render/shape record: 0x54-byte stride confirmed in both copy loops and
// 0x14035ac50. The two bytes at +0x3e are padding and must not be copied.
#pragma pack(push, 4)
struct Shape_Record {
    std::uint32_t Kind;
    float Position[3];
    float Center[3];
    float Half_Extent[3];
    std::uint64_t Resource;
    std::uint64_t Context;
    std::uint32_t Color;
    std::uint8_t Mode;
    std::uint8_t Enabled;
    std::uint8_t Padding_3e[2];
    float Scale_X;
    float Scale_Y;
    float Rotation[3];
};
#pragma pack(pop)
static_assert(sizeof(Shape_Record) == 0x54);
FIELD_CHECK(Shape_Record, Kind, 0); FIELD_CHECK(Shape_Record, Position, 4);
FIELD_CHECK(Shape_Record, Center, 0x10); FIELD_CHECK(Shape_Record, Half_Extent, 0x1c);
FIELD_CHECK(Shape_Record, Resource, 0x28); FIELD_CHECK(Shape_Record, Context, 0x30);
FIELD_CHECK(Shape_Record, Color, 0x38); FIELD_CHECK(Shape_Record, Mode, 0x3c);
FIELD_CHECK(Shape_Record, Enabled, 0x3d); FIELD_CHECK(Shape_Record, Scale_X, 0x40);
FIELD_CHECK(Shape_Record, Scale_Y, 0x44); FIELD_CHECK(Shape_Record, Rotation, 0x48);
// The original stride is 84, so the qword members are only four-byte aligned.

void Copy_Shape(Shape_Record* to, const Shape_Record* from) {
    to->Kind = from->Kind;
    for (int i = 0; i != 3; ++i) to->Position[i] = from->Position[i];
    for (int i = 0; i != 3; ++i) to->Center[i] = from->Center[i];
    for (int i = 0; i != 3; ++i) to->Half_Extent[i] = from->Half_Extent[i];
    // These qwords are copied as four sequential dword loads/stores.
    auto copy_word = [](std::uint64_t& dst, const std::uint64_t& src) {
        auto* d = reinterpret_cast<std::uint32_t*>(&dst);
        const auto* s = reinterpret_cast<const std::uint32_t*>(&src);
        d[0] = s[0]; d[1] = s[1];
    };
    copy_word(to->Resource, from->Resource); copy_word(to->Context, from->Context);
    to->Color = from->Color; to->Mode = from->Mode; to->Enabled = from->Enabled;
    to->Scale_X = from->Scale_X; to->Scale_Y = from->Scale_Y;
    for (int i = 0; i != 3; ++i) to->Rotation[i] = from->Rotation[i];
}

// GameObjectTypeClass's packed option flags at +0x10 of the complete object
// (caller 0x140367250). Names describe the packed flag groups; byte 0x62
// is deliberately left untouched by the original constructor.
#pragma pack(push, 1)
struct Type_Option_Flags {
    std::uint64_t Flags_00;
    std::uint64_t Flags_08;
    std::uint64_t Flags_10;
    std::uint32_t Flags_18;
    std::uint64_t Flags_1c;
    std::uint64_t Flags_24;
    std::uint64_t Flags_2c;
    std::uint64_t Flags_34;
    std::uint32_t Flags_3c;
    std::uint64_t Flags_40;
    std::uint64_t Flags_48;
    std::uint64_t Flags_50;
    std::uint64_t Flags_58;
    std::uint16_t Flags_60;
    std::uint8_t Padding_62;
    std::uint32_t Flags_63;
    std::uint64_t Flags_67;
    std::uint32_t Flags_6f;
    std::uint64_t Flags_73;
    std::uint32_t Flags_7b;
    std::uint32_t Flags_7f;
    std::uint64_t Flags_83;
    std::uint32_t Flags_8b;
    std::uint64_t Flags_8f;
    std::uint32_t Flags_97;
    std::uint32_t Flags_9b;
    std::uint64_t Flags_9f;
    std::uint64_t Flags_a7;
    std::uint64_t Flags_af;
    std::uint32_t Flags_b7;
    std::uint32_t Flags_bb;
    std::uint32_t Flags_bf;
    std::uint32_t Flags_c3;
    std::uint32_t Flags_c7;
    std::uint32_t Flags_cb;
    std::uint32_t Flags_cf;
    std::uint32_t Flags_d3;
    std::uint16_t Flags_d7;
    std::uint8_t Flags_d9;
};
#pragma pack(pop)
FIELD_CHECK(Type_Option_Flags, Flags_00, 0x0);
FIELD_CHECK(Type_Option_Flags, Flags_08, 0x8);
FIELD_CHECK(Type_Option_Flags, Flags_10, 0x10);
FIELD_CHECK(Type_Option_Flags, Flags_18, 0x18);
FIELD_CHECK(Type_Option_Flags, Flags_1c, 0x1c);
FIELD_CHECK(Type_Option_Flags, Flags_24, 0x24);
FIELD_CHECK(Type_Option_Flags, Flags_2c, 0x2c);
FIELD_CHECK(Type_Option_Flags, Flags_34, 0x34);
FIELD_CHECK(Type_Option_Flags, Flags_3c, 0x3c);
FIELD_CHECK(Type_Option_Flags, Flags_40, 0x40);
FIELD_CHECK(Type_Option_Flags, Flags_48, 0x48);
FIELD_CHECK(Type_Option_Flags, Flags_50, 0x50);
FIELD_CHECK(Type_Option_Flags, Flags_58, 0x58);
FIELD_CHECK(Type_Option_Flags, Flags_60, 0x60);
FIELD_CHECK(Type_Option_Flags, Flags_63, 0x63);
FIELD_CHECK(Type_Option_Flags, Flags_67, 0x67);
FIELD_CHECK(Type_Option_Flags, Flags_6f, 0x6f);
FIELD_CHECK(Type_Option_Flags, Flags_73, 0x73);
FIELD_CHECK(Type_Option_Flags, Flags_7b, 0x7b);
FIELD_CHECK(Type_Option_Flags, Flags_7f, 0x7f);
FIELD_CHECK(Type_Option_Flags, Flags_83, 0x83);
FIELD_CHECK(Type_Option_Flags, Flags_8b, 0x8b);
FIELD_CHECK(Type_Option_Flags, Flags_8f, 0x8f);
FIELD_CHECK(Type_Option_Flags, Flags_97, 0x97);
FIELD_CHECK(Type_Option_Flags, Flags_9b, 0x9b);
FIELD_CHECK(Type_Option_Flags, Flags_9f, 0x9f);
FIELD_CHECK(Type_Option_Flags, Flags_a7, 0xa7);
FIELD_CHECK(Type_Option_Flags, Flags_af, 0xaf);
FIELD_CHECK(Type_Option_Flags, Flags_b7, 0xb7);
FIELD_CHECK(Type_Option_Flags, Flags_bb, 0xbb);
FIELD_CHECK(Type_Option_Flags, Flags_bf, 0xbf);
FIELD_CHECK(Type_Option_Flags, Flags_c3, 0xc3);
FIELD_CHECK(Type_Option_Flags, Flags_c7, 0xc7);
FIELD_CHECK(Type_Option_Flags, Flags_cb, 0xcb);
FIELD_CHECK(Type_Option_Flags, Flags_cf, 0xcf);
FIELD_CHECK(Type_Option_Flags, Flags_d3, 0xd3);
FIELD_CHECK(Type_Option_Flags, Flags_d7, 0xd7);
FIELD_CHECK(Type_Option_Flags, Flags_d9, 0xd9);

struct Filter_Source { std::uint8_t Padding[0x30]; void** Items; std::int32_t Count; };
FIELD_CHECK(Filter_Source, Items, 0x30); FIELD_CHECK(Filter_Source, Count, 0x38);
struct Triple { float X, Y, Z; };
static_assert(sizeof(Triple) == 12);
FIELD_CHECK(Triple, X, 0); FIELD_CHECK(Triple, Y, 4); FIELD_CHECK(Triple, Z, 8);
struct Truncate_Owner {
    std::uint8_t Padding[0xa0]; game_stl::Vector<Triple> Triples;
    std::uint8_t Padding_b8[0x18]; game_stl::Vector<std::uint32_t> Indices;
};
FIELD_CHECK(Truncate_Owner, Triples, 0xa0); FIELD_CHECK(Truncate_Owner, Indices, 0xd0);
// MSVC map<uint32, pointer> node and header, from the lower-bound walks.
struct Name_Node {
    Name_Node* Left; Name_Node* Parent; Name_Node* Right;
    std::uint8_t Color, IsNil; std::uint8_t Padding[6];
    std::uint32_t Key; std::uint8_t Padding_24[4]; void* Value;
};
FIELD_CHECK(Name_Node, Left, 0); FIELD_CHECK(Name_Node, Parent, 8);
FIELD_CHECK(Name_Node, Right, 0x10); FIELD_CHECK(Name_Node, IsNil, 0x19);
FIELD_CHECK(Name_Node, Key, 0x20); FIELD_CHECK(Name_Node, Value, 0x28);
struct Name_Map { Name_Node* Head; std::uint64_t Size; };
FIELD_CHECK(Name_Map, Head, 0); FIELD_CHECK(Name_Map, Size, 8);
struct Name_Registry { std::uint8_t Padding[0x28]; Name_Map Names; };
FIELD_CHECK(Name_Registry, Names, 0x28);
struct Indexed_Value { std::uint8_t Padding[0x88]; std::uint32_t Index; };
FIELD_CHECK(Indexed_Value, Index, 0x88);
struct Filtered_Value { std::uint8_t Padding[0xc8]; std::uint8_t Flag_C8, Flag_C9; };
FIELD_CHECK(Filtered_Value, Flag_C8, 0xc8); FIELD_CHECK(Filtered_Value, Flag_C9, 0xc9);
struct Filtered_Map { std::uint8_t Padding[8]; Name_Map Names; };
FIELD_CHECK(Filtered_Map, Names, 8);
Name_Node* Find_Name(Name_Map* map, std::uint32_t key) {
    auto* candidate = map->Head;
    for (auto* node = map->Head->Parent; !node->IsNil;) {
        if (node->Key < key) node = node->Right;
        else { candidate = node; node = node->Left; }
    }
    return !candidate->IsNil && candidate->Key <= key && candidate != map->Head ? candidate : nullptr;
}
template<std::size_t N> std::uint32_t Uppercase_Crc(const game_stl::String* text) {
    char buffer[N];
    const char* source = text->c_str(); char* dest = buffer;
    do { *dest++ = *source; } while (*source++ != 0);
    foundation::Uppercase(buffer);
    return game::crc32_bytes(buffer, static_cast<std::uint32_t>(std::strlen(buffer)), 0);
}
// Object position/orientation and type fields consumed by 0x140440be0.
struct Type_Extent {
    std::uint8_t Padding[0x1688]; std::uint32_t Index;
    std::uint8_t Padding_168c[0x48]; float Extent;
};
FIELD_CHECK(Type_Extent, Index, 0x1688); FIELD_CHECK(Type_Extent, Extent, 0x16d4);
struct Spatial_Object {
    std::uint8_t Padding[0x78]; Triple Position; Triple Orientation;
    std::uint8_t Padding_90[0x208]; Type_Extent* Type;
};
FIELD_CHECK(Spatial_Object, Position, 0x78); FIELD_CHECK(Spatial_Object, Orientation, 0x84);
FIELD_CHECK(Spatial_Object, Type, 0x298);
struct Spatial_State {
    std::uint64_t Link_A, Link_B, Link_C; Spatial_Object* Object;
    std::uint32_t State; Triple Position; Triple Orientation;
    float Angle_Limit; float Scale; std::uint32_t Scale_Padding;
    float Radius; std::uint32_t Radius_Padding; std::uint64_t Reserved_50;
    std::uint32_t Flags; std::uint32_t Mode; std::uint8_t Enabled;
    std::uint8_t Padding_61[3]; std::uint32_t Reserved_64;
    float Weight; std::uint32_t Reserved_6c; std::uint32_t Reserved_70;
    std::uint8_t Padding_74[4]; std::uint64_t Slots[6]; std::uint32_t Type_Index;
};
FIELD_CHECK(Spatial_State, Link_A, 0x0);
FIELD_CHECK(Spatial_State, Link_B, 0x8);
FIELD_CHECK(Spatial_State, Link_C, 0x10);
FIELD_CHECK(Spatial_State, Object, 0x18);
FIELD_CHECK(Spatial_State, State, 0x20);
FIELD_CHECK(Spatial_State, Position, 0x24);
FIELD_CHECK(Spatial_State, Orientation, 0x30);
FIELD_CHECK(Spatial_State, Angle_Limit, 0x3c);
FIELD_CHECK(Spatial_State, Scale, 0x40);
FIELD_CHECK(Spatial_State, Scale_Padding, 0x44);
FIELD_CHECK(Spatial_State, Radius, 0x48);
FIELD_CHECK(Spatial_State, Radius_Padding, 0x4c);
FIELD_CHECK(Spatial_State, Reserved_50, 0x50);
FIELD_CHECK(Spatial_State, Flags, 0x58);
FIELD_CHECK(Spatial_State, Mode, 0x5c);
FIELD_CHECK(Spatial_State, Enabled, 0x60);
FIELD_CHECK(Spatial_State, Reserved_64, 0x64);
FIELD_CHECK(Spatial_State, Weight, 0x68);
FIELD_CHECK(Spatial_State, Reserved_6c, 0x6c);
FIELD_CHECK(Spatial_State, Reserved_70, 0x70);
FIELD_CHECK(Spatial_State, Slots, 0x78);
FIELD_CHECK(Spatial_State, Type_Index, 0xa8);

struct Named_Record { game_stl::String Name; std::uint8_t Padding[0xd0]; };
static_assert(sizeof(Named_Record) == 0xf0); FIELD_CHECK(Named_Record, Name, 0);
struct Named_Array { Named_Record* Items; std::int32_t Count; };
FIELD_CHECK(Named_Array, Items, 0); FIELD_CHECK(Named_Array, Count, 8);
struct Cached_File { game_stl::String Filename; std::uint8_t Padding[0x98]; std::uint32_t Crc; };
FIELD_CHECK(Cached_File, Filename, 0); FIELD_CHECK(Cached_File, Crc, 0xb8);
struct List_Record {
    std::uint64_t First, Second; std::uint32_t Mask; std::uint8_t Padding_14[4];
    game_stl::List List; std::uint8_t Padding_28[0x10]; std::uint64_t Reserved;
    game_stl::String Name; std::uint16_t Flags; std::uint8_t Enabled;
};
FIELD_CHECK(List_Record, First, 0); FIELD_CHECK(List_Record, Second, 8);
FIELD_CHECK(List_Record, Mask, 0x10); FIELD_CHECK(List_Record, List, 0x18);
FIELD_CHECK(List_Record, Reserved, 0x38); FIELD_CHECK(List_Record, Name, 0x40);
FIELD_CHECK(List_Record, Flags, 0x60); FIELD_CHECK(List_Record, Enabled, 0x62);
struct Record24 { std::uint64_t Pair[2]; std::uint64_t Value; };
static_assert(sizeof(Record24) == 24); FIELD_CHECK(Record24, Pair, 0); FIELD_CHECK(Record24, Value, 16);
struct Owned_Text { char* Text; std::uint64_t Metadata; };
FIELD_CHECK(Owned_Text, Text, 0); FIELD_CHECK(Owned_Text, Metadata, 8);
// The bucket entries refer to a doubly linked, signed-key-ordered list.
struct Hash_Node {
    Hash_Node* Next; Hash_Node* Previous; std::int32_t Key; std::uint8_t Padding[4];
    std::uint64_t Value, Auxiliary; std::uint32_t State;
};
FIELD_CHECK(Hash_Node, Previous, 8); FIELD_CHECK(Hash_Node, Key, 0x10);
FIELD_CHECK(Hash_Node, Value, 0x18); FIELD_CHECK(Hash_Node, Auxiliary, 0x20); FIELD_CHECK(Hash_Node, State, 0x28);
struct Bucket { Hash_Node* First; Hash_Node* Last; };
FIELD_CHECK(Bucket, First, 0); FIELD_CHECK(Bucket, Last, 8); static_assert(sizeof(Bucket) == 16);
struct Hash_Map {
    Hash_Node* Head; std::uint8_t Padding_08[8]; Bucket* Buckets;
    std::uint8_t Padding_18[0x10]; std::uint64_t Mask;
};
FIELD_CHECK(Hash_Map, Head, 0); FIELD_CHECK(Hash_Map, Buckets, 0x10); FIELD_CHECK(Hash_Map, Mask, 0x28);
struct Hash_Owner { std::uint8_t Padding[0xe8]; Hash_Map Map; };
FIELD_CHECK(Hash_Owner, Map, 0xe8);
struct Hash_Key { std::uint8_t Padding[0x50]; std::uint32_t Key; };
FIELD_CHECK(Hash_Key, Key, 0x50);
std::uint64_t Hash_Bucket(std::uint32_t key) {
    const auto value = (key ^ 0xdeadbeefU) & 0x7fffffffU;
    const auto reduced = static_cast<std::int32_t>((value % 0x1f31dU) * 0x41a7U - (value / 0x1f31dU) * 0xb14U);
    const auto hash = reduced < 0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(reduced) + 0x7fffffffU) : reduced;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash));
}
Hash_Node* Find_Hash_Node(Hash_Map* map, std::uint32_t key) {
    auto& bucket = map->Buckets[Hash_Bucket(key) & map->Mask];
    auto* node = bucket.Last;
    if (node == map->Head) return nullptr;
    while (static_cast<std::int32_t>(key) < node->Key) {
        if (node == bucket.First) return nullptr;
        node = node->Previous;
    }
    return node->Key < static_cast<std::int32_t>(key) ? nullptr : node;
}
// Intrusive object list: the member pointer at node+0x18 points to object+0x18.
struct Proximity_Type { std::uint8_t Padding[0x1df8]; float Radius; };
FIELD_CHECK(Proximity_Type, Radius, 0x1df8);
struct Proximity_Object {
    std::uint8_t Padding[0x18]; std::uint8_t Member[0x60]; Triple Position;
    std::uint8_t Padding_84[0x214]; Proximity_Type* Type;
};
FIELD_CHECK(Proximity_Object, Member, 0x18); FIELD_CHECK(Proximity_Object, Position, 0x78);
FIELD_CHECK(Proximity_Object, Type, 0x298);
struct Object_Node { Object_Node* Next; Object_Node* Previous; std::uint64_t Unused; void* Member; };
FIELD_CHECK(Object_Node, Previous, 8); FIELD_CHECK(Object_Node, Member, 0x18);
struct Object_List_Owner { std::uint8_t Padding[0x2f0]; Object_Node Head; };
FIELD_CHECK(Object_List_Owner, Head, 0x2f0);
struct Proximity_Query { std::uint8_t Padding[0x18]; Object_List_Owner* Owner; };
FIELD_CHECK(Proximity_Query, Owner, 0x18);
struct Thread_Block { std::uint8_t Padding[0xd4]; std::int32_t Epoch; };
FIELD_CHECK(Thread_Block, Epoch, 0xd4);
void Enter_Guard(std::uintptr_t guard, std::uintptr_t destructor) {
    auto** blocks = reinterpret_cast<Thread_Block**>(__readgsqword(0x58));
    const auto epoch = blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch;
    auto* state = reimpl::at<std::int32_t>(guard);
    if (*state <= epoch) return;
    reimpl::call<void>(0x14076a054, state);
    if (*state == -1) {
        reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
        reimpl::call<void>(0x140769ff4, state);
    }
}
void* Find_Record(Named_Array* array, const game_stl::String* key) {
    for (std::int32_t i = 0; i < array->Count; ++i) {
        auto* record = array->Items + i;
        if (record && foundation::Compare_Case_Insensitive(record->Name.c_str(), key->c_str()) == 0) return record;
    }
    return nullptr;
}
#undef FIELD_CHECK
} // namespace

namespace leaf {
void* Copy_Shape_Range_KL(void*, void* first, void* last, void* output) {
    auto* dest = static_cast<Shape_Record*>(output);
    for (auto* source = static_cast<Shape_Record*>(first); source != last; ++source, ++dest) Copy_Shape(dest, source);
    return dest;
}
REIMPL_REPLACE(0x140359f00, leaf::Copy_Shape_Range_KL);
void Copy_Shape_Range_Void_KL(void*, void* first, void* last, void* output) {
    auto* dest = static_cast<Shape_Record*>(output);
    for (auto* source = static_cast<Shape_Record*>(first); source != last; ++source, ++dest) Copy_Shape(dest, source);
}
REIMPL_REPLACE(0x14035a000, leaf::Copy_Shape_Range_Void_KL);
void* Construct_Shape_Record_KL(void* self) {
    auto* record = static_cast<Shape_Record*>(self);
    // .rdata: 0x140819920=-0.5, 0x14080080c=-1, 0x1408007c0=0.5.
    const float half = -0.5f * -1.0f;
    record->Kind = 1; record->Position[0] = 0; record->Position[1] = 0; record->Position[2] = 0;
    record->Context = 0; record->Resource = 0; record->Color = 0xffffffffU;
    record->Rotation[0] = 0; record->Rotation[1] = 0; record->Rotation[2] = 0;
    record->Half_Extent[0] = std::fabs(half - -0.5f);
    record->Center[0] = (half - 0.5f) * 0.5f;
    record->Mode = 0; record->Enabled = 1;
    record->Center[2] = (half - 0.5f) * 0.5f;
    record->Scale_X = 0.1f; record->Scale_Y = 0.1f;
    record->Center[1] = (half - 0.5f) * 0.5f;
    record->Half_Extent[1] = std::fabs(half - -0.5f);
    record->Half_Extent[0] *= 0.5f; record->Half_Extent[1] *= 0.5f;
    record->Half_Extent[2] = std::fabs(half - -0.5f); record->Half_Extent[2] *= 0.5f;
    return self;
}
REIMPL_REPLACE(0x14035ac50, leaf::Construct_Shape_Record_KL);
void* Construct_Type_Option_Flags_KL(void* self) {
    auto* flags = static_cast<Type_Option_Flags*>(self);
    flags->Flags_00 = 0x10000;
    flags->Flags_08 = 0x1000000;
    flags->Flags_10 = 0x10000;
    flags->Flags_18 = 0x1;
    flags->Flags_1c = 0x10000;
    flags->Flags_24 = 0x0;
    flags->Flags_2c = 0x1;
    flags->Flags_34 = 0x1000100;
    flags->Flags_3c = 0x0;
    flags->Flags_40 = 0x1000000;
    flags->Flags_48 = 0x0;
    flags->Flags_50 = 0x0;
    flags->Flags_58 = 0x1000000;
    flags->Flags_60 = 0x0;
    flags->Flags_63 = 0x0;
    flags->Flags_67 = 0x10000;
    flags->Flags_6f = 0x1000100;
    flags->Flags_73 = 0x101;
    flags->Flags_7b = 0x1000100;
    flags->Flags_7f = 0x1000000;
    flags->Flags_83 = 0x1000100;
    flags->Flags_8b = 0x0;
    flags->Flags_8f = 0x1000001;
    flags->Flags_97 = 0x10100;
    flags->Flags_9b = 0x1010000;
    flags->Flags_9f = 0x10101;
    flags->Flags_a7 = 0x1010000;
    flags->Flags_af = 0x1;
    flags->Flags_b7 = 0x1010100;
    flags->Flags_bb = 0x1000101;
    flags->Flags_bf = 0x100;
    flags->Flags_c3 = 0x100;
    flags->Flags_c7 = 0x1000100;
    flags->Flags_cb = 0x100;
    flags->Flags_cf = 0x100;
    flags->Flags_d3 = 0x10100;
    flags->Flags_d7 = 0x0;
    flags->Flags_d9 = 0x0;

    return self;
}
REIMPL_REPLACE(0x140367100, leaf::Construct_Type_Option_Flags_KL);
void Append_Filtered_Type_Pointers_KL(void* self, void* output, std::int32_t bit) {
    auto* source = static_cast<Filter_Source*>(self);
    auto* vector = static_cast<DynamicVectorClass<void*>*>(output);
    for (std::int32_t i = 0; i < source->Count; ++i) {
        if (!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(source->Items[i]), bit, -1)) continue;
        auto** items = source->Items; // Original saves this before a possible growth call.
        const auto capacity = vector->VectorMax;
        if (vector->ActiveCount >= capacity) {
            const auto step = capacity / 10 < 10 ? 10 : capacity / 10;
            Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(step), 0, 1);
        }
        vector->Vector[vector->ActiveCount] = items[i]; ++vector->ActiveCount;
    }
}
REIMPL_REPLACE(0x140407f60, leaf::Append_Filtered_Type_Pointers_KL);
void Truncate_Path_Arrays_KL(void* self, std::uint32_t index) {
    auto* owner = static_cast<Truncate_Owner*>(self);
    const auto triples = static_cast<std::uint64_t>(owner->Triples.Last - owner->Triples.First);
    if (triples > 1) {
        const auto last = static_cast<std::uint32_t>(triples) - 1;
        auto* end = owner->Triples.First + static_cast<std::uint64_t>(index < last ? index : last) + 1;
        if (end != owner->Triples.Last) owner->Triples.Last = end;
    }
    const auto indices = static_cast<std::uint64_t>(owner->Indices.Last - owner->Indices.First);
    if (indices > 1) {
        const auto last = static_cast<std::uint32_t>(indices) - 1;
        auto* end = owner->Indices.First + static_cast<std::uint64_t>(index < last ? index : last) + 1;
        if (end != owner->Indices.Last) {
            // The original subtracts the end pointer from itself: zero bytes.
            foundation::Move_Bytes( end, owner->Indices.Last, std::uint64_t{0});
            owner->Indices.Last = end;
        }
    }
}
REIMPL_REPLACE(0x140411560, leaf::Truncate_Path_Arrays_KL);
std::uint32_t Lookup_Name_Index_KL(void* self, const void* text) {
    auto* map = static_cast<Name_Map*>(self); auto* name = static_cast<const game_stl::String*>(text);
    if (!name->Size || !map->Size) return 0;
    auto* node = Find_Name(map, Uppercase_Crc<256>(name));
    return node && node->Value ? static_cast<Indexed_Value*>(node->Value)->Index : 0;
}
REIMPL_REPLACE(0x140427410, leaf::Lookup_Name_Index_KL);
void* Construct_Spatial_State_KL(void* self, void* object) {
    auto* state = static_cast<Spatial_State*>(self);
    state->Link_A = 0; state->Link_B = 0; state->Link_C = 0;
    state->Object = static_cast<Spatial_Object*>(object);
    state->Position.Y = 0; state->Position.Z = 0;
    state->Orientation.X = 0; state->Orientation.Y = 0; state->Orientation.Z = 0;
    state->Radius = 0; state->Radius_Padding = 0; state->Reserved_50 = 0;
    for (auto& slot : state->Slots) slot = 0;
    state->State = 0; state->Position.X = 0;
    state->Scale = 1; state->Scale_Padding = 0; state->Flags = 0; state->Mode = 0x1000000;
    state->Enabled = 0; state->Reserved_64 = 0;
    // .rdata 0x14086b828 (pi) * 0x140854f38 (2), double then float.
    state->Angle_Limit = static_cast<float>(3.141592653589793 * 2.0);
    state->Weight = 1; state->Reserved_6c = 0; state->Reserved_70 = 0; state->Type_Index = 0xffffffffU;
    if (state->Object) {
        state->Position = state->Object->Position;
        state->Orientation = static_cast<Spatial_Object*>(object)->Orientation;
        const float extent = tiny::Get_Float_Field<0x16d4>(static_cast<Spatial_Object*>(object)->Type);
        // .rdata 0x1408007e8=20 and 0x1408054d0=0.25, two mulss operations.
        state->Radius = (extent * 20.0f) * 0.25f;
        state->Type_Index = state->Object->Type->Index;
    }
    return self;
}
REIMPL_REPLACE(0x140440be0, leaf::Construct_Spatial_State_KL);
void* Lookup_Type_Name_KL(void* self, const void* text) {
    auto* map = &static_cast<Name_Registry*>(self)->Names;
    auto* name = static_cast<const game_stl::String*>(text);
    if (!name->Size || !map->Size) return nullptr;
    auto* node = Find_Name(map, Uppercase_Crc<272>(name));
    return node ? node->Value : nullptr;
}
REIMPL_REPLACE(0x140471360, leaf::Lookup_Type_Name_KL);
void* First_Filtered_Map_Value_KL(void* self, std::uint8_t flag_c9, std::uint8_t flag_c8) {
    auto* map = &static_cast<Filtered_Map*>(self)->Names;
    if (!map->Size) return nullptr;
    if (flag_c9 || flag_c8) {
        auto* node = map->Head->Left;
        while (node != map->Head) {
            auto* value = static_cast<Filtered_Value*>(node->Value);
            if (value && (!flag_c9 || value->Flag_C9) && (!flag_c8 || value->Flag_C8)) return value;
            if (!node->Right->IsNil) {
                node = node->Right;
                while (!node->Left->IsNil) node = node->Left;
            } else {
                auto* parent = node->Parent;
                while (!parent->IsNil && node == parent->Right) { node = parent; parent = parent->Parent; }
                node = parent;
            }
        }
    }
    // On a filter miss the original returns the first value anyway.
    return map->Head->Left->Value;
}
REIMPL_REPLACE(0x140479750, leaf::First_Filtered_Map_Value_KL);
void* Find_Named_Record_KL(void* self, const void* key) {
    return engine::maps::Find(*static_cast<engine::maps::Catalog*>(self),*static_cast<const game_stl::String*>(key));
}
REIMPL_REPLACE(0x14047bd60, leaf::Find_Named_Record_KL);
void* Find_Named_Record_Or_Default_KL(void* self, const void* key) {
    auto* result=engine::maps::Find(*static_cast<engine::maps::Catalog*>(self),*static_cast<const game_stl::String*>(key));
    return result?static_cast<void*>(result):engine::maps::Empty(0x140a2a190);
}
REIMPL_REPLACE(0x14047be50, leaf::Find_Named_Record_Or_Default_KL);
std::uint32_t Cached_File_Crc_KL(void*, void* record) {
    return engine::maps::CRC(static_cast<engine::maps::Record*>(record));
}
REIMPL_REPLACE(0x14047c580, leaf::Cached_File_Crc_KL);
void Destroy_List_Record_KL(void* self) {
    auto* record = static_cast<List_Record*>(self);
    record->Mask = 0x3fffff; record->First = 0; record->Second = 0;
    Clear_Node_List(&record->List);
    record->Reserved = 0; record->Name.Size = 0;
    if (record->Name.Capacity >= 16) record->Name.Pointer[0] = 0; else record->Name.Buffer[0] = 0;
    record->Flags = 0; record->Enabled = 0;
    game_stl::Tidy(&record->Name);
    Clear_Node_List(&record->List);
    // Both list helpers overwrite RDX before reading it; the tail target's
    // return is operator delete's void return (0x14027eb70).
    statics::Destroy_List<0x1404ad530, 0x40, 0x20>(reinterpret_cast<void**>(&record->List));
}
REIMPL_REPLACE(0x1404b3e40, leaf::Destroy_List_Record_KL);
void Reserve_Records24_KL(void* self, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<Record24>*>(self);
    const auto size = static_cast<std::uint64_t>(vector->Last - vector->First);
    auto* buffer = static_cast<Record24*>(statics::Allocate<0x18>(self, capacity));
    auto* dest = buffer;
    for (auto* source = vector->First, *last = vector->Last; source != last; ++source, ++dest) {
        std::memcpy(dest->Pair, source->Pair, 16); dest->Value = source->Value;
    }
    statics::Change_Vector_Array<0x18>(reinterpret_cast<std::uint8_t**>(vector), reinterpret_cast<std::uint8_t*>(buffer), size, capacity);
}
REIMPL_REPLACE(0x1404bde50, leaf::Reserve_Records24_KL);
void* Assign_Registered_Text_KL(void* self, const void* source) {
    return foundation::Assign_Name_Reference(self,source);
}
REIMPL_REPLACE(0x1404c4940, leaf::Assign_Registered_Text_KL);
void Update_Hash_Entry_KL(void* self, const void* key_object, std::uint64_t value, std::uint64_t auxiliary) {
    if (!key_object) return;
    auto* map = &static_cast<Hash_Owner*>(self)->Map;
    auto* node = Find_Hash_Node(map, static_cast<const Hash_Key*>(key_object)->Key);
    if (!node) node = map->Head;
    if (node != map->Head) { node->Value = value; node->Auxiliary = auxiliary; node->State = 0; }
}
REIMPL_REPLACE(0x1404d2b00, leaf::Update_Hash_Entry_KL);
bool Any_Unrelated_Object_In_Radius_KL(void* self, std::uint32_t key, const float* point) {
    auto* owner = static_cast<Proximity_Query*>(self)->Owner;
    auto* head = &owner->Head;
    for (auto* node = head->Previous; node != head; node = node->Previous) {
        Proximity_Object* object = nullptr;
        if (node->Member) {
            // Intrusive member-to-owner adjustment, not a field access.
            object = reinterpret_cast<Proximity_Object*>(static_cast<std::uint8_t*>(node->Member) - offsetof(Proximity_Object, Member));
        }
        if (!object || Relate_Flag_Owner_Pair_Entry(object, key, 0)) continue;
        const float radius = object->Type->Radius;
        if (radius <= 0) continue; // Unordered COMISS continues to the distance test.
        const float dx = object->Position.X - point[0]; const float dy = object->Position.Y - point[1];
        if (radius * radius > dx * dx + dy * dy) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1404d8d10, leaf::Any_Unrelated_Object_In_Radius_KL);
std::uint64_t Lookup_Global_Hash_Value_KL(std::uint32_t key) {
    auto* map = reinterpret_cast<Hash_Map*>(reinterpret_cast<char*>(&engine::ai::Global_Perception_Evaluators())+8);
    auto* node = Find_Hash_Node(map, key);
    return node && node != map->Head ? node->Value : 0;
}
REIMPL_REPLACE(0x1404dd450, leaf::Lookup_Global_Hash_Value_KL);
} // namespace leaf
