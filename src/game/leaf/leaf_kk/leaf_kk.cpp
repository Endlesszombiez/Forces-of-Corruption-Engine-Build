#include "game/factions/notice_text.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
// Original names unknown. Layouts below follow the assigned functions' loads,
// stores and element strides; callers and return-value evidence are in REPORT.txt.
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Dependency_Owner {
    std::uint8_t Unknown_00[0x30];
    std::uint32_t Link_Count;
    std::uint8_t Unknown_34[4];
    std::int32_t Cached_Index;
};
static_assert(offsetof(Dependency_Owner, Link_Count) == 0x30);
static_assert(offsetof(Dependency_Owner, Cached_Index) == 0x38);
struct Dependency_Link {
    Dependency_Link* Next;
    Dependency_Link* Previous;
    Dependency_Link* Next_Dependency;
    void* Destination;
    Dependency_Owner* Owner;
};
static_assert(sizeof(Dependency_Link) == 0x28);
static_assert(offsetof(Dependency_Link, Next) == 0);
static_assert(offsetof(Dependency_Link, Previous) == 8);
static_assert(offsetof(Dependency_Link, Next_Dependency) == 0x10);
static_assert(offsetof(Dependency_Link, Destination) == 0x18);
static_assert(offsetof(Dependency_Link, Owner) == 0x20);
struct Dependency_List {
    std::uint8_t Unknown_00[8];
    Dependency_Link* First;
};
static_assert(offsetof(Dependency_List, First) == 8);
struct Bit_Array {
    std::int32_t Count;
    std::uint8_t Unknown_04[4];
    void* Bits;
};
static_assert(offsetof(Bit_Array, Count) == 0);
static_assert(offsetof(Bit_Array, Bits) == 8);

// The constructor initializes only the first qword of each SSO buffer.
struct Empty_Wide_Text {
    std::uint64_t Buffer_First;
    std::uint64_t Buffer_Unwritten;
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Empty_Wide_Text) == 0x20);
static_assert(offsetof(Empty_Wide_Text, Buffer_First) == 0);
static_assert(offsetof(Empty_Wide_Text, Size) == 0x10);
static_assert(offsetof(Empty_Wide_Text, Capacity) == 0x18);
struct Wide_Name_Set {
    Empty_Wide_Text Names[12];
    std::uint16_t Flag;
    std::uint8_t Unknown_182[6];
    Empty_Wide_Text Extra_Names[2];
    std::uint64_t Tail;
};
static_assert(offsetof(Wide_Name_Set, Names) == 0);
static_assert(offsetof(Wide_Name_Set, Flag) == 0x180);
static_assert(offsetof(Wide_Name_Set, Extra_Names) == 0x188);
static_assert(offsetof(Wide_Name_Set, Tail) == 0x1c8);
static_assert(sizeof(Wide_Name_Set) == 0x1d0);

struct Axis_Sample {
    std::uint32_t Key;
    std::uint32_t Value;
    std::uint8_t Unknown_08[8];
};
static_assert(sizeof(Axis_Sample) == 0x10);
static_assert(offsetof(Axis_Sample, Value) == 4);
struct Axis_Table {
    std::uint8_t Unknown_00[0x10];
    std::uint8_t* Points_First;
    std::uint8_t* Points_Last;
    std::uint8_t Unknown_20[8];
    Axis_Sample* X_First;
    Axis_Sample* X_Last;
    std::uint8_t Unknown_38[8];
    Axis_Sample* Y_First;
    std::uint8_t Unknown_48[0x10];
    Axis_Sample* Z_First;
};
static_assert(offsetof(Axis_Table, Points_First) == 0x10);
static_assert(offsetof(Axis_Table, Points_Last) == 0x18);
static_assert(offsetof(Axis_Table, X_First) == 0x28);
static_assert(offsetof(Axis_Table, X_Last) == 0x30);
static_assert(offsetof(Axis_Table, Y_First) == 0x40);
static_assert(offsetof(Axis_Table, Z_First) == 0x58);
struct Dword_Triple { std::uint32_t X, Y, Z; };
static_assert(offsetof(Dword_Triple, X) == 0);
static_assert(offsetof(Dword_Triple, Y) == 4);
static_assert(offsetof(Dword_Triple, Z) == 8);
struct Record28 { std::uint32_t Values[7]; };
static_assert(sizeof(Record28) == 0x1c);
static_assert(offsetof(Record28, Values) == 0);
struct Record32 { std::uint8_t First_Half[16], Second_Half[16]; };
static_assert(sizeof(Record32) == 0x20);
static_assert(offsetof(Record32, First_Half) == 0);
static_assert(offsetof(Record32, Second_Half) == 0x10);
struct Quaternion_Angle {
    float Sine;
    float Angle;
    std::uint8_t Negate;
    std::uint8_t Linear;
};
static_assert(offsetof(Quaternion_Angle, Sine) == 0);
static_assert(offsetof(Quaternion_Angle, Angle) == 4);
static_assert(offsetof(Quaternion_Angle, Negate) == 8);
static_assert(offsetof(Quaternion_Angle, Linear) == 9);
struct String_List_Node {
    String_List_Node* Next;
    String_List_Node* Previous;
    game_stl::String Text;
    void* List;
    std::uint8_t Unknown_38[8];
};
static_assert(sizeof(String_List_Node) == 0x40);
static_assert(offsetof(String_List_Node, Next) == 0);
static_assert(offsetof(String_List_Node, Previous) == 8);
static_assert(offsetof(String_List_Node, Text) == 0x10);
static_assert(offsetof(String_List_Node, List) == 0x30);

struct Two_String_Record80 {
    std::uint32_t Id;
    std::uint32_t Tag;
    game_stl::String First;
    std::uint32_t Value;
    std::uint8_t Unknown_2c[4];
    game_stl::String Second;
};
static_assert(sizeof(Two_String_Record80) == 0x50);
static_assert(offsetof(Two_String_Record80, Id) == 0);
static_assert(offsetof(Two_String_Record80, Tag) == 4);
static_assert(offsetof(Two_String_Record80, First) == 8);
static_assert(offsetof(Two_String_Record80, Value) == 0x28);
static_assert(offsetof(Two_String_Record80, Second) == 0x30);
struct Two_String_Record72 {
    game_stl::String First;
    game_stl::String Second;
    std::uint8_t Unknown_40[8];
};
static_assert(sizeof(Two_String_Record72) == 0x48);
static_assert(offsetof(Two_String_Record72, First) == 0);
static_assert(offsetof(Two_String_Record72, Second) == 0x20);
// 0x14033f600 uses a different 0x50-byte record than the move routines.
struct Two_Leading_Strings80 {
    game_stl::String First;
    game_stl::String Second;
    std::uint8_t Unknown_40[0x10];
};
static_assert(sizeof(Two_Leading_Strings80) == 0x50);
static_assert(offsetof(Two_Leading_Strings80, First) == 0);
static_assert(offsetof(Two_Leading_Strings80, Second) == 0x20);

struct Quad_Vertex {
    float X, Y, Z;
    std::uint32_t Color;
    float U, V;
};
static_assert(sizeof(Quad_Vertex) == 0x18);
static_assert(offsetof(Quad_Vertex, X) == 0);
static_assert(offsetof(Quad_Vertex, Y) == 4);
static_assert(offsetof(Quad_Vertex, Z) == 8);
static_assert(offsetof(Quad_Vertex, Color) == 0xc);
static_assert(offsetof(Quad_Vertex, U) == 0x10);
static_assert(offsetof(Quad_Vertex, V) == 0x14);
struct Quad_Scales {
    std::uint8_t Unknown_00[0xf0];
    float UV[8];
};
static_assert(offsetof(Quad_Scales, UV) == 0xf0);

struct Shift_Table { std::uint32_t Words[0x301]; };
static_assert(sizeof(Shift_Table) == 0xc04);
struct Counter_Pair { std::uint32_t First, Second; };
static_assert(sizeof(Counter_Pair) == 8);
static_assert(offsetof(Counter_Pair, First) == 0);
static_assert(offsetof(Counter_Pair, Second) == 4);
struct Shift_Table_Owner {
    std::uint64_t Zero_00, Zero_08;
    std::uint32_t Mode;
    std::uint8_t Flag;
    std::uint8_t Unknown_15[3];
    std::uint64_t Limit;
    std::uint32_t Rate;
    float Interval;
    std::uint64_t Zero_28;
    std::uint32_t Zero_30, Enabled;
    std::uint64_t Zero_38;
    std::uint32_t Zero_40;
    std::uint8_t Unknown_44[4];
    std::uint32_t Zero_48, Zero_4c, Zero_50;
    Shift_Table Table;
    std::uint8_t Unknown_c58[0x10];
    Shift_Table** Tables;
    std::uint8_t Unknown_c70[8];
    Counter_Pair* Counters;
    std::uint32_t Count;
    std::uint8_t Unknown_c84[4];
    std::uint32_t Other_Count;
    std::uint8_t Unknown_c8c[0xb090 - 0xc8c];
    std::uint32_t Mode_A, Mode_B;
    std::uint64_t Mode_C, Zero_b0a0, Zero_b0a8;
    std::uint16_t Flags_A, Flags_B;
    std::uint8_t Unknown_b0b4;
    std::uint8_t Flags_C[2];
};
#define KK_OFFSET(type, field, offset) static_assert(offsetof(type, field) == offset)
KK_OFFSET(Shift_Table_Owner, Zero_00, 0);
KK_OFFSET(Shift_Table_Owner, Zero_08, 8);
KK_OFFSET(Shift_Table_Owner, Mode, 0x10);
KK_OFFSET(Shift_Table_Owner, Flag, 0x14);
KK_OFFSET(Shift_Table_Owner, Limit, 0x18);
KK_OFFSET(Shift_Table_Owner, Rate, 0x20);
KK_OFFSET(Shift_Table_Owner, Interval, 0x24);
KK_OFFSET(Shift_Table_Owner, Zero_28, 0x28);
KK_OFFSET(Shift_Table_Owner, Zero_30, 0x30);
KK_OFFSET(Shift_Table_Owner, Enabled, 0x34);
KK_OFFSET(Shift_Table_Owner, Zero_38, 0x38);
KK_OFFSET(Shift_Table_Owner, Zero_40, 0x40);
KK_OFFSET(Shift_Table_Owner, Zero_48, 0x48);
KK_OFFSET(Shift_Table_Owner, Zero_4c, 0x4c);
KK_OFFSET(Shift_Table_Owner, Zero_50, 0x50);
KK_OFFSET(Shift_Table_Owner, Table, 0x54);
KK_OFFSET(Shift_Table_Owner, Tables, 0xc68);
KK_OFFSET(Shift_Table_Owner, Counters, 0xc78);
KK_OFFSET(Shift_Table_Owner, Count, 0xc80);
KK_OFFSET(Shift_Table_Owner, Other_Count, 0xc88);
KK_OFFSET(Shift_Table_Owner, Mode_A, 0xb090);
KK_OFFSET(Shift_Table_Owner, Mode_B, 0xb094);
KK_OFFSET(Shift_Table_Owner, Mode_C, 0xb098);
KK_OFFSET(Shift_Table_Owner, Zero_b0a0, 0xb0a0);
KK_OFFSET(Shift_Table_Owner, Zero_b0a8, 0xb0a8);
KK_OFFSET(Shift_Table_Owner, Flags_A, 0xb0b0);
KK_OFFSET(Shift_Table_Owner, Flags_B, 0xb0b2);
KK_OFFSET(Shift_Table_Owner, Flags_C, 0xb0b5);

struct Tree_Hash_Node {
    Tree_Hash_Node* Next;
    Tree_Hash_Node* Previous;
    std::uint8_t Tree[0x28];
};
static_assert(sizeof(Tree_Hash_Node) == 0x38);
KK_OFFSET(Tree_Hash_Node, Next, 0);
KK_OFFSET(Tree_Hash_Node, Previous, 8);
KK_OFFSET(Tree_Hash_Node, Tree, 0x10);
struct Tree_Hash_Map {
    std::uint8_t Unknown_00[8];
    Tree_Hash_Node* Head;
    std::uint64_t Size;
    Tree_Hash_Node** Buckets_First;
    Tree_Hash_Node** Buckets_Last;
    std::uint8_t Unknown_28[0x10];
    std::uint64_t Bucket_Count;
};
KK_OFFSET(Tree_Hash_Map, Head, 8);
KK_OFFSET(Tree_Hash_Map, Size, 0x10);
KK_OFFSET(Tree_Hash_Map, Buckets_First, 0x18);
KK_OFFSET(Tree_Hash_Map, Buckets_Last, 0x20);
KK_OFFSET(Tree_Hash_Map, Bucket_Count, 0x38);

struct String_Record120 {
    std::uint8_t Unknown_00[0x18];
    game_stl::String Text;
    std::uint8_t Unknown_38[0x40];
};
static_assert(sizeof(String_Record120) == 0x78);
KK_OFFSET(String_Record120, Text, 0x18);
// DynamicVectorClass<BlipStruct> (+0x4f8, RTTI 0x14085c9c0) and
// DynamicVectorClass<TutorialTextStruct> (+0x4e0, RTTI 0x14085c9b0).
struct Ten_String_Owner {
    std::uint8_t Unknown_00[8];
    game_stl::String Text;
    String_Record120 Records[10];
    std::uint8_t Unknown_4d8[8];
    foundation::AnyDynamicVector Vector_A;
    foundation::AnyDynamicVector Vector_B;
};
KK_OFFSET(Ten_String_Owner, Text, 8);
KK_OFFSET(Ten_String_Owner, Records, 0x28);
KK_OFFSET(Ten_String_Owner, Vector_A, 0x4e0);
KK_OFFSET(Ten_String_Owner, Vector_B, 0x4f8);
struct Pointer_Vector_Record {
    std::uint32_t Id;
    std::uint8_t Unknown_04[4];
    std::uint64_t Value;
    DynamicVectorClass<void*> Pointers;
    std::uint32_t A, B;
    std::uint8_t Flag;
};
KK_OFFSET(Pointer_Vector_Record, Id, 0);
KK_OFFSET(Pointer_Vector_Record, Value, 8);
KK_OFFSET(Pointer_Vector_Record, Pointers, 0x10);
KK_OFFSET(Pointer_Vector_Record, A, 0x28);
KK_OFFSET(Pointer_Vector_Record, B, 0x2c);
KK_OFFSET(Pointer_Vector_Record, Flag, 0x30);
struct Guarded_Record_Owner {
    std::uint8_t Unknown_00[0x2ef0];
    game_stl::Vector<Record32> Categories[3];
};
KK_OFFSET(Guarded_Record_Owner, Categories, 0x2ef0);
struct Vector_Record48 {
    std::uint32_t Values[5];
    std::uint8_t Flag_A, Flag_B;
    std::uint8_t Unknown_16[2];
    game_stl::Vector<std::uint8_t> Storage;
};
static_assert(sizeof(Vector_Record48) == 0x30);
KK_OFFSET(Vector_Record48, Values, 0);
KK_OFFSET(Vector_Record48, Flag_A, 0x14);
KK_OFFSET(Vector_Record48, Flag_B, 0x15);
KK_OFFSET(Vector_Record48, Storage, 0x18);
struct Color_Record80 {
    std::uint8_t Unknown_00[0x38];
    std::uint8_t Alpha, Red, Green, Blue;
    std::uint8_t Unknown_3c[0x14];
};
static_assert(sizeof(Color_Record80) == 0x50);
KK_OFFSET(Color_Record80, Alpha, 0x38);
KK_OFFSET(Color_Record80, Red, 0x39);
KK_OFFSET(Color_Record80, Green, 0x3a);
KK_OFFSET(Color_Record80, Blue, 0x3b);
struct Color_Record_Owner {
    std::uint8_t Unknown_00[0xe0];
    Color_Record80* First;
    Color_Record80* Last;
};
KK_OFFSET(Color_Record_Owner, First, 0xe0);
KK_OFFSET(Color_Record_Owner, Last, 0xe8);
#undef KK_OFFSET

// Preserve the two 16-byte transfers separately, including possible overlap.
void Move_String(game_stl::String* destination, game_stl::String* source) {
    const __m128 first = _mm_loadu_ps(reinterpret_cast<const float*>(source));
    _mm_storeu_ps(reinterpret_cast<float*>(destination), first);
    const __m128 second = _mm_loadu_ps(reinterpret_cast<const float*>(&source->Size));
    _mm_storeu_ps(reinterpret_cast<float*>(&destination->Size), second);
    game_stl::Construct_Empty(source);
}
void Zero_String_Words(game_stl::String* text) {
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 0;
}
} // namespace

namespace leaf {
bool Insert_Dependency_Link_KK(void* owner, void* destination, void* source, std::uint8_t unique) {
    auto* target = static_cast<Dependency_Owner*>(owner);
    auto* list = static_cast<Dependency_List*>(destination);
    if (unique != 0) {
        for (auto* node = list->First; node != nullptr; node = node->Next_Dependency) {
            if (node->Owner == target) return false;
        }
    }
    auto* sibling = static_cast<Dependency_List*>(source)->First;
    while (sibling->Owner != target) sibling = sibling->Next_Dependency;
    auto* node = static_cast<Dependency_Link*>(game_stl::Game_New(0x28));
    if (node != nullptr) {
        node->Next_Dependency = nullptr;
        node->Previous = nullptr;
        node->Next = nullptr;
        node->Owner = nullptr;
    }
    node->Destination = destination;
    node->Next_Dependency = list->First;
    list->First = node;
    node->Next = sibling;
    node->Previous = sibling->Previous;
    sibling->Previous->Next = node;
    node->Next->Previous = node;
    node->Owner = target;
    ++target->Link_Count;
    target->Cached_Index = -999;
    return true;
}
REIMPL_REPLACE(0x14020ab10, leaf::Insert_Dependency_Link_KK);

// Callers ignore rax; the no-buffer path never defines a return value.
void Fill_Bit_Array_KK(void* self, std::uint8_t value) {
    auto* bits = static_cast<Bit_Array*>(self);
    if (bits->Bits != nullptr) {
        const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(bits->Count) + 7) >> 3;
        foundation::Fill_Bytes( bits->Bits, value != 0 ? 255 : 0, static_cast<std::int64_t>(rounded));
    }
}
REIMPL_REPLACE(0x14020b9e0, leaf::Fill_Bit_Array_KK);

void* Construct_Wide_Name_Set_KK(void* self) {
    auto* names = static_cast<Wide_Name_Set*>(self);
    for (auto& text : names->Names) { text.Buffer_First = 0; text.Size = 0; text.Capacity = 7; }
    names->Flag = 0;
    for (auto& text : names->Extra_Names) { text.Buffer_First = 0; text.Size = 0; text.Capacity = 7; }
    names->Tail = 0;
    return self;
}
REIMPL_REPLACE(0x1402260d0, leaf::Construct_Wide_Name_Set_KK);

void* Read_Axis_Triple_KK(void* self, void* out, std::uint32_t index) {
    auto* table = static_cast<Axis_Table*>(self);
    auto* result = static_cast<Dword_Triple*>(out);
    const auto x_bytes = reinterpret_cast<std::uintptr_t>(table->X_Last) - reinterpret_cast<std::uintptr_t>(table->X_First);
    const auto points_bytes = static_cast<std::int64_t>(table->Points_Last - table->Points_First);
    if ((x_bytes & ~std::uint64_t{0xf}) != 0 && static_cast<std::uint64_t>(points_bytes / 12) > 2) {
        result->Z = table->Z_First[index].Value;
        const auto y = table->Y_First[index].Value;
        result->X = table->X_First[index].Value;
        result->Y = y;
    } else {
        result->X = 0; result->Y = 0; result->Z = 0;
    }
    return out;
}
REIMPL_REPLACE(0x14022fd70, leaf::Read_Axis_Triple_KK);

void Reserve_Records28_KK(void* self, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<Record28>*>(self);
    const auto count = static_cast<std::uint64_t>(vector->Last - vector->First);
    auto* memory = static_cast<Record28*>(statics::Allocate<0x1c>(self, capacity));
    auto* destination = memory;
    const auto* last = vector->Last;
    for (auto* source = vector->First; source != last; ++source, ++destination) {
        for (unsigned i = 0; i != 7; ++i) destination->Values[i] = source->Values[i];
    }
    statics::Change_Vector_Array<0x1c>(reinterpret_cast<std::uint8_t**>(self), reinterpret_cast<std::uint8_t*>(memory), count, capacity);
}
REIMPL_REPLACE(0x140231b10, leaf::Reserve_Records28_KK);

void Prepare_Quaternion_Angle_KK(const float* first, const float* second, void* out) {
    auto* result = static_cast<Quaternion_Angle*>(out);
    float dot = first[1] * second[1] + first[0] * second[0];
    dot = dot + first[2] * second[2];
    dot = dot + first[3] * second[3];
    const bool negative = 0.0f > dot;
    const float magnitude = negative ? -dot : dot;
    result->Negate = static_cast<std::uint8_t>(negative);
    if (0.001f > 1.0f - magnitude) { // .rdata 0x14080350c, 0x1407ffaf8
        result->Linear = 1; result->Angle = 0.0f; result->Sine = 0.0f;
        return;
    }
    result->Linear = 0;
    const float angle = reimpl::call<float>(0x1407823c8, magnitude);
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof bits);
    result->Angle = angle;
    result->Sine = (bits & 0x7f800000) > 0x1d000000 ? foundation::Sine(angle) : angle;
}
REIMPL_REPLACE(0x1402358e0, leaf::Prepare_Quaternion_Angle_KK);

void Destroy_String_List_Nodes_KK(void*, void* list) {
    auto* links = static_cast<game_stl::ListNode*>(list);
    links->Prev->Next = nullptr;
    auto* node = reinterpret_cast<String_List_Node*>(links->Next);
    while (node != nullptr) {
        auto* next = node->Next;
        statics::Destroy_List_Releasing<0x10, 0x18>(&node->List);
        game_stl::Tidy(&node->Text);
        game_stl::Game_Delete(node, 0x40);
        node = next;
    }
}
REIMPL_REPLACE(0x140241a90, leaf::Destroy_String_List_Nodes_KK);

void Reserve_Records32_KK(void* self, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<Record32>*>(self);
    const auto count = static_cast<std::uint64_t>(vector->Last - vector->First);
    auto* memory = static_cast<Record32*>(Allocate_Count_Records_32_IY(self, capacity));
    auto* destination = memory;
    const auto* last = vector->Last;
    for (auto* source = vector->First; source != last; ++source, ++destination) {
        std::memcpy(destination->First_Half, source->First_Half, 16);
        std::memcpy(destination->Second_Half, source->Second_Half, 16);
    }
    Reset_Records32_JK(self, memory, count, capacity);
}
REIMPL_REPLACE(0x14024c4a0, leaf::Reserve_Records32_KK);

void Move_Two_String_Records_KK(void*, void* first, void* last, void* destination) {
    auto* out = static_cast<Two_String_Record80*>(destination);
    for (auto* in = static_cast<Two_String_Record80*>(first); in != last; ++in, ++out) {
        const auto id = in->Id;
        Zero_String_Words(&out->First);
        out->Id = id;
        Move_String(&out->First, &in->First);
        out->Value = in->Value;
        Zero_String_Words(&out->Second);
        Move_String(&out->Second, &in->Second);
    }
    // The tail-called destroy helper sees an empty range.
    statics::Destroy_Range_Two_Strings<0x30, 8, 0x50>(reinterpret_cast<std::uint8_t*>(out), reinterpret_cast<std::uint8_t*>(out));
}
REIMPL_REPLACE(0x140250720, leaf::Move_Two_String_Records_KK);

void Move_Tagged_Two_String_Records_KK(void*, void* first, void* last, void* destination) {
    auto* out = static_cast<Two_String_Record80*>(destination);
    for (auto* in = static_cast<Two_String_Record80*>(first); in != last; ++in, ++out) {
        out->Id = in->Id;
        const auto tag = in->Tag;
        Zero_String_Words(&out->First);
        out->Tag = tag;
        Move_String(&out->First, &in->First);
        out->Value = in->Value;
        Zero_String_Words(&out->Second);
        Move_String(&out->Second, &in->Second);
    }
    statics::Destroy_Range_Two_Strings<0x30, 8, 0x50>(reinterpret_cast<std::uint8_t*>(out), reinterpret_cast<std::uint8_t*>(out));
}
REIMPL_REPLACE(0x140253970, leaf::Move_Tagged_Two_String_Records_KK);

std::uint32_t Write_Scaled_Quad_KK(void* self, std::int32_t scale, std::uint32_t color) {
    void* memory;
    std::int32_t index;
    Take_Record_Slot_KK_Entry(4, &memory, &index);
    auto* vertices = static_cast<Quad_Vertex*>(memory);
    auto* scales = static_cast<Quad_Scales*>(self);
    const float factor = static_cast<float>(scale);
    vertices[0].Color = color;
    vertices[0].U = factor * scales->UV[0];
    vertices[0].X = 1.0f;
    vertices[0].V = factor * scales->UV[1];
    vertices[0].Y = -1.0f; vertices[0].Z = 0.0f;
    vertices[1].U = factor * scales->UV[2];
    vertices[1].V = factor * scales->UV[3];
    vertices[1].Color = color;
    vertices[1].X = -1.0f; vertices[1].Y = -1.0f; vertices[1].Z = 0.0f;
    vertices[2].U = factor * scales->UV[4];
    vertices[2].Color = color;
    vertices[2].V = factor * scales->UV[5];
    vertices[2].X = -1.0f; vertices[2].Y = 1.0f; vertices[2].Z = 0.0f;
    vertices[3].Color = color;
    vertices[3].U = factor * scales->UV[6]; vertices[3].V = factor * scales->UV[7];
    vertices[3].X = 1.0f; vertices[3].Y = 1.0f; vertices[3].Z = 0.0f;
    return static_cast<std::uint32_t>(index);
}
REIMPL_REPLACE(0x14026b5d0, leaf::Write_Scaled_Quad_KK);

void Reset_Shift_Table_Owner_KK(void* self) {
 engine::simulation::Reset_Synchronizer(self);
}
REIMPL_REPLACE(0x14027d570, leaf::Reset_Shift_Table_Owner_KK);

void Clear_Tree_Hash_Map_KK(void* self) {
    auto* map = static_cast<Tree_Hash_Map*>(self);
    if (map->Size == 0) return;
    if (map->Size < (map->Bucket_Count >> 3)) {
        Erase_Keyed_Node_Range_KK_Entry(map, map->Head->Next, map->Head);
        return;
    }
    map->Head->Previous->Next = nullptr;
    for (auto* node = map->Head->Next; node != nullptr;) {
        auto* next = node->Next;
        Tidy_Tree_Map_JK(node->Tree);
        game_stl::Game_Delete(node, 0x38);
        node = next;
    }
    map->Head->Next = map->Head;
    map->Head->Previous = map->Head;
    map->Size = 0;
    auto* first = map->Buckets_First;
    const auto last = map->Buckets_Last;
    auto count = (reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first) + 7) >> 3;
    if (first > last) count = 0;
    auto* head = map->Head;
    while (count-- != 0) *first++ = head;
}
REIMPL_REPLACE(0x140289530, leaf::Clear_Tree_Hash_Map_KK);

void Destroy_Two_String_Records72_KK(void*, void* first, void* last) {
    for (auto* record = static_cast<Two_String_Record72*>(first); record != last; ++record) {
        game_stl::Tidy(&record->Second);
        game_stl::Tidy(&record->First);
    }
}
REIMPL_REPLACE(0x1402cb610, leaf::Destroy_Two_String_Records72_KK);

void Destroy_Ten_String_Owner_KK(void* self) {
    auto* owner = static_cast<Ten_String_Owner*>(self);
    engine::ui::Destroy_Command_Vector(&owner->Vector_B,engine::ui::CommandVector::Blips);
    engine::ui::Destroy_Command_Vector(&owner->Vector_A,engine::ui::CommandVector::Named);
    for (unsigned i = 10; i != 0; --i) game_stl::Tidy(&owner->Records[i - 1].Text);
    game_stl::Tidy(&owner->Text);
}
REIMPL_REPLACE(0x1402db820, leaf::Destroy_Ten_String_Owner_KK);

void* Assign_Pointer_Vector_Record_KK(void* self, void* source) {
    auto* out = static_cast<Pointer_Vector_Record*>(self);
    auto* in = static_cast<Pointer_Vector_Record*>(source);
    out->Id = in->Id;
    out->Value = in->Value;
    if (&out->Pointers != &in->Pointers) {
        foundation::free_dynamic_vector_storage(&out->Pointers);
        out->Pointers.VectorMax = in->Pointers.VectorMax;
        out->Pointers.IsAllocated = in->Pointers.IsAllocated;
        const auto capacity = out->Pointers.VectorMax;
        if (capacity != 0) {
            Resize_Pointer_Vector_BV(&out->Pointers, static_cast<std::uint32_t>(capacity), 0, 1);
            std::int32_t count = in->Pointers.ActiveCount;
            for (std::int32_t i = 0; i < count; ++i) {
                out->Pointers.Vector[i] = in->Pointers.Vector[i];
                count = in->Pointers.ActiveCount;
            }
            out->Pointers.ActiveCount = count;
        }
    }
    out->A = in->A; out->B = in->B; out->Flag = in->Flag;
    return self;
}
REIMPL_REPLACE(0x1402dc3e0, leaf::Assign_Pointer_Vector_Record_KK);

void* Guarded_Record32_KK(void* self, std::uint32_t category, std::int32_t index) {
    auto* owner = static_cast<Guarded_Record_Owner*>(self);
    if (category < 3 && index >= 0) {
        auto& vector = owner->Categories[category];
        const auto count = static_cast<std::int32_t>(vector.Last - vector.First);
        if (index < count) return vector.First + index;
    }
    return &engine::factions::Empty_Notice_Text();
}
REIMPL_REPLACE(0x14033e210, leaf::Guarded_Record32_KK);

void Destroy_Two_String_Records80_KK(void*, void* first, void* last) {
    for (auto* record = static_cast<Two_Leading_Strings80*>(first); record != last; ++record) {
        game_stl::Tidy(&record->Second);
        game_stl::Tidy(&record->First);
    }
}
REIMPL_REPLACE(0x14033f600, leaf::Destroy_Two_String_Records80_KK);

void* Move_Vector_Records48_KK(void* first, void* last, void* destination) {
    auto* out = static_cast<Vector_Record48*>(destination);
    for (auto* in = static_cast<Vector_Record48*>(first); in != last; ++in, ++out) {
        for (unsigned i = 0; i != 5; ++i) out->Values[i] = in->Values[i];
        out->Flag_A = in->Flag_A; out->Flag_B = in->Flag_B;
        auto* begin = in->Storage.First;
        auto* end = in->Storage.End;
        auto* finish = in->Storage.Last;
        in->Storage.End = nullptr;
        in->Storage.Last = nullptr;
        in->Storage.First = nullptr;
        out->Storage.First = begin; out->Storage.Last = finish; out->Storage.End = end;
    }
    return out;
}
REIMPL_REPLACE(0x140341190, leaf::Move_Vector_Records48_KK);

void Set_Record_Colors_KK(void* self, const float* rgba) {
    if (rgba == nullptr) return;
    auto* owner = static_cast<Color_Record_Owner*>(self);
    if (owner->Last - owner->First == 0) return;
    std::uint32_t i = 0;
    do {
        const auto index = i;
        ++i;
        // cvttss2si gives INT_MIN for NaN / overflow; preserve its low byte.
        owner->First[index].Alpha = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(rgba[3] * 255.0f)));
        owner->First[index].Red = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(rgba[0] * 255.0f)));
        owner->First[index].Green = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(rgba[1] * 255.0f)));
        owner->First[index].Blue = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(rgba[2] * 255.0f)));
    } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(owner->Last - owner->First));
}
REIMPL_REPLACE(0x1403511c0, leaf::Set_Record_Colors_KK);
} // namespace leaf
