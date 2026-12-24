#include "game/render/weather_system.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/resources.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/light_source.hpp"
#include "game/render/render_state.hpp"
#include "game/render/window_state.hpp"
#include "game/render/particle_geometry.hpp"
// Ready-retry group ko. Original names are unknown except RTTI names noted below.
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_ko.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace {
using game_stl::String;
using game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
#define KO_FIELD(T, F, O) static_assert(offsetof(T, F) == O)

// InternetPlayerStruct, identified by the DynamicVector instantiation and its callers.
struct InternetPlayer {
    WString Name, Text20, Text40;
    std::uint8_t Unknown60[0x68];
    WString TextC8, TextE8;
    std::uint8_t Unknown108[0x18];
    foundation::AnyDynamicVector Clans;
    std::uint8_t Unknown138[8];
    Vector<__m128i> Records;
    std::uint8_t Unknown158[0x10];
    String Text168, Text188;
    std::uint8_t Unknown1A8[0x10];
    foundation::AnyDynamicVector Values;
    std::uint8_t Unknown1D0[8];
};
KO_FIELD(InternetPlayer, Name, 0); KO_FIELD(InternetPlayer, Text20, 0x20);
KO_FIELD(InternetPlayer, Text40, 0x40); KO_FIELD(InternetPlayer, TextC8, 0xc8);
KO_FIELD(InternetPlayer, TextE8, 0xe8); KO_FIELD(InternetPlayer, Clans, 0x120);
KO_FIELD(InternetPlayer, Records, 0x140); KO_FIELD(InternetPlayer, Text168, 0x168);
KO_FIELD(InternetPlayer, Text188, 0x188); KO_FIELD(InternetPlayer, Values, 0x1b8);
static_assert(sizeof(InternetPlayer) == 0x1d8);

// ObjectiveStruct: callers 140325e30 / 140326b20 own DynamicVectorClass<ObjectiveStruct>.
struct TextPair50 { String Narrow; WString Wide; std::uint8_t Unknown40[0x10]; };
KO_FIELD(TextPair50, Narrow, 0); KO_FIELD(TextPair50, Wide, 0x20);
static_assert(sizeof(TextPair50) == 0x50);
struct ArrayCookie { std::uint64_t Count; };
KO_FIELD(ArrayCookie, Count, 0);
template<class T, class Destroy> void* Delete_Array_Or_Object(void* self, std::uint32_t flags, Destroy destroy) {
    auto* first = static_cast<T*>(self);
    if (flags & 2) {
        auto* cookie = reinterpret_cast<ArrayCookie*>(first) - 1;
        auto* last = first + cookie->Count;
        for (std::uint64_t n = cookie->Count; n != 0; --n) destroy(--last);
        if (flags & 1) game_stl::Game_Delete(cookie, cookie->Count * sizeof(T) + 8);
        return cookie;
    }
    destroy(first);
    if (flags & 1) game_stl::Game_Delete(first, sizeof(T));
    return first;
}

// Five string members and scalar suffix, stride 0xd0 as in 14007a3b0.
struct FiveTexts {
    std::uint64_t Key, Value;
    String Texts[5];
    std::uint32_t Scalars[7];
    std::uint8_t Flag;
    std::uint8_t UnknownCD[3];
};
KO_FIELD(FiveTexts, Key, 0); KO_FIELD(FiveTexts, Value, 8);
KO_FIELD(FiveTexts, Texts, 0x10); KO_FIELD(FiveTexts, Scalars, 0xb0); KO_FIELD(FiveTexts, Flag, 0xcc);
static_assert(sizeof(FiveTexts) == 0xd0);
// Keep the original 16-byte transfer order, including aliasing effects.
void Move_Text(String* dst, String* src) {
    *reinterpret_cast<std::uint64_t*>(dst->Buffer) = 0;
    dst->Size = 0; dst->Capacity = 0;
    auto lo = _mm_loadu_si128(reinterpret_cast<const __m128i*>(src->Buffer));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(dst->Buffer), lo);
    auto hi = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&src->Size));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&dst->Size), hi);
    src->Size = 0; src->Capacity = 15; src->Buffer[0] = 0;
}

struct RankedName {
    std::uint8_t Unknown00[4]; std::int32_t Rank;
    std::uint8_t Unknown08[0x90]; WString* Name;
};
KO_FIELD(RankedName, Rank, 4); KO_FIELD(RankedName, Name, 0x98);
struct HashNode { HashNode* Next; HashNode* Previous; String Key; };
struct HashBucket { HashNode* First; HashNode* Last; };
struct HashOwner {
    std::uint8_t Unknown00[8]; HashNode* Head;
    std::uint8_t Unknown10[8]; HashBucket* Buckets;
    std::uint8_t Unknown20[0x10]; std::uint64_t Mask;
};
struct HashResult { HashNode* Next; HashNode* Found; };
KO_FIELD(HashNode, Next, 0); KO_FIELD(HashNode, Previous, 8); KO_FIELD(HashNode, Key, 0x10);
KO_FIELD(HashBucket, First, 0); KO_FIELD(HashBucket, Last, 8);
KO_FIELD(HashOwner, Head, 8); KO_FIELD(HashOwner, Buckets, 0x18); KO_FIELD(HashOwner, Mask, 0x30);
KO_FIELD(HashResult, Next, 0); KO_FIELD(HashResult, Found, 8);
static_assert(sizeof(HashBucket) == 0x10);

struct Grid {
    std::uint8_t Unknown00[0x10]; std::int32_t Width, Height;
    std::uint8_t Unknown18[0x88]; float Scale;
};
KO_FIELD(Grid, Width, 0x10); KO_FIELD(Grid, Height, 0x14); KO_FIELD(Grid, Scale, 0xa0);
std::int32_t Floor_Index(float value) {
    std::int32_t integer = _mm_cvttss_si32(_mm_set_ss(value));
    if (integer != INT32_MIN && static_cast<float>(integer) != value) {
        integer -= static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(value) >> 31);
        value = static_cast<float>(integer);
    }
    return _mm_cvttss_si32(_mm_set_ss(value));
}
struct ConeChunk { std::uint32_t Kind; float Values[6]; float Inner, Outer; };
static_assert(sizeof(ConeChunk) == 0x24);
KO_FIELD(ConeChunk, Kind, 0); KO_FIELD(ConeChunk, Values, 4);
KO_FIELD(ConeChunk, Inner, 0x1c); KO_FIELD(ConeChunk, Outer, 0x20);
struct ConeOwner {
    std::uint8_t Unknown00[0xc8]; String Name; std::uint8_t UnknownE8[4];
    ConeChunk Parameters; float OuterCosine, InverseCosineDifference;
};
KO_FIELD(ConeOwner, Name, 0xc8); KO_FIELD(ConeOwner, Parameters, 0xec);
KO_FIELD(ConeOwner, OuterCosine, 0x110); KO_FIELD(ConeOwner, InverseCosineDifference, 0x114);

struct Float3 { float X, Y, Z; };
static_assert(sizeof(Float3) == 12);
struct TransformKind { std::uint8_t Unknown00[0x870]; std::int32_t Kind; };
KO_FIELD(TransformKind, Kind, 0x870);
struct VertexTransform {
    std::uint8_t Unknown00[0xe8]; Float3* Vertices;
    std::uint8_t UnknownF0[0x28]; TransformKind* Type;
    std::uint8_t Unknown120[0x38]; float Matrix[3][4];
};
KO_FIELD(VertexTransform, Vertices, 0xe8); KO_FIELD(VertexTransform, Type, 0x118);
KO_FIELD(VertexTransform, Matrix, 0x158);
struct ThreeVectors { Vector<std::uint16_t> First; Vector<std::uint8_t> Second; Vector<std::uint16_t> Third; };
KO_FIELD(ThreeVectors, First, 0); KO_FIELD(ThreeVectors, Second, 0x18); KO_FIELD(ThreeVectors, Third, 0x30);
static_assert(sizeof(ThreeVectors) == 0x48);
}

namespace leaf {


void* Delete_Strings_KO(void* self, std::uint32_t flags) {
    return Delete_Array_Or_Object<String>(self, flags, [](String* p) { game_stl::Tidy(p); });
}
REIMPL_REPLACE(0x14001eef0, leaf::Delete_Strings_KO);
void* Delete_WStrings_KO(void* self, std::uint32_t flags) {
    return Delete_Array_Or_Object<WString>(self, flags, [](WString* p) { game_stl::Tidy(p); });
}
REIMPL_REPLACE(0x14001f020, leaf::Delete_WStrings_KO);

std::uint64_t Assign_Qword_Storage_KO(void* self, std::uint64_t count, std::uint64_t value) {
    auto* p = static_cast<Vector<std::uint64_t>*>(self);
    const std::uint64_t old_count = p->size();
    if (count <= old_count) return Fill_Qwords_Alias_Checked_Entry(p->First, p->Last, &value);
    if (count > 0x1fffffffffffffffull) Throw_Bad_Array_New_Length_Entry();
    auto* buffer = static_cast<std::uint64_t*>(game_stl::Allocate_Bytes(count * 8));
    if (old_count) game_stl::Deallocate_Bytes(p->First, old_count * 8);
    p->First = buffer; p->Last = buffer + count; p->End = buffer + count;
    for (auto* cursor = buffer; cursor != buffer + count; ++cursor) *cursor = value;
    return reinterpret_cast<std::uint64_t>(buffer + count);
}
REIMPL_REPLACE(0x140048250, leaf::Assign_Qword_Storage_KO);


void Dispatch_Play_List_KO(void* value) {
    float color14[4], color15[4];
    Copy_Float4(color14, static_cast<float*>(engine::graphics::Palette_Color(14)));
    Copy_Float4(color15, static_cast<float*>(engine::graphics::Palette_Color(15)));
    String name;
    std::memcpy(name.Buffer, reimpl::at<void>(0x140815180), 15); name.Buffer[15] = 0;
    auto* counter = reimpl::at<std::uint32_t>(0x140a6201c);
    const auto serial = *counter; *counter = serial + 1;
    name.Size = 15; name.Capacity = 15;
    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a118f8),
        reinterpret_cast<const std::string*>(&name), value, serial, color14, color15, 0, 0, 1, 0);
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    tiny::Do_Nothing(); tiny::Do_Nothing(); // 1401f9440, color15 then color14
}
REIMPL_REPLACE(0x1400c9790, leaf::Dispatch_Play_List_KO);
std::int32_t Compare_Ranked_Wide_Names_KO(const void* left, const void* right) {
    const auto* a = static_cast<const RankedName*>(left); const auto* b = static_cast<const RankedName*>(right);
    if (a->Rank < b->Rank) return -1;
    if (a->Rank > b->Rank) return 1;
    String first, second;
    Construct_Utf8_From_Wide_BV(&first, a->Name->c_str());
    Construct_Utf8_From_Wide_BV(&second, b->Name->c_str());
    const auto result = foundation::Compare_Case_Insensitive(first.c_str(), second.c_str());
    game_stl::Tidy(&second);
    if (first.Capacity >= 16) game_stl::Deallocate_Bytes(first.Pointer, first.Capacity + 1);
    return result;
}
REIMPL_REPLACE(0x140104510, leaf::Compare_Ranked_Wide_Names_KO);

void Append_Geometry_KO(void* self, void** vertices, std::uint16_t** indices, std::uint32_t* base) {
    const auto* p=static_cast<const engine::graphics::Terrain_Shadow_Blob*>(self);
    const auto quality=p->Blend==12?static_cast<std::int32_t>(engine::graphics::Shader_Quality()):1;
    engine::graphics::Append_Terrain_Shadow_Geometry(self,vertices,indices,base,quality);
}
REIMPL_REPLACE(0x14012fe50, leaf::Append_Geometry_KO);
std::uint32_t Coordinates_To_Grid_KO(void* self, float x, float y, std::int32_t* out_x, std::int32_t* out_y) {
    auto* grid = static_cast<Grid*>(self); bool valid = true;
    if (out_x) {
        const auto v = Floor_Index(x * grid->Scale); *out_x = v;
        const auto bound = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) - 1);
        const auto clamped = v < 0 ? 0 : (v > bound ? bound : v); valid = clamped == v;
    }
    if (out_y) {
        const auto v = Floor_Index(y * grid->Scale); *out_y = v;
        const auto bound = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Height) - 1);
        const auto clamped = v < 0 ? 0 : (v > bound ? bound : v); valid = clamped == v && valid;
    }
    return valid ? 1u : 0u; // MOVZX EAX, r10b/r8b, not an AL-only return.
}
REIMPL_REPLACE(0x140136000, leaf::Coordinates_To_Grid_KO);

bool Read_Cone_Chunks_KO(void* self, void* input) {
 return self&&input&&SUCCEEDED(engine::graphics::Load_Light(*static_cast<engine::graphics::Light_Source*>(self),*static_cast<ChunkReaderClass*>(input)));
}
void Read_Transformed_Vertex_KO(void* self, std::int32_t index, float* output) {
    auto* p = static_cast<VertexTransform*>(self);
    if (p->Vertices) {
        const auto* v = p->Vertices + index;
        std::uint32_t bits; std::memcpy(&bits, &v->X, 4); std::memcpy(output, &bits, 4);
        std::memcpy(&bits, &v->Y, 4); std::memcpy(output + 1, &bits, 4);
        output[2] = v->Z; return;
    }
    const auto* table = (p->Type->Kind == 3 ? engine::graphics::Rotated_Triangles<Float3>() : engine::graphics::Rotated_Quads<Float3>());
    const auto* v = table + index;
    // First row starts with Y, as in MULSS / ADDSS order of the original.
    const float y0 = p->Matrix[0][1] * v->Y; const float z0 = p->Matrix[0][2] * v->Z;
    const float x0 = p->Matrix[0][0] * v->X; output[0] = (y0 + x0) + z0;
    const float y1 = p->Matrix[1][1] * v->Y; const float z1 = p->Matrix[1][2] * v->Z;
    const float x1 = p->Matrix[1][0] * v->X; output[1] = (x1 + y1) + z1;
    const float x2 = p->Matrix[2][0] * v->X; const float y2 = p->Matrix[2][1] * v->Y;
    const float z2 = p->Matrix[2][2] * v->Z; output[2] = (x2 + y2) + z2;
    // The recovered routine is void; all callers consume only output[0..2].
}
REIMPL_REPLACE(0x140169b60, leaf::Read_Transformed_Vertex_KO);
void Destroy_Three_Vector_Range_KO(void* first, void* last) {
    auto* p = static_cast<ThreeVectors*>(first); auto* end = static_cast<ThreeVectors*>(last);
    for (; p != end; ++p) {
        if (p->Third.First) game_stl::Free_Storage(&p->Third);
        if (p->Second.First) game_stl::Free_Storage(&p->Second);
        if (p->First.First) game_stl::Free_Storage(&p->First);
    }
}
REIMPL_REPLACE(0x1401a1500, leaf::Destroy_Three_Vector_Range_KO);
} // namespace leaf

namespace {
#pragma pack(push, 1)
// GameModeManagerClass (RTTI 14085af20); initializer writes only these members.

#pragma pack(pop)

struct TreeSentinel { TreeSentinel* Left; TreeSentinel* Parent; TreeSentinel* Right; std::uint16_t Flags; std::uint8_t Unknown1A[0xe]; };
KO_FIELD(TreeSentinel, Left, 0); KO_FIELD(TreeSentinel, Parent, 8);
KO_FIELD(TreeSentinel, Right, 0x10); KO_FIELD(TreeSentinel, Flags, 0x18);
static_assert(sizeof(TreeSentinel) == 0x28);
struct TreeContainer { TreeSentinel* Head; std::uint64_t Size; };
KO_FIELD(TreeContainer, Head, 0); KO_FIELD(TreeContainer, Size, 8);
struct TreeTextRecord { TreeContainer Trees[3]; String Texts[5]; };
KO_FIELD(TreeTextRecord, Trees, 0); KO_FIELD(TreeTextRecord, Texts, 0x30);
static_assert(sizeof(TreeTextRecord) == 0xd0);
#pragma pack(push, 1)
struct TreeTextGlobals {
    std::int32_t SelectedIndex;
    std::uint8_t Unknown4[0xc];
    TreeTextRecord Records[5];
    std::uint64_t Pointer420;
    std::uint8_t Unknown428[0x8];
    std::uint64_t Pointer430;
    std::int32_t InvalidIndex;
    std::uint32_t State43C;
    std::uint64_t Pointer440;
    float Value448;
    std::uint64_t PairBase;
    std::uint8_t Flag454;
    std::uint8_t Unknown455[0x3];
    std::int32_t PairValue;
    std::uint8_t Unknown45C[0x4];
    std::uint64_t Pointer460;
    std::uint8_t Unknown468[0x8];
    std::uint64_t TextSize;
    std::uint64_t TextCapacity;
    std::uint64_t Pointer480;
};
KO_FIELD(TreeTextGlobals, SelectedIndex, 0x0);
KO_FIELD(TreeTextGlobals, Records, 0x10);
KO_FIELD(TreeTextGlobals, Pointer420, 0x420);
KO_FIELD(TreeTextGlobals, Pointer430, 0x430);
KO_FIELD(TreeTextGlobals, InvalidIndex, 0x438);
KO_FIELD(TreeTextGlobals, State43C, 0x43c);
KO_FIELD(TreeTextGlobals, Pointer440, 0x440);
KO_FIELD(TreeTextGlobals, Value448, 0x448);
KO_FIELD(TreeTextGlobals, PairBase, 0x44c);
KO_FIELD(TreeTextGlobals, Flag454, 0x454);
KO_FIELD(TreeTextGlobals, PairValue, 0x458);
KO_FIELD(TreeTextGlobals, Pointer460, 0x460);
KO_FIELD(TreeTextGlobals, TextSize, 0x470);
KO_FIELD(TreeTextGlobals, TextCapacity, 0x478);
KO_FIELD(TreeTextGlobals, Pointer480, 0x480);
static_assert(sizeof(TreeTextGlobals) == 0x488);
#pragma pack(pop)
}

namespace leaf {

std::int32_t Initialize_Tree_Text_Globals_KO() {return engine::graphics::Initialize_Weather_System();}
REIMPL_REPLACE(0x140018ae0, leaf::Initialize_Tree_Text_Globals_KO);
}

namespace {
// Query passed to 1401a26f0: hit record, segment bounds and ray direction.
struct QueryHit {
    std::uint16_t Flags; std::uint16_t Padding;
    float Distance; std::uint32_t Unused08; float Normal[3];
    float Position[3];
};
KO_FIELD(QueryHit, Flags, 0); KO_FIELD(QueryHit, Distance, 4);
KO_FIELD(QueryHit, Unused08, 8); KO_FIELD(QueryHit, Normal, 0xc); KO_FIELD(QueryHit, Position, 0x18);
static_assert(sizeof(QueryHit) == 0x24);
struct SegmentQuery {
    QueryHit* Hit; std::uint64_t State; std::uint8_t Flag;
    std::uint8_t Padding11[3]; std::uint32_t Kind;
    Float3 Minimum, Maximum; std::uint64_t Unknown30;
    std::uint64_t Far38; std::uint32_t Unknown40; float Scale;
    float Limit, Far;
};
KO_FIELD(SegmentQuery, Hit, 0); KO_FIELD(SegmentQuery, State, 8);
KO_FIELD(SegmentQuery, Flag, 0x10); KO_FIELD(SegmentQuery, Kind, 0x14);
KO_FIELD(SegmentQuery, Minimum, 0x18); KO_FIELD(SegmentQuery, Maximum, 0x24);
KO_FIELD(SegmentQuery, Unknown30, 0x30); KO_FIELD(SegmentQuery, Far38, 0x38);
KO_FIELD(SegmentQuery, Unknown40, 0x40); KO_FIELD(SegmentQuery, Scale, 0x44);
KO_FIELD(SegmentQuery, Limit, 0x48); KO_FIELD(SegmentQuery, Far, 0x4c);
struct QueryOwner {
    std::uint8_t Unknown00[0x20]; std::uint8_t PointVectorPrefix[0x10]; Vector<Float3> Points;
    std::uint8_t Unknown48[0xc0]; std::uint8_t Tree[0x60]; void* Vertices; void* Triangles;
};
KO_FIELD(QueryOwner, Points, 0x30); KO_FIELD(QueryOwner, Tree, 0x108);
KO_FIELD(QueryOwner, Vertices, 0x168); KO_FIELD(QueryOwner, Triangles, 0x170);
// Device presentation state copied by 14017a010. Resource +0xc supplies a format word.
struct FormatResource { std::uint8_t Unknown00[0xc]; std::uint32_t Format; };
KO_FIELD(FormatResource, Format, 0xc);
struct PresentationSource {
    FormatResource* Resource; std::uint32_t Width, Height;
    std::uint8_t Unknown10[8]; std::uint32_t DepthFormat, WidthMode, HeightMode;
    std::uint8_t Unknown24[4]; std::uint32_t SwapMode;
};
KO_FIELD(PresentationSource, Resource, 0); KO_FIELD(PresentationSource, Width, 8);
KO_FIELD(PresentationSource, Height, 0xc); KO_FIELD(PresentationSource, DepthFormat, 0x18);
KO_FIELD(PresentationSource, WidthMode, 0x1c); KO_FIELD(PresentationSource, HeightMode, 0x20);
KO_FIELD(PresentationSource, SwapMode, 0x28);
struct PresentationParameters {
    std::uint32_t Width, Height, Format, BackBufferCount, WidthMode, HeightMode, SwapEffect;
    std::uint8_t Padding1C[4]; void* Window;
    std::uint32_t Windowed, EnableDepth, DepthFormat, Flags, RefreshRate, Interval;
};
KO_FIELD(PresentationParameters, Width, 0); KO_FIELD(PresentationParameters, Height, 4);
KO_FIELD(PresentationParameters, Format, 8); KO_FIELD(PresentationParameters, BackBufferCount, 0xc);
KO_FIELD(PresentationParameters, WidthMode, 0x10); KO_FIELD(PresentationParameters, HeightMode, 0x14);
KO_FIELD(PresentationParameters, SwapEffect, 0x18); KO_FIELD(PresentationParameters, Window, 0x20);
KO_FIELD(PresentationParameters, Windowed, 0x28); KO_FIELD(PresentationParameters, EnableDepth, 0x2c);
KO_FIELD(PresentationParameters, DepthFormat, 0x30); KO_FIELD(PresentationParameters, Flags, 0x34);
KO_FIELD(PresentationParameters, RefreshRate, 0x38); KO_FIELD(PresentationParameters, Interval, 0x3c);
struct PresentationGlobals {
    std::uint8_t Windowed; std::uint8_t Unknown01[0x17];
    PresentationSource WindowedSource; std::uint8_t Unknown48[0x18];
    PresentationSource FullscreenSource; std::uint8_t OverrideSize;
    std::uint8_t Unknown91[0xf]; PresentationParameters Output;
};
KO_FIELD(PresentationGlobals, Windowed, 0); KO_FIELD(PresentationGlobals, WindowedSource, 0x18);
KO_FIELD(PresentationGlobals, FullscreenSource, 0x60); KO_FIELD(PresentationGlobals, OverrideSize, 0x90);
KO_FIELD(PresentationGlobals, Output, 0xa0);
struct PresentationRectangle { std::uint32_t Left, Top, Right, Bottom; };
KO_FIELD(PresentationRectangle, Left, 0); KO_FIELD(PresentationRectangle, Top, 4); KO_FIELD(PresentationRectangle, Right, 8); KO_FIELD(PresentationRectangle, Bottom, 0xc);
}
namespace leaf {
std::uint8_t Query_Vertical_Segment_KO(void* self, const float* position) {
    auto* p = static_cast<QueryOwner*>(self);
    const auto count = static_cast<std::int32_t>(statics::Vector_Size_Divided<0x10, 0xc>(p->PointVectorPrefix));
    if (count < 3) return 0;
    QueryHit hit;
    hit.Flags = 1; hit.Distance = 1.0f; hit.Unused08 = 0;
    hit.Normal[0] = 0; hit.Normal[1] = 0; hit.Normal[2] = 1.0f;
    hit.Position[0] = 0; hit.Position[1] = 0; hit.Position[2] = 0;
    SegmentQuery query;
    query.Hit = &hit; query.State = 0; query.Flag = 0; query.Kind = 1;
    query.Minimum = {position[0], position[1], position[2] - 100000.0f};
    query.Maximum = {position[0], position[1], position[2] + 100000.0f}; // 140819914
    query.Unknown30 = 0; query.Far38 = 0x48435000; query.Unknown40 = 0; query.Scale = 1.0f;
    query.Limit = std::bit_cast<float>(0x511502f9u); // 140819918
    query.Far = std::bit_cast<float>(0x48435000u);
    return Query_Quantized_Tree(p->Tree, p->Vertices, 0x24, p->Triangles, &query);
}
REIMPL_REPLACE(0x140155d90, leaf::Query_Vertical_Segment_KO);

}

namespace {
#pragma pack(push, 1)
// Render globals reset by 140195820; float vectors identified from MOVUPS stores.
struct RenderGlobals {
    float ScaleA[3];
    float ScaleB[3];
    float ScaleC[3];
    float FarDistanceA;
    float ColorA[4];
    std::uint8_t Unknown38[0x18];
    std::uint64_t ZeroA8;
    std::uint64_t ZeroB0;
    float ColorB[4];
    float ColorC[4];
    float ColorD[4];
    float AxisA[4];
    float AxisB[4];
    float AxisC[4];
    float Zero118[4];
    float DepthBias[2];
    std::uint8_t UnknownD8[0x8];
    float DepthCoefficients[2];
    std::uint8_t UnknownE8[0x8];
    std::uint64_t Zero148;
    std::uint64_t UnitPair150;
    float Zero158;
    std::uint64_t UnitPair15C;
    float Zero164;
    float Unit168;
    std::uint8_t Unknown114[0x4];
    std::uint8_t Object6C[0x6c];
    float NearDistanceA;
    float Zero1E0[4];
    float Zero1F0[4];
    std::uint8_t Unknown1A8[0x12c];
    float FarDistanceB;
    float AxisD[4];
    float AxisE[4];
    float AxisF[4];
    std::uint64_t Zero360;
    std::uint32_t Zero368;
    float NearDistanceB;
    float Zero370[4];
    std::uint8_t Unknown328[0x8];
    float AxisG[4];
    float AxisH[4];
    float AxisI[4];
    float ColorE[4];
    float ColorF[4];
    float ColorG[4];
    float ColorH[3];
    float ColorI[3];
    float ColorJ[3];
    std::uint8_t Unknown3B4[0x144];
    float HalfScale[3];
};
#pragma pack(pop)
KO_FIELD(RenderGlobals, ScaleA, 0x0);
KO_FIELD(RenderGlobals, ScaleB, 0xc);
KO_FIELD(RenderGlobals, ScaleC, 0x18);
KO_FIELD(RenderGlobals, ColorA, 0x28);
KO_FIELD(RenderGlobals, ColorB, 0x60);
KO_FIELD(RenderGlobals, ColorC, 0x70);
KO_FIELD(RenderGlobals, ColorD, 0x80);
KO_FIELD(RenderGlobals, AxisA, 0x90);
KO_FIELD(RenderGlobals, AxisB, 0xa0);
KO_FIELD(RenderGlobals, AxisC, 0xb0);
KO_FIELD(RenderGlobals, Zero118, 0xc0);
KO_FIELD(RenderGlobals, DepthBias, 0xd0);
KO_FIELD(RenderGlobals, DepthCoefficients, 0xe0);
KO_FIELD(RenderGlobals, Zero1E0, 0x188);
KO_FIELD(RenderGlobals, Zero1F0, 0x198);
KO_FIELD(RenderGlobals, AxisD, 0x2d8);
KO_FIELD(RenderGlobals, AxisE, 0x2e8);
KO_FIELD(RenderGlobals, AxisF, 0x2f8);
KO_FIELD(RenderGlobals, Zero370, 0x318);
KO_FIELD(RenderGlobals, AxisG, 0x330);
KO_FIELD(RenderGlobals, AxisH, 0x340);
KO_FIELD(RenderGlobals, AxisI, 0x350);
KO_FIELD(RenderGlobals, ColorE, 0x360);
KO_FIELD(RenderGlobals, ColorF, 0x370);
KO_FIELD(RenderGlobals, ColorG, 0x380);
KO_FIELD(RenderGlobals, ColorH, 0x390);
KO_FIELD(RenderGlobals, ColorI, 0x39c);
KO_FIELD(RenderGlobals, ColorJ, 0x3a8);
KO_FIELD(RenderGlobals, HalfScale, 0x4f8);
KO_FIELD(RenderGlobals, FarDistanceA, 0x24);
KO_FIELD(RenderGlobals, NearDistanceA, 0x184);
KO_FIELD(RenderGlobals, FarDistanceB, 0x2d4);
KO_FIELD(RenderGlobals, NearDistanceB, 0x314);
KO_FIELD(RenderGlobals, Zero158, 0x100);
KO_FIELD(RenderGlobals, Zero164, 0x10c);
KO_FIELD(RenderGlobals, Unit168, 0x110);
KO_FIELD(RenderGlobals, Zero148, 0xf0);
KO_FIELD(RenderGlobals, UnitPair150, 0xf8);
KO_FIELD(RenderGlobals, UnitPair15C, 0x104);
KO_FIELD(RenderGlobals, Zero360, 0x308);
KO_FIELD(RenderGlobals, ZeroA8, 0x50);
KO_FIELD(RenderGlobals, ZeroB0, 0x58);
KO_FIELD(RenderGlobals, Zero368, 0x310);
KO_FIELD(RenderGlobals, Object6C, 0x118);
}
namespace leaf {
void Reset_Render_Globals_KO() {
    auto* g = engine::graphics::Lighting_Field<RenderGlobals,0x140a70058>();
    // Verified .rdata 14081ba00 = {1,1,1,1}; 140800840 = {0,0,1,0}.
    const float unit[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    const float axis[4] = {0.0f, 0.0f, 1.0f, 0.0f};
    std::memcpy(g->ScaleA, unit, sizeof g->ScaleA);
    std::memcpy(g->ScaleB, unit, sizeof g->ScaleB);
    std::memcpy(g->ScaleC, unit, sizeof g->ScaleC);
    std::memcpy(g->ColorA, unit, sizeof g->ColorA);
    std::memcpy(g->ColorB, unit, sizeof g->ColorB);
    std::memcpy(g->ColorC, unit, sizeof g->ColorC);
    std::memcpy(g->ColorD, unit, sizeof g->ColorD);
    std::memcpy(g->ColorE, unit, sizeof g->ColorE);
    std::memcpy(g->ColorF, unit, sizeof g->ColorF);
    std::memcpy(g->ColorG, unit, sizeof g->ColorG);
    std::memcpy(g->ColorH, unit, sizeof g->ColorH);
    std::memcpy(g->ColorI, unit, sizeof g->ColorI);
    std::memcpy(g->ColorJ, unit, sizeof g->ColorJ);
    std::memcpy(g->AxisA, axis, sizeof g->AxisA);
    std::memcpy(g->AxisB, axis, sizeof g->AxisB);
    std::memcpy(g->AxisC, axis, sizeof g->AxisC);
    std::memcpy(g->AxisD, axis, sizeof g->AxisD);
    std::memcpy(g->AxisE, axis, sizeof g->AxisE);
    std::memcpy(g->AxisF, axis, sizeof g->AxisF);
    std::memcpy(g->AxisG, axis, sizeof g->AxisG);
    std::memcpy(g->AxisH, axis, sizeof g->AxisH);
    std::memcpy(g->AxisI, axis, sizeof g->AxisI);
    g->HalfScale[0] = 0.5f; g->HalfScale[1] = 0.5f; g->HalfScale[2] = 0.5f;
    g->Zero148 = 0; g->UnitPair150 = 0x3f800000;
    g->Zero158 = 0; g->UnitPair15C = 0x3f800000; g->Zero164 = 0; g->Unit168 = 1.0f;
    g->Zero360 = 0; g->Zero368 = 0;
    Zero_Object_6c_Entry(g->Object6C);
    g->DepthBias[0] = std::bit_cast<float>(0xb951b717u); // 14081b9f0
    g->DepthBias[1] = 3.0f; // 1408007d8
    g->FarDistanceA = 10000.0f; g->NearDistanceA = 15000.0f;
    g->FarDistanceB = 10000.0f; g->NearDistanceB = 15000.0f;
    Update_Depth_Range_Coefficients();
    std::memset(g->Zero370, 0, sizeof g->Zero370);
    std::memset(g->Zero118, 0, sizeof g->Zero118);
    std::memset(g->Zero1E0, 0, sizeof g->Zero1E0);
    g->ZeroA8 = 0; g->ZeroB0 = 0;
    std::memset(g->Zero1F0, 0, sizeof g->Zero1F0);
}
REIMPL_REPLACE(0x140195820, leaf::Reset_Render_Globals_KO);
}
