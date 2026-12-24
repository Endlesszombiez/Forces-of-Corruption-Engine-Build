#include "game/simulation/random_state.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/transform_state.hpp"
#include "game/gui/texture_configuration.hpp"
// Ready-retry group kw. Original names are unknown; layouts follow the listed disassembly.
#include "leaf_api_kw.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_math.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>

std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string*);

namespace {
#define KW_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
using game_stl::String;
using game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
struct Matrix34 { float M[12]; };
struct Matrix44 { float M[16]; };
static_assert(sizeof(Matrix34) == 0x30);
static_assert(sizeof(Matrix44) == 0x40);
KW_FIELD(Matrix34, M, 0); KW_FIELD(Matrix44, M, 0);
// Transform arrays from 140185600: eight stages, 0x30/0x40 strides.
struct TransformOwner {
    std::uint8_t Unknown[0x418];
    std::uint32_t Modes[8];
    Matrix34 Source[8];
    Matrix44 Upload[8];
};
KW_FIELD(TransformOwner, Modes, 0x418); KW_FIELD(TransformOwner, Source, 0x438);
KW_FIELD(TransformOwner, Upload, 0x5b8);
// Indexed mesh: triangle count +24, packed float triples +c0, u16 indices +f0.
struct Triple { float X, Y, Z; };
static_assert(sizeof(Triple) == 12);
KW_FIELD(Triple, X, 0); KW_FIELD(Triple, Y, 4); KW_FIELD(Triple, Z, 8);
struct Mesh {
    std::uint8_t Unknown[0x24]; std::int32_t TriangleCount;
    std::uint8_t Unknown28[0x98]; Triple* Vertices;
    std::uint8_t UnknownC8[0x28]; std::uint16_t* Indices;
};
KW_FIELD(Mesh, TriangleCount, 0x24); KW_FIELD(Mesh, Vertices, 0xc0); KW_FIELD(Mesh, Indices, 0xf0);
// Three vector members moved by 1401a1f00 (not 36-byte records).
struct ThreeVectors { Vector<std::uint8_t> First, Second, Third; };
static_assert(sizeof(ThreeVectors) == 0x48);
KW_FIELD(ThreeVectors, First, 0); KW_FIELD(ThreeVectors, Second, 0x18); KW_FIELD(ThreeVectors, Third, 0x30);
struct DirectionSource { std::uint8_t Unknown[0x20]; float Radius; std::uint8_t FixedRadius; };
KW_FIELD(DirectionSource, Radius, 0x20); KW_FIELD(DirectionSource, FixedRadius, 0x24);
// Mode-indexed allocation tables, 1401a83f0/1401a82c0.
struct AllocationTable { std::uint8_t Unknown[0x14]; std::uint32_t Count; };
KW_FIELD(AllocationTable, Count, 0x14);
struct SixChildren { std::uint8_t Unknown[0x18]; AllocationTable* Children[6]; };
KW_FIELD(SixChildren, Children, 0x18); static_assert(sizeof(SixChildren) == 0x48);
struct ChildOwner { std::uint8_t Unknown[0x138]; AllocationTable* Children; };
KW_FIELD(ChildOwner, Children, 0x138); static_assert(sizeof(ChildOwner) == 0x140);
struct TableOwner { std::uint8_t Unknown[0x458]; AllocationTable* First; AllocationTable* Children; };
KW_FIELD(TableOwner, First, 0x458); KW_FIELD(TableOwner, Children, 0x460);

bool Use_Trig(float value) { return (std::bit_cast<std::uint32_t>(value) & 0x7f800000u) > 0x1d000000u; }
float Sine(float value) { return Use_Trig(value) ? foundation::Sine(value) : value; }
float Cosine(float value) { return Use_Trig(value) ? foundation::Cosine(value) : 1.0f; } // 1407ffaf8



void Move_Vector(Vector<std::uint8_t>& dest, Vector<std::uint8_t>& src, bool secondFirst) {
    auto* first = src.First; auto* last = src.Last; auto* end = src.End;
    src.End = nullptr; src.Last = nullptr; src.First = nullptr;
    if (secondFirst) { dest.Last = last; dest.First = first; }
    else { dest.First = first; dest.Last = last; }
    dest.End = end;
}
} // namespace

namespace leaf {
std::uint64_t Set_Stage_Transform_KW(void* self, std::int32_t stage, std::uint32_t mode, const float* matrix) {return engine::graphics::Set_Texture_Stage_Transform(self,stage,mode,matrix);}

REIMPL_REPLACE(0x140185600, leaf::Set_Stage_Transform_KW);

void Sample_Mesh_Triangle_KW(void* self, float* position, float* normal, std::uint8_t alternate) {
    auto* p = static_cast<Mesh*>(self);
    auto* state = (alternate ? engine::simulation::Random_State_Field<std::uint32_t>() : foundation::Free_Random_State_Field<std::uint32_t>());
    const auto index = foundation::random_integer(state, 0, p->TriangleCount - 1) * 3;
    auto* vertices = p->Vertices;
    const auto a = p->Indices[index], b = p->Indices[index + 1], c = p->Indices[index + 2];
    const float bx = vertices[b].X - vertices[a].X, by = vertices[b].Y - vertices[a].Y, bz = vertices[b].Z - vertices[a].Z;
    const float cx = vertices[c].X - vertices[a].X, cy = vertices[c].Y - vertices[a].Y, cz = vertices[c].Z - vertices[a].Z;
    float u = foundation::random_range(state, 0.0f, 1.0f);
    float v = foundation::random_range(state, 0.0f, 1.0f);
    if (u + v > 1.0f) { u = 1.0f - u; v = 1.0f - v; }
    const float z = (vertices[b].Z - vertices[a].Z) * u + vertices[a].Z + (vertices[c].Z - vertices[a].Z) * v;
    const float y = (vertices[b].Y - vertices[a].Y) * u + vertices[a].Y + (vertices[c].Y - vertices[a].Y) * v;
    const float x = (vertices[b].X - vertices[a].X) * u + vertices[a].X + (vertices[c].X - vertices[a].X) * v;
    position[0] = x; position[1] = y; position[2] = z;
    if (normal) {
        normal[0] = by * cz - bz * cy; normal[2] = bx * cy - cx * by; normal[1] = cx * bz - bx * cz;
        normalize_constraint_vector(normal);
    }
}
REIMPL_REPLACE(0x140188260, leaf::Sample_Mesh_Triangle_KW);

void Move_Three_Vector_Records_KW(void* unused, void* first, void* last, void* destination) {
    auto* p = static_cast<ThreeVectors*>(first); auto* end = static_cast<ThreeVectors*>(last);
    auto* out = static_cast<ThreeVectors*>(destination);
    for (; p != end; ++p, ++out) {
        Move_Vector(out->First, p->First, true);
        Move_Vector(out->Second, p->Second, true);
        Move_Vector(out->Third, p->Third, false);
    }
    (void)unused; // r8 in the empty-range destroy is not read by the recovered callee.
    Destroy_Three_Vector_Range_KO(out, out);
}
REIMPL_REPLACE(0x1401a1f00, leaf::Move_Three_Vector_Records_KW);

float* Random_Spherical_Direction_KW(void* self, float* output) {
    auto* p = static_cast<DirectionSource*>(self);
    auto& state = *foundation::Free_Random_State_Field<std::uint32_t>();
    const auto multiplier = (std::uint32_t{1103515245});
    const auto increment = (std::uint32_t{3039});
    float radius;
    if (p->FixedRadius) radius = p->Radius;
    else {
        state = state * multiplier + increment;
        radius = static_cast<float>((state >> 10) & 0x7fff) * 3.0518509447574615e-05f * p->Radius; // 140819b28
    }
    const auto first = state * multiplier + increment;
    state = first * multiplier + increment;
    const float angle = static_cast<float>((first >> 10) & 0x7fff) * 0.00019175345369149f; // 14081bf58
    const float sample = static_cast<float>((state >> 10) & 0x7fff) * 3.0518509447574615e-05f;
    const float polar = reimpl::call<float>(0x1407823c8, (sample + sample) - 1.0f);
    Matrix34 matrix{{1,0,0,0,0,1,0,0,0,0,1,0}}; // 140800820..14080084f
    Rotate_Matrix_Z_BP(&matrix, polar);
    const float sine = Sine(angle), cosine = Cosine(angle);
    const float x = radius * matrix.M[1] + matrix.M[3];
    const float z = radius * matrix.M[9] + matrix.M[11];
    const float y = radius * matrix.M[5] + matrix.M[7];
    output[1] = y;
    output[0] = z * sine + x * cosine;
    output[2] = z * cosine - x * sine;
    return output;
}
REIMPL_REPLACE(0x1401a5ec0, leaf::Random_Spherical_Direction_KW);



} // namespace leaf

namespace {
// Shared MSVC hash header and string-keyed node, as read by 14011f570.
struct StringNode {
    StringNode* Next; StringNode* Previous; String Key;
    std::uint64_t Value; String* Strings;
};
KW_FIELD(StringNode, Next, 0); KW_FIELD(StringNode, Previous, 8); KW_FIELD(StringNode, Key, 0x10);
KW_FIELD(StringNode, Value, 0x30); KW_FIELD(StringNode, Strings, 0x38);
struct HashBucket { void* First; void* Last; };
KW_FIELD(HashBucket, First, 0); KW_FIELD(HashBucket, Last, 8); static_assert(sizeof(HashBucket) == 16);
struct HashHeader {
    std::uint64_t Unknown; void* Head; std::uint64_t Count; HashBucket* Buckets;
    std::uint8_t Unknown20[0x10]; std::uint64_t Mask; std::uint64_t Unknown38;
};
KW_FIELD(HashHeader, Head, 8); KW_FIELD(HashHeader, Count, 0x10); KW_FIELD(HashHeader, Buckets, 0x18);
KW_FIELD(HashHeader, Mask, 0x30); static_assert(sizeof(HashHeader) == 0x40);
struct FindResult { void* Next; StringNode* Found; };
KW_FIELD(FindResult, Next, 0); KW_FIELD(FindResult, Found, 8); static_assert(sizeof(FindResult) == 16);
// 0x58-byte override value: WString followed by optional record data and two colors.
struct OverrideRecord {
    WString Text; void* Present;
    std::uint8_t Unknown28[4]; float FirstColor[4]; float SecondColor[4]; std::uint8_t Unknown4C[0xc];
};
KW_FIELD(OverrideRecord, Text, 0); KW_FIELD(OverrideRecord, Present, 0x20);
KW_FIELD(OverrideRecord, FirstColor, 0x2c); KW_FIELD(OverrideRecord, SecondColor, 0x3c);
static_assert(sizeof(OverrideRecord) == 0x58);
struct OverrideNode {
    OverrideNode* Next; OverrideNode* Previous; std::int32_t Key; std::uint32_t Unknown14;
    OverrideRecord Records[18];
};
KW_FIELD(OverrideNode, Next, 0); KW_FIELD(OverrideNode, Previous, 8); KW_FIELD(OverrideNode, Key, 0x10);
KW_FIELD(OverrideNode, Records, 0x18); static_assert(sizeof(OverrideNode) == 0x648);
struct OverrideOwner {
    std::uint8_t Unknown[0xbf8]; OverrideRecord Defaults[18]; HashHeader Ids; HashHeader Names;
};
KW_FIELD(OverrideOwner, Defaults, 0xbf8); KW_FIELD(OverrideOwner, Ids, 0x1228); KW_FIELD(OverrideOwner, Names, 0x1268);

std::int64_t Id_Hash(std::uint32_t key) {
    const std::uint32_t x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    std::int32_t value = static_cast<std::int32_t>((x % 127773u) * 16807u - (x / 127773u) * 2836u);
    if (value < 0) value = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 0x7fffffffu);
    return value;
}
void Destroy_Override_Node(OverrideNode* node) {
    for (std::size_t i = 18; i != 0;) {
        auto& record = node->Records[--i];
        tiny::Do_Nothing(); // 1401f9440, SecondColor
        tiny::Do_Nothing(); // 1401f9440, FirstColor
        leaf::Tidy_WString_Member_Entry(&record.Text);
    }
    game_stl::Game_Delete(node, 0x648);
}
} // namespace
namespace leaf {

void* Load_Override_Texture_KW(void* self, const void* name, std::int32_t index) {
    const auto* text=gui::Select_Texture(gui::Texture_Storage(self),*static_cast<const std::string*>(name),index);
    if(!text||gui::Is_No_Texture(*text))return nullptr;
    return Load_Texture_Wrapper_BT(text->c_str(), 0, 0);
}
REIMPL_REPLACE(0x1401c3280, leaf::Load_Override_Texture_KW);

void* Erase_Override_Range_KW(void* self, void* first, void* last) {
    auto* table = static_cast<HashHeader*>(self);
    auto* current = static_cast<OverrideNode*>(first); auto* end = static_cast<OverrideNode*>(last);
    if (current == end) return end;
    auto* buckets = table->Buckets;
    auto* head = static_cast<OverrideNode*>(table->Head);
    auto* before = current->Previous;
    auto* bucket = buckets + (table->Mask & Id_Hash(current->Key));
    void* bucketFirst = bucket->First;
    void* bucketLast = bucket->Last;
    for (;;) {
        auto* erased = current;
        current = current->Next;
        Destroy_Override_Node(erased);
        --table->Count;
        if (erased == bucketLast) break;
        if (current == end) {
            if (bucketFirst == first) bucket->First = current;
            before->Next = current; current->Previous = before;
            return end;
        }
    }
    if (bucketFirst == first) { bucket->First = head; bucket->Last = head; }
    else bucket->Last = before;
    while (current != end) {
        bucket = buckets + (table->Mask & Id_Hash(current->Key));
        bucketLast = bucket->Last;
        for (;;) {
            auto* erased = current;
            current = current->Next;
            Destroy_Override_Node(erased);
            --table->Count;
            if (erased == bucketLast) break;
            if (current == end) {
                bucket->First = current;
                before->Next = current; current->Previous = before;
                return end;
            }
        }
        bucket->First = head; bucket->Last = head;
    }
    before->Next = current; current->Previous = before;
    return end;
}
REIMPL_REPLACE(0x1401c9270, leaf::Erase_Override_Range_KW);
} // namespace leaf

namespace {
// DrawText-style viewport and hook context used by 1401f67f0.
struct Viewport { std::uint8_t Unknown[0xb8]; float Top; };
KW_FIELD(Viewport, Top, 0xb8);
struct HookContextSource { std::uint8_t Unknown[0x20]; void* Context; };
KW_FIELD(HookContextSource, Context, 0x20);
struct ProgressOwner {
    std::uint8_t Unknown[0x44]; float Top; std::uint8_t Unknown48[4]; float Height;
    std::uint8_t Unknown50[0x30]; Viewport* View;
    std::uint8_t Unknown88[0x30]; HookContextSource* Source;
    std::uint8_t UnknownC0[0x54]; std::uint32_t Relative;
    std::uint8_t Unknown118[0x168]; float Border;
    std::uint8_t Unknown284[0x14]; std::uint8_t HookPrefix[0xc]; std::uint32_t Limit;
    void* HookContext; std::uint8_t Unknown2B0[0x14]; std::uint32_t Current;
    std::uint8_t Unknown2C8[4]; std::uint32_t Saved; std::uint32_t Origin;
};
KW_FIELD(ProgressOwner, Top, 0x44); KW_FIELD(ProgressOwner, Height, 0x4c); KW_FIELD(ProgressOwner, View, 0x80);
KW_FIELD(ProgressOwner, Source, 0xb8); KW_FIELD(ProgressOwner, Relative, 0x114); KW_FIELD(ProgressOwner, Border, 0x280);
KW_FIELD(ProgressOwner, HookPrefix, 0x298); KW_FIELD(ProgressOwner, Limit, 0x2a4); KW_FIELD(ProgressOwner, HookContext, 0x2a8);
KW_FIELD(ProgressOwner, Current, 0x2c4); KW_FIELD(ProgressOwner, Saved, 0x2cc); KW_FIELD(ProgressOwner, Origin, 0x2d0);
struct FloatKey { std::uint8_t Unknown[0x28]; float Key; };
KW_FIELD(FloatKey, Key, 0x28);
void Median_Three(FloatKey** a, FloatKey** b, FloatKey** c) {
    if ((*a)->Key > (*b)->Key) { auto* t = *a; *a = *b; *b = t; }
    if ((*b)->Key > (*c)->Key) {
        auto* t = *b; *b = *c; *c = t;
        if ((*a)->Key > (*b)->Key) { t = *a; *a = *b; *b = t; }
    }
}
// 0x40-byte hash container constructed at 1402225e0: load factor, list, vector, mask, max bucket count.
struct EmptyHash {
    std::uint8_t Flag; std::uint8_t Unknown1[3]; float LoadFactor; game_stl::List List;
    Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t MaxBuckets;
};
KW_FIELD(EmptyHash, Flag, 0); KW_FIELD(EmptyHash, LoadFactor, 4); KW_FIELD(EmptyHash, List, 8);
KW_FIELD(EmptyHash, Buckets, 0x18); KW_FIELD(EmptyHash, Mask, 0x30); KW_FIELD(EmptyHash, MaxBuckets, 0x38);
static_assert(sizeof(EmptyHash) == 0x40);
} // namespace
namespace leaf {
void Update_Hook_Origin_KW(void* self, std::uint32_t value, std::uint8_t save) {
    auto* p = static_cast<ProgressOwner*>(self);
    if (!p->View) return;
    p->HookContext = p->Source ? p->Source->Context : nullptr;
    p->Current = value;
    const float scale = static_cast<float>(Read_First_Of_Zeroed_Pair());
    Read_Second_Of_Zeroed_Pair();
    const float start = ((p->Border + p->Top) + p->View->Top) * scale;
    const float span = ((p->Height - (p->Border + p->Border)) * scale + start) - start;
    std::uint32_t originPosition, valuePosition, limitPosition;
    Forward_To_Global_Hook_KW_Entry(p->HookPrefix, p->Origin, 0, &originPosition);
    Forward_To_Global_Hook_KW_Entry(p->HookPrefix, value, 0, &valuePosition);
    if (value == p->Limit) limitPosition = valuePosition;
    else Forward_To_Global_Hook_KW_Entry(p->HookPrefix, value, 1, &limitPosition);
    if (static_cast<std::int32_t>(valuePosition) < static_cast<std::int32_t>(originPosition)) p->Origin = value;
    else if (static_cast<float>(static_cast<std::int32_t>(limitPosition)) >
             (static_cast<float>(static_cast<std::int32_t>(originPosition)) + span) - 3.0f) { // 1408007d8
        const auto distance = limitPosition - static_cast<std::uint32_t>(static_cast<std::int32_t>(span)) + 3u;
        std::int32_t count, complete;
        Query_Hook_Progress_CK(p->HookPrefix, distance, &count, &complete);
        std::uint32_t position;
        Forward_To_Global_Hook_KW_Entry(p->HookPrefix, count, 0, &position);
        auto result = static_cast<std::uint32_t>(count);
        if (static_cast<std::int32_t>(position) < static_cast<std::int32_t>(distance)) ++result;
        p->Origin = result;
    }
    if (save) p->Saved = p->Current;
    p->Relative = p->Current - p->Origin;
}
REIMPL_REPLACE(0x1401f67f0, leaf::Update_Hook_Origin_KW);

void Choose_Float_Pivot_KW(void* first, void* middle, void* last) {
    auto** a = static_cast<FloatKey**>(first); auto** b = static_cast<FloatKey**>(middle); auto** c = static_cast<FloatKey**>(last);
    const auto distance = c - a;
    if (distance > 40) {
        const auto step = (distance + 1) >> 3;
        Median_Three(a, a + step, a + 2 * step);
        Median_Three(b - step, b, b + step);
        Median_Three(c - 2 * step, c - step, c);
        Median_Three(a + step, b, c - step);
    } else Median_Three(a, b, c);
}
REIMPL_REPLACE(0x140210da0, leaf::Choose_Float_Pivot_KW);
void* Construct_Hash_Array_KW(void* unused, void* first, std::uint64_t count) {
    return engine::signals::Construct_Deferred_Range(unused,first,count);
}
REIMPL_REPLACE(0x1402225e0, leaf::Construct_Hash_Array_KW);
} // namespace leaf

namespace {
// Packed entries preserve the unaligned qword writes and untouched gaps of 14022acc0.
#pragma pack(push, 1)
struct ClearEntry {
    std::uint64_t Header; std::uint16_t Type; std::uint8_t Enabled; std::uint8_t Unknown0B;
    std::uint64_t Values[6]; std::uint8_t Flag; std::uint8_t Unknown3D[3];
    std::uint32_t Count; std::uint8_t Unknown44[4]; std::uint64_t Tail;
};
struct ClearOwner {
    std::uint64_t Header; std::uint8_t Enabled; std::uint8_t Unknown09[3];
    std::uint64_t Value; std::uint32_t Count; std::int64_t Index; ClearEntry Entries[32];
};
#pragma pack(pop)
KW_FIELD(ClearEntry, Header, 0); KW_FIELD(ClearEntry, Type, 8); KW_FIELD(ClearEntry, Enabled, 0xa);
KW_FIELD(ClearEntry, Values, 0xc); KW_FIELD(ClearEntry, Flag, 0x3c); KW_FIELD(ClearEntry, Count, 0x40);
KW_FIELD(ClearEntry, Tail, 0x48); static_assert(sizeof(ClearEntry) == 0x50);
KW_FIELD(ClearOwner, Header, 0); KW_FIELD(ClearOwner, Enabled, 8); KW_FIELD(ClearOwner, Value, 0xc);
KW_FIELD(ClearOwner, Count, 0x14); KW_FIELD(ClearOwner, Index, 0x18); KW_FIELD(ClearOwner, Entries, 0x20);
struct SphericalBasis {
    float Theta, Phi; float X, Y, Z; float Constant; float FirstY, FirstZ, FirstX;
    float XY, YZ, Zonal, XZ, Difference;
};
KW_FIELD(SphericalBasis, Theta, 0); KW_FIELD(SphericalBasis, Phi, 4);
KW_FIELD(SphericalBasis, X, 8); KW_FIELD(SphericalBasis, Y, 0xc); KW_FIELD(SphericalBasis, Z, 0x10);
KW_FIELD(SphericalBasis, Constant, 0x14); KW_FIELD(SphericalBasis, FirstY, 0x18); KW_FIELD(SphericalBasis, FirstZ, 0x1c);
KW_FIELD(SphericalBasis, FirstX, 0x20); KW_FIELD(SphericalBasis, XY, 0x24); KW_FIELD(SphericalBasis, YZ, 0x28);
KW_FIELD(SphericalBasis, Zonal, 0x2c); KW_FIELD(SphericalBasis, XZ, 0x30); KW_FIELD(SphericalBasis, Difference, 0x34);
} // namespace
namespace leaf {

std::uint32_t Build_Axis_Angle_Matrix_KW(float* output, const float* axis, float angle) {
    const float sine = Sine(angle), cosine = Cosine(angle);
    // Reload the axis between row stores, matching possible source/output aliasing.
    float x = axis[0], y = axis[1], z = axis[2];
    const float xz = z * x * (1.0f - cosine) + sine * y;
    const float xy = y * x * (1.0f - cosine) - sine * z;
    const float xx = (1.0f - x * x) * cosine + x * x;
    output[2] = xz; output[3] = 0; output[1] = xy; output[0] = xx;
    x = axis[0]; y = axis[1]; z = axis[2];
    const float yz = z * y * (1.0f - cosine) - sine * x;
    const float yy = (1.0f - y * y) * cosine + y * y;
    const float yx = y * x * (1.0f - cosine) + sine * z;
    output[7] = 0; output[6] = yz; output[5] = yy; output[4] = yx;
    x = axis[0]; y = axis[1]; z = axis[2];
    const float zz = (1.0f - z * z) * cosine + z * z;
    const float zy = z * y * (1.0f - cosine) + sine * x;
    const float zx = z * x * (1.0f - cosine) - sine * y;
    output[9] = zy; output[8] = zx; output[10] = zz; output[11] = 0;
    return 0; // XOR EAX,EAX before the matrix stores.
}
REIMPL_REPLACE(0x14022ddc0, leaf::Build_Axis_Angle_Matrix_KW);
float Matrix_Determinant_KW(const float* m) {
    const float a = m[10], b = m[11], c = m[15], d = m[14], e = m[9];
    const float first = (((a * c - b * d) * m[5] + 0.0f) - (m[9] * c - m[13] * b) * m[6]) +
                        (m[9] * d - m[13] * a) * m[7];
    const float second = (((a * c - b * d) * m[4] + 0.0f) - (m[8] * c - m[12] * b) * m[6]) +
                         (m[8] * d - m[12] * a) * m[7];
    const float third = (((e * c - b * m[13]) * m[4] + 0.0f) - (m[8] * c - m[12] * b) * m[5]) +
                        (m[8] * m[13] - m[12] * e) * m[7];
    const float fourth = (((e * d - a * m[13]) * m[4] + 0.0f) - (m[8] * d - m[12] * a) * m[5]) +
                         (m[8] * m[13] - m[12] * e) * m[6];
    return (((first * m[0] + 0.0f) - second * m[1]) + third * m[2]) - fourth * m[3];
}
REIMPL_REPLACE(0x1402329f0, leaf::Matrix_Determinant_KW);
void Set_Spherical_Basis_KW(void* self, float theta, float phi) {
    auto* p = static_cast<SphericalBasis*>(self);
    p->Theta = theta; p->Phi = phi;
    const float firstSine = Sine(theta);
    p->X = Cosine(phi) * firstSine;
    const float secondSine = Sine(theta);
    p->Y = Sine(phi) * secondSine;
    p->Z = Cosine(theta);
    p->Constant = 0.282095f; // 0x3e906ec1
    constexpr float firstScale = 0.48860299587249756f; // 140854f64
    constexpr float crossScale = 1.0925480127334595f; // 140854f74
    p->FirstY = p->Y * firstScale; p->FirstZ = p->Z * firstScale; p->FirstX = p->X * firstScale;
    p->XY = (p->Y * crossScale) * p->X;
    p->YZ = (p->Z * crossScale) * p->Y;
    p->Zonal = (((p->Z * 3.0f) * p->Z) - 1.0f) * 0.31539198756217957f; // 1408007d8, 1407ffaf8, 140854f60
    p->XZ = (p->X * crossScale) * p->Z;
    p->Difference = (p->X * p->X - p->Y * p->Y) * 0.5462740063667297f; // 140854f68
}
REIMPL_REPLACE(0x140236200, leaf::Set_Spherical_Basis_KW);
} // namespace leaf
