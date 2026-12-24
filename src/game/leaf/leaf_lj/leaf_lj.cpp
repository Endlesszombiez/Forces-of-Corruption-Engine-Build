#include "game/render/camera_fitting.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/render_state.hpp"
#include "game/anim/matrix_math.hpp"
// Ready group lj. Original names unknown; layouts follow the assigned disassembly.
#include "leaf_api_lj.hpp"
#include "core/hook.hpp"
#include <type_traits>
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include <string>

void Accumulate_Staged_SH_Irradiance(); // public recovered 0x140197980, leaf_jw
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string*); // 0x14011f9c0
void Set_Slot_Object_Flags(std::int32_t, void*, std::uint8_t, std::uint8_t); // 0x14013d400

namespace {
#define LJ_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
using game_stl::String;
using game_stl::WString;
struct Vec3 { float X, Y, Z; };
LJ_FIELD(Vec3, X, 0); LJ_FIELD(Vec3, Y, 4); LJ_FIELD(Vec3, Z, 8);
static_assert(sizeof(Vec3) == 12);
struct Matrix34 { float M[3][4]; };
struct Matrix44 { float M[4][4]; };
LJ_FIELD(Matrix34, M, 0); LJ_FIELD(Matrix44, M, 0);
static_assert(sizeof(Matrix34) == 0x30); static_assert(sizeof(Matrix44) == 0x40);
void Identity(Matrix44& m) {
    for (int r = 0; r != 4; ++r) for (int c = 0; c != 4; ++c) m.M[r][c] = r == c ? 1.0f : 0.0f;
}
void Transpose(const Matrix44& source, Matrix44& dest) {
    for (int r = 0; r != 4; ++r) for (int c = 0; c != 4; ++c) dest.M[r][c] = source.M[c][r];
}
// alLightContext data, identified by its chunk 0x2441001 saver and SH use.
struct LightContext {
    std::uint8_t Unknown[0x10];
    Vec3 Ambient;
    float Weights[3];
    Vec3 Colors[3];
    Vec3 Specular[3];
    Vec3 Directions[3];
    float Coefficients[27];
};
LJ_FIELD(LightContext, Ambient, 0x10); LJ_FIELD(LightContext, Weights, 0x1c);
LJ_FIELD(LightContext, Colors, 0x28); LJ_FIELD(LightContext, Specular, 0x4c);
LJ_FIELD(LightContext, Directions, 0x70); LJ_FIELD(LightContext, Coefficients, 0x94);
static_assert(sizeof(LightContext) == 0x100);
struct Float4 { float X, Y, Z, W; };
LJ_FIELD(Float4, X, 0); LJ_FIELD(Float4, Y, 4); LJ_FIELD(Float4, Z, 8); LJ_FIELD(Float4, W, 12);
// Shader staging region: offsets established by 140195bd0 and 1401971b0.
struct LightingGlobals {
    Vec3 Specular[3];
    std::uint8_t Gap7c[4];
    Float4 Ambient;
    std::uint8_t Gap90[0x28];
    Float4 WeightedColors[3];
    Float4 DirectionVectors[3];
    std::uint8_t Gap118[0x30];
    Vec3 Directions[3];
    std::uint8_t Gap16c[0x94];
    Matrix44 CombinedMatrices[3];
    float CombinedCoefficients[27];
    std::uint8_t Gap32c[0x34];
    Vec3 AmbientCopy;
    std::uint8_t Gap36c[0x4c];
    Float4 WeightedSpecular[3];
    Vec3 Colors[3];
    std::uint8_t Gap40c[4];
    Matrix44 BaseMatrices[3];
    std::uint8_t Gap4d0[0x10];
    float BaseCoefficients[27];
    std::uint8_t Gap54c[4];
    float Weights[3];
};
LJ_FIELD(LightingGlobals, Specular, 0); LJ_FIELD(LightingGlobals, Ambient, 0x28);
LJ_FIELD(LightingGlobals, WeightedColors, 0x60); LJ_FIELD(LightingGlobals, DirectionVectors, 0x90);
LJ_FIELD(LightingGlobals, Directions, 0xf0); LJ_FIELD(LightingGlobals, CombinedMatrices, 0x1a8);
LJ_FIELD(LightingGlobals, CombinedCoefficients, 0x268); LJ_FIELD(LightingGlobals, AmbientCopy, 0x308);
LJ_FIELD(LightingGlobals, WeightedSpecular, 0x360); LJ_FIELD(LightingGlobals, Colors, 0x390);
LJ_FIELD(LightingGlobals, BaseMatrices, 0x3b8); LJ_FIELD(LightingGlobals, BaseCoefficients, 0x488);
LJ_FIELD(LightingGlobals, Weights, 0x4f8);
LightingGlobals* Lighting() { return engine::graphics::Lighting_Field<LightingGlobals,0x140a70058>(); }
void Build_Matrices(const float* coefficients, Matrix44* stored) {
    Matrix44 red, green, blue;
    leaf::SH_Irradiance_Matrices_CE(coefficients, &red.M[0][0], &green.M[0][0], &blue.M[0][0]);
    Transpose(red, stored[0]); Transpose(green, stored[1]); Transpose(blue, stored[2]);
}
void Update_Combined() {
    engine::graphics::Update_Combined_Irradiance();
}
// Render state: 1401abed0 constructs matrices and 1401ac5f0 uploads transforms.
struct TransformSource {
    std::uint8_t Unknown[8]; std::int32_t Count;
    std::uint8_t UnknownC[0x34]; Matrix34* Transforms;
};
LJ_FIELD(TransformSource, Count, 8); LJ_FIELD(TransformSource, Transforms, 0x40);
struct IndexSource { std::uint8_t Unknown[8]; std::int32_t* Values; std::int32_t Count; };
LJ_FIELD(IndexSource, Values, 8); LJ_FIELD(IndexSource, Count, 0x10);
struct RenderState {
    std::uint8_t Flags[10]; std::uint8_t UnknownA[2];
    std::uint8_t FloatDefaults[0x338];
    Matrix44 BaseMatrices[3]; std::uint8_t Unknown404[4];
    TransformSource* Source; IndexSource* Indices;
    std::uint32_t Modes[8]; Matrix34 StageSource[8]; Matrix44 StageUpload[8];
    std::uint8_t Enabled; std::uint8_t Unknown7B9[3]; Matrix44 Matrices[7];
    std::uint8_t Unknown97C[0x20]; std::uint8_t DirtyTransforms, UseIndices;
    std::uint8_t Unknown99E[2]; Matrix44* Upload;
    Matrix44* Pointers[1];
};
LJ_FIELD(RenderState, Flags, 0); LJ_FIELD(RenderState, FloatDefaults, 0xc);
LJ_FIELD(RenderState, BaseMatrices, 0x344); LJ_FIELD(RenderState, Source, 0x408);
LJ_FIELD(RenderState, Indices, 0x410); LJ_FIELD(RenderState, Modes, 0x418);
LJ_FIELD(RenderState, StageSource, 0x438); LJ_FIELD(RenderState, StageUpload, 0x5b8);
LJ_FIELD(RenderState, Enabled, 0x7b8); LJ_FIELD(RenderState, Matrices, 0x7bc);
LJ_FIELD(RenderState, DirtyTransforms, 0x99c); LJ_FIELD(RenderState, UseIndices, 0x99d);
LJ_FIELD(RenderState, Upload, 0x9a0); LJ_FIELD(RenderState, Pointers, 0x9a8);
// Arcball state, no vtable. Matrix/quaternion fields come from D3DX call sites.
struct Arcball {
    std::int32_t Width, Height; float Radius, TranslationScale;
    Float4 DragStart, Rotation;
    Matrix44 RotationMatrix, DragMatrix, TranslationMatrix, TranslationStep;
    std::int32_t Dragging, Flip;
};
LJ_FIELD(Arcball, Width, 0); LJ_FIELD(Arcball, Height, 4); LJ_FIELD(Arcball, Radius, 8);
LJ_FIELD(Arcball, TranslationScale, 0xc); LJ_FIELD(Arcball, DragStart, 0x10); LJ_FIELD(Arcball, Rotation, 0x20);
LJ_FIELD(Arcball, RotationMatrix, 0x30); LJ_FIELD(Arcball, DragMatrix, 0x70);
LJ_FIELD(Arcball, TranslationMatrix, 0xb0); LJ_FIELD(Arcball, TranslationStep, 0xf0);
LJ_FIELD(Arcball, Dragging, 0x130); LJ_FIELD(Arcball, Flip, 0x134);
struct MouseState { std::int32_t X, Y; std::uint8_t Gap[4]; Vec3 Sphere; };
LJ_FIELD(MouseState, X, 0); LJ_FIELD(MouseState, Y, 4); LJ_FIELD(MouseState, Sphere, 0xc);
// MSVC unordered-map header and bucket/node links, shared by the six insertions.
struct Links { Links* Next; Links* Previous; };
LJ_FIELD(Links, Next, 0); LJ_FIELD(Links, Previous, 8);
struct Bucket { Links* First; Links* Last; };
LJ_FIELD(Bucket, First, 0); LJ_FIELD(Bucket, Last, 8);
struct HashTable {
    std::uint32_t Unknown; float MaxLoad; Links* Head; std::uint64_t Size;
    Bucket* Buckets; std::uint8_t Unknown20[0x10]; std::uint64_t Mask, BucketCount;
};
LJ_FIELD(HashTable, MaxLoad, 4); LJ_FIELD(HashTable, Head, 8); LJ_FIELD(HashTable, Size, 0x10);
LJ_FIELD(HashTable, Buckets, 0x18); LJ_FIELD(HashTable, Mask, 0x30); LJ_FIELD(HashTable, BucketCount, 0x38);
struct SearchResult { Links* Before; Links* Found; };
LJ_FIELD(SearchResult, Before, 0); LJ_FIELD(SearchResult, Found, 8);
struct InsertResult { Links* Node; std::uint8_t Inserted; };
LJ_FIELD(InsertResult, Node, 0); LJ_FIELD(InsertResult, Inserted, 8);
struct IdNode { Links Link; std::int32_t Key; std::uint32_t Padding; };
LJ_FIELD(IdNode, Link, 0); LJ_FIELD(IdNode, Key, 0x10);
struct IdPointerNode { IdNode Base; void* Value; };
LJ_FIELD(IdPointerNode, Base, 0); LJ_FIELD(IdPointerNode, Value, 0x18); static_assert(sizeof(IdPointerNode) == 0x20);
struct IdStringValue { std::int32_t Key; std::uint32_t Padding; String Value; };
LJ_FIELD(IdStringValue, Key, 0); LJ_FIELD(IdStringValue, Value, 8);
struct IdStringNode { IdNode Base; String Value; };
LJ_FIELD(IdStringNode, Base, 0); LJ_FIELD(IdStringNode, Value, 0x18); static_assert(sizeof(IdStringNode) == 0x38);
struct OverridesNode { IdNode Base; std::uint8_t Records[0x630]; };
LJ_FIELD(OverridesNode, Base, 0); LJ_FIELD(OverridesNode, Records, 0x18); static_assert(sizeof(OverridesNode) == 0x648);
struct NameStringValue { String Key, Value; };
LJ_FIELD(NameStringValue, Key, 0); LJ_FIELD(NameStringValue, Value, 0x20);
struct NameStringNode { Links Link; NameStringValue Value; };
LJ_FIELD(NameStringNode, Link, 0); LJ_FIELD(NameStringNode, Value, 0x10); static_assert(sizeof(NameStringNode) == 0x50);
struct NameIdValue { String Key; std::uint32_t Id; };
LJ_FIELD(NameIdValue, Key, 0); LJ_FIELD(NameIdValue, Id, 0x20);
struct NameIdNode { Links Link; NameIdValue Value; };
LJ_FIELD(NameIdNode, Link, 0); LJ_FIELD(NameIdNode, Value, 0x10); static_assert(sizeof(NameIdNode) == 0x38);
struct NameOverrideValue {
    String Key; WString Text; std::uint64_t Object; std::uint32_t Id;
    float First[4], Second[4]; std::uint8_t FlagA, FlagB, Padding[2];
    std::uint32_t Scale, Mode;
};
LJ_FIELD(NameOverrideValue, Key, 0); LJ_FIELD(NameOverrideValue, Text, 0x20);
LJ_FIELD(NameOverrideValue, Object, 0x40); LJ_FIELD(NameOverrideValue, Id, 0x48);
LJ_FIELD(NameOverrideValue, First, 0x4c); LJ_FIELD(NameOverrideValue, Second, 0x5c);
LJ_FIELD(NameOverrideValue, FlagA, 0x6c); LJ_FIELD(NameOverrideValue, FlagB, 0x6d);
LJ_FIELD(NameOverrideValue, Scale, 0x70); LJ_FIELD(NameOverrideValue, Mode, 0x74);
struct NameOverrideNode { Links Link; NameOverrideValue Value; };
LJ_FIELD(NameOverrideNode, Link, 0); LJ_FIELD(NameOverrideNode, Value, 0x10); static_assert(sizeof(NameOverrideNode) == 0x88);
std::uint64_t Id_Hash(std::uint32_t key) {
    const auto x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    auto result = static_cast<std::int32_t>((x % 127773u) * 16807u - (x / 127773u) * 2836u);
    if (result < 0) result = static_cast<std::int32_t>(static_cast<std::uint32_t>(result) + 0x7fffffffu);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(result));
}
SearchResult Find_Id(HashTable* table, std::int32_t key, std::uint64_t hash) {
    const auto bucket = table->Buckets[hash & table->Mask];
    auto* node = bucket.Last;
    if (node == table->Head) return {table->Head, nullptr};
    while (key < reinterpret_cast<IdNode*>(node)->Key) {
        if (node == bucket.First) return {node, nullptr};
        node = node->Previous;
    }
    return {node->Next, reinterpret_cast<IdNode*>(node)->Key >= key ? node : nullptr};
}
// Preserve unsigned-qword-to-float, ceil and float-to-unsigned-qword instruction paths,
// including the INT_MIN indefinite result and unordered COMISS branch direction.
float Unsigned_Float(std::uint64_t n) {
    if (static_cast<std::int64_t>(n) >= 0) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half = static_cast<float>(static_cast<std::int64_t>((n >> 1) | (n & 1)));
    return half + half;
}
std::uint64_t Growth_Count(float numerator, float load, std::uint64_t buckets) {
    float desired = numerator / load;
    const auto truncated = _mm_cvttss_si32(_mm_set_ss(desired));
    if (truncated != INT32_MIN && static_cast<float>(truncated) != desired) {
        const std::uint32_t increment = (_mm_movemask_ps(_mm_set_ss(desired)) & 1) ^ 1;
        desired = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) + increment));
    }
    // 0x140800808: 2^63, verified in the original image.
    constexpr float boundary = 9223372036854775808.0f;
    std::uint64_t high = 0;
    if (desired >= boundary) { desired -= boundary; if (!(desired >= boundary)) high = 0x8000000000000000ull; }
    const auto converted = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(desired))) + high;
    const auto minimum = converted > 8 ? converted : 8;
    if (buckets >= minimum) return buckets;
    if (buckets < 0x200 && buckets * 8 >= minimum) return buckets * 8;
    return minimum;
}
bool Needs_Rehash(HashTable* table, float& numerator) {
    numerator = Unsigned_Float(table->Size + 1);
    return !(table->MaxLoad >= numerator / Unsigned_Float(table->BucketCount));
}
void Link_Node(HashTable* table, Links* node, Links* before, std::uint64_t hash) {
    auto* previous = before->Previous;
    ++table->Size;
    node->Next = before; node->Previous = previous;
    previous->Next = node; before->Previous = node;
    auto& bucket = table->Buckets[hash & table->Mask];
    if (bucket.First == table->Head) { bucket.First = node; bucket.Last = node; }
    else if (bucket.First == before) bucket.First = node;
    else if (bucket.Last == previous) bucket.Last = node;
}
[[noreturn]] void Too_Long() {
    reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800768));
    __assume(0);
}
template<class Node, class Construct>
void* Insert_Id(void* self, void* output, const void* value, std::uint64_t limit, Construct construct) {
    auto* table = static_cast<HashTable*>(self); auto* result = static_cast<InsertResult*>(output);
    const auto key = *static_cast<const std::int32_t*>(value);
    const auto hash = Id_Hash(static_cast<std::uint32_t>(key));
    auto position = Find_Id(table, key, hash);
    if (position.Found) { result->Node = position.Found; result->Inserted = 0; return output; }
    if (table->Size == limit) Too_Long();
    auto* node = static_cast<Node*>(game_stl::Game_New(sizeof(Node)));
    construct(node, value);
    float numerator;
    if (Needs_Rehash(table, numerator)) {
        try {leaf::Rehash_Integer_Table_KU(table, Growth_Count(numerator, table->MaxLoad, table->BucketCount));}
        catch(...) {if constexpr(std::is_same_v<Node,IdPointerNode>)game_stl::Game_Delete(node,sizeof(Node));throw;}
        position = Find_Id(table, node->Base.Key, hash);
    }
    Link_Node(table, &node->Base.Link, position.Before, hash);
    result->Node = &node->Base.Link; result->Inserted = 1;
    return output;
}
template<class Node, class Construct>
void* Insert_Name(void* self, void* output, const void* value, std::uint64_t limit, Construct construct) {
    auto* table = static_cast<HashTable*>(self); auto* result = static_cast<InsertResult*>(output);
    const auto hash = static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self), static_cast<const std::string*>(value)));
    SearchResult position;
    leaf::Find_String_Hash_Position_KO(self, &position, value, hash);
    if (position.Found) { result->Node = position.Found; result->Inserted = 0; return output; }
    if (table->Size == limit) Too_Long();
    auto* node = static_cast<Node*>(game_stl::Game_New(sizeof(Node)));
    construct(node, value);
    float numerator;
    if (Needs_Rehash(table, numerator)) {
        leaf::Rehash_String_Nodes_KV(table, Growth_Count(numerator, table->MaxLoad, table->BucketCount));
        auto* returned = static_cast<SearchResult*>(leaf::Find_String_Hash_Position_KO(self, &position, &node->Value.Key, hash));
        position = *returned;
    }
    Link_Node(table, &node->Link, position.Before, hash);
    result->Node = &node->Link; result->Inserted = 1;
    return output;
}
} // namespace

namespace leaf {
void Stage_Light_Context_LJ(const void* self) {
    engine::graphics::Stage_Light_Context(self);
}
REIMPL_REPLACE(0x140195bd0, leaf::Stage_Light_Context_LJ);
void* Get_Combined_Irradiance_LJ() {
    return engine::graphics::Combined_Irradiance();
}
REIMPL_REPLACE(0x1401971b0, leaf::Get_Combined_Irradiance_LJ);
void Update_Combined_Irradiance_LJ() {
    engine::graphics::Update_Combined_Irradiance();
}
REIMPL_REPLACE(0x140197610, leaf::Update_Combined_Irradiance_LJ);

void Draw_Polygon_Outlines_LJ(void* self, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t mode) {
    engine::graphics::Draw_Polygon_Outlines(self,red,green,blue,mode);
}


void* Get_Transform_Pointers_LJ(void* self) {
    return engine::graphics::Transform_Pointers(self);
}
REIMPL_REPLACE(0x1401ac5f0, leaf::Get_Transform_Pointers_LJ);

void Draw_And_Clear_Boxes_LJ(void* self, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t mode) {
    engine::graphics::Draw_And_Clear_Cull_Boxes(self,red,green,blue,mode);
}

std::uint32_t Save_Light_Context_LJ(void* self, void* output) {
    auto* source = static_cast<LightContext*>(self); auto* writer = static_cast<ChunkWriterClass*>(output);
    writer->Begin_Chunk(0x2441001);
    std::uint32_t ok = 1;
    const auto write = [&](std::uint8_t id, const void* value, std::int32_t bytes) {
        ok &= static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(id));
        ok &= static_cast<std::uint32_t>(writer->Write(value, bytes, nullptr));
        ok &= static_cast<std::uint32_t>(writer->End_Micro_Chunk());
    };
    write(1, &source->Ambient, 12);
    for (int i = 0; i != 3; ++i) write(static_cast<std::uint8_t>(i + 2), &source->Weights[i], 4);
    for (int i = 0; i != 3; ++i) write(static_cast<std::uint8_t>(i + 5), &source->Colors[i], 12);
    for (int i = 0; i != 3; ++i) write(static_cast<std::uint8_t>(i + 8), &source->Specular[i], 12);
    for (int i = 0; i != 3; ++i) write(static_cast<std::uint8_t>(i + 11), &source->Directions[i], 12);
    write(14, source->Coefficients, 0x6c);
    writer->End_Chunk();
    return ok;
}
REIMPL_REPLACE(0x1401bab70, leaf::Save_Light_Context_LJ);

void* Insert_Id_Overrides_LJ(void* self, void* result, const void* value) {
    return Insert_Id<OverridesNode>(self, result, value, 0x28c1978feb9f34, [](OverridesNode* node, const void* source) {
        node->Base.Key = *static_cast<const std::int32_t*>(source);
        std::memset(node->Records, 0, sizeof(node->Records));
        Construct_Record58_Array_LJ_Entry(node->Records);
    });
}
REIMPL_REPLACE(0x1401beec0, leaf::Insert_Id_Overrides_LJ);
void* Insert_Name_Override_LJ(void* self, void* result, const void* value) {
    return Insert_Name<NameOverrideNode>(self, result, value, 0x1e1e1e1e1e1e1e1, [](NameOverrideNode* node, const void* source) {
        const auto* p = static_cast<const NameOverrideValue*>(source); auto& d = node->Value;
        Copy_String_Construct(&d.Key, &p->Key); Copy_Construct_WString(&d.Text, &p->Text);
        d.Object = p->Object; d.Id = p->Id;
        Copy_Float4(d.First, p->First); Copy_Float4(d.Second, p->Second);
        d.FlagA = p->FlagA; d.FlagB = p->FlagB; d.Scale = p->Scale; d.Mode = p->Mode;
    });
}
REIMPL_REPLACE(0x1401bf300, leaf::Insert_Name_Override_LJ);
void* Insert_Name_String_LJ(void* self, void* result, const void* value) {
    return Insert_Name<NameStringNode>(self, result, value, 0x333333333333333, [](NameStringNode* node, const void* source) {
        const auto* p = static_cast<const NameStringValue*>(source);
        Copy_String_Construct(&node->Value.Key, &p->Key); Copy_String_Construct(&node->Value.Value, &p->Value);
    });
}
REIMPL_REPLACE(0x1401bf5a0, leaf::Insert_Name_String_LJ);
void* Insert_Id_Pointer_LJ(void* self, void* result, const void* value) {
    return Insert_Id<IdPointerNode>(self, result, value, 0x7ffffffffffffff, [](IdPointerNode* node, const void* source) {
        node->Base.Key = *static_cast<const std::int32_t*>(source); node->Value = nullptr;
    });
}
REIMPL_REPLACE(0x1401ca8f0, leaf::Insert_Id_Pointer_LJ);
void* Insert_Name_Id_LJ(void* self, void* result, const void* value) {
    return Insert_Name<NameIdNode>(self, result, value, 0x492492492492492, [](NameIdNode* node, const void* source) {
        const auto* p = static_cast<const NameIdValue*>(source);
        Copy_String_Construct(&node->Value.Key, &p->Key); node->Value.Id = p->Id;
    });
}
REIMPL_REPLACE(0x1401d9070, leaf::Insert_Name_Id_LJ);
void* Insert_Id_String_LJ(void* self, void* result, const void* value) {
    return Insert_Id<IdStringNode>(self, result, value, 0x492492492492492, [](IdStringNode* node, const void* source) {
        const auto* p = static_cast<const IdStringValue*>(source);
        node->Base.Key = p->Key; Copy_String_Construct(&node->Value, &p->Value);
    });
}
REIMPL_REPLACE(0x1401d92b0, leaf::Insert_Id_String_LJ);

std::uint32_t Handle_Arcball_Mouse_LJ(void* self, std::uintptr_t window, std::uint32_t message, std::uintptr_t buttons, std::uintptr_t point) {
    (void)window;
    auto* arc = static_cast<Arcball*>(self); auto* mouse = reimpl::at<MouseState>(0x140a70614);
    const auto x = static_cast<std::int32_t>(static_cast<std::int16_t>(point));
    const auto y = static_cast<std::int32_t>(static_cast<std::int16_t>(point >> 16));
    if (message == 0x202) arc->Dragging = 0;
    else if (message == 0x201) {
        arc->Dragging = 1; Vec3 sphere;
        auto* result = Map_Point_To_Unit_Sphere_LJ_Entry(self, &sphere.X, x, y);
        std::memcpy(&mouse->Sphere, result, sizeof(Vec3)); arc->DragStart = arc->Rotation;
    } else if (message == 0x200) {
        if (buttons & 1) {
            if (arc->Dragging) {
                Vec3 sphere, start, current, middle;
                Map_Point_To_Unit_Sphere_LJ_Entry(self, &sphere.X, x, y);
                reimpl::call<Vec3*>(0x1407a8815, &start, &mouse->Sphere);
                reimpl::call<Vec3*>(0x1407a8815, &current, &sphere);
                middle = {current.X + start.X, current.Y + start.Y, start.Z + current.Z};
                reimpl::call<Vec3*>(0x1407a8815, &middle, &middle);
                const Float4 delta = {middle.Z * start.Y - middle.Y * start.Z,
                                      middle.X * start.Z - middle.Z * start.X,
                                      middle.Y * start.X - middle.X * start.Y,
                                      (middle.Y * start.Y + middle.X * start.X) + middle.Z * start.Z};
                arc->Rotation = arc->DragStart;
                reimpl::call<Float4*>(0x1407a8839, &arc->Rotation, &arc->Rotation, &delta);
                reimpl::call<Matrix44*>(0x1407a8821, &arc->DragMatrix, &delta);
            } else Identity(arc->DragMatrix);
            reimpl::call<Matrix44*>(0x1407a8821, &arc->RotationMatrix, &arc->Rotation);
            arc->Dragging = 1;
        } else if (buttons & 0x12) {
            const auto dy = static_cast<std::int32_t>(static_cast<std::uint32_t>(mouse->Y) - static_cast<std::uint32_t>(y));
            float z = (static_cast<float>(dy) * arc->TranslationScale) / static_cast<float>(arc->Height);
            float tx = 0, ty = 0;
            if (buttons & 2) {
                const auto dx = static_cast<std::int32_t>(static_cast<std::uint32_t>(mouse->X) - static_cast<std::uint32_t>(x));
                ty = z + z; z = 0;
                tx = ((static_cast<float>(dx) * arc->TranslationScale) / static_cast<float>(arc->Width)) * -2.0f;
            } else z *= 5.0f;
            engine::math::Matrix_Translation( &arc->TranslationStep, tx, ty, z);
            engine::math::Matrix_Multiply( &arc->TranslationMatrix, &arc->TranslationMatrix, &arc->TranslationStep);
            mouse->Y = y; mouse->X = x;
        }
    } else if (message == 0x204 || message == 0x207) { mouse->Y = y; mouse->X = x; }
    else return 0;
    return 1;
}
REIMPL_REPLACE(0x1401aafd0, leaf::Handle_Arcball_Mouse_LJ);
} // namespace leaf
