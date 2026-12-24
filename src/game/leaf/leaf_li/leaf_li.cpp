#include "game/render/scene_frame.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_normals.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/task_context.hpp"
#include "game/render/float_partition.hpp"
#include "game/render/task_sort.hpp"
#include "game/render/render_statistics.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <emmintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);

namespace {
// Original names unknown. Height samples are signed words in four-byte cells;
// 140135b80 reads dimensions +10/+14 and scale factors +9c/+a4.
struct Height_Cell_LI { std::int16_t Height; std::uint16_t Other; };
static_assert(sizeof(Height_Cell_LI) == 4);
static_assert(offsetof(Height_Cell_LI, Height) == 0);
struct Height_Map_LI {
    std::uint8_t Unknown00[0x10];
    std::int32_t Width, Height;
    std::uint8_t Unknown18[8];
    Height_Cell_LI* Cells;
    std::uint8_t Unknown28[0x74];
    float Cell_Scale;
    std::uint8_t UnknownA0[4];
    float Height_Scale;
};
static_assert(offsetof(Height_Map_LI, Width) == 0x10);
static_assert(offsetof(Height_Map_LI, Height) == 0x14);
static_assert(offsetof(Height_Map_LI, Cells) == 0x20);
static_assert(offsetof(Height_Map_LI, Cell_Scale) == 0x9c);
static_assert(offsetof(Height_Map_LI, Height_Scale) == 0xa4);
std::int32_t Clamp_Grid_LI(std::int32_t value, std::int32_t maximum) {
    return value < 0 ? 0 : (value > maximum ? maximum : value);
}

// Camera copy 140140280: scalar words, one byte flag, two 66-dword records.
struct Dword_Block_LI { std::uint32_t Values[66]; };
static_assert(sizeof(Dword_Block_LI) == 0x108);
static_assert(offsetof(Dword_Block_LI, Values) == 0);
struct Camera_State_LI {
    std::uint32_t Transform_And_Parameters[24];
    std::uint8_t Flag60;
    std::uint8_t Unknown61[3];
    std::uint32_t Parameters[36];
    Dword_Block_LI Frustum;
    Dword_Block_LI Auxiliary_Frustum;
    std::uint8_t Flag304;
};
static_assert(offsetof(Camera_State_LI, Transform_And_Parameters) == 0);
static_assert(offsetof(Camera_State_LI, Flag60) == 0x60);
static_assert(offsetof(Camera_State_LI, Parameters) == 0x64);
static_assert(offsetof(Camera_State_LI, Frustum) == 0xf4);
static_assert(offsetof(Camera_State_LI, Auxiliary_Frustum) == 0x1fc);
static_assert(offsetof(Camera_State_LI, Flag304) == 0x304);

// MSVC string-keyed asset hash table. The two lookup outputs are insertion
// position and matching node, as confirmed by 14011f570.
struct Asset_Value_LI { game_stl::String Key; void* Asset; };
static_assert(offsetof(Asset_Value_LI, Key) == 0);
static_assert(offsetof(Asset_Value_LI, Asset) == 0x20);
struct Asset_Node_LI {
    Asset_Node_LI* Next;
    Asset_Node_LI* Prev;
    Asset_Value_LI Value;
};
static_assert(sizeof(Asset_Node_LI) == 0x38);
static_assert(offsetof(Asset_Node_LI, Next) == 0);
static_assert(offsetof(Asset_Node_LI, Prev) == 8);
static_assert(offsetof(Asset_Node_LI, Value) == 0x10);
struct Asset_Bucket_LI { Asset_Node_LI* First; Asset_Node_LI* Last; };
static_assert(sizeof(Asset_Bucket_LI) == 0x10);
static_assert(offsetof(Asset_Bucket_LI, First) == 0);
static_assert(offsetof(Asset_Bucket_LI, Last) == 8);
struct Asset_Map_LI {
    std::uint32_t Unknown00;
    float Max_Load;
    Asset_Node_LI* Head;
    std::uint64_t Size;
    game_stl::Vector<Asset_Bucket_LI> Buckets;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(offsetof(Asset_Map_LI, Max_Load) == 4);
static_assert(offsetof(Asset_Map_LI, Head) == 8);
static_assert(offsetof(Asset_Map_LI, Size) == 0x10);
static_assert(offsetof(Asset_Map_LI, Buckets) == 0x18);
static_assert(offsetof(Asset_Map_LI, Mask) == 0x30);
static_assert(offsetof(Asset_Map_LI, Bucket_Count) == 0x38);
struct Asset_Position_LI { Asset_Node_LI* Position; Asset_Node_LI* Match; };
static_assert(offsetof(Asset_Position_LI, Position) == 0);
static_assert(offsetof(Asset_Position_LI, Match) == 8);
struct Asset_Insert_Result_LI { Asset_Node_LI* Node; std::uint8_t Inserted; };
static_assert(offsetof(Asset_Insert_Result_LI, Node) == 0);
static_assert(offsetof(Asset_Insert_Result_LI, Inserted) == 8);
float Unsigned_To_Float_LI(std::uint64_t value) {
    if (value < (std::uint64_t{1} << 63)) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}


}

namespace leaf {
float Terrain_Smoothed_Normal_LI(void* object, std::int32_t x, std::int32_t y, float* out) {return engine::graphics::Terrain_Smoothed_Normal(object,x,y,out);}

void* Copy_Camera_State_LI(void* destination, const void* source) {
    return engine::graphics::Copy_Camera_State(destination,source);
}

void* Insert_Moved_Asset_LI(void* object, void* output, void* input) {
    auto* self = static_cast<Asset_Map_LI*>(object);
    auto* result = static_cast<Asset_Insert_Result_LI*>(output);
    auto* value = static_cast<Asset_Value_LI*>(input);
    const auto hash = static_cast<std::uint64_t>(Name_Hash_Schrage(
        reinterpret_cast<std::uint64_t>(self), reinterpret_cast<const std::string*>(&value->Key)));
    Asset_Position_LI position;
    Find_String_Hash_Position_KO(self, &position, &value->Key, hash);
    if (position.Match) {
        result->Node = position.Match;
        result->Inserted = 0;
        return output;
    }
    if (self->Size == 0x492492492492492ULL) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800768));
        __assume(0);
    }
    auto* node = static_cast<Asset_Node_LI*>(game_stl::Game_New(0x38));
    node->Value.Key.Pointer = nullptr;
    node->Value.Key.Size = 0;
    node->Value.Key.Capacity = 0;
    std::memcpy(&node->Value.Key, &value->Key, 16);
    std::memcpy(&node->Value.Key.Size, &value->Key.Size, 16);
    game_stl::Construct_Empty(&value->Key);
    node->Value.Asset = value->Asset;
    std::uint64_t size = self->Size;
    const float next_size = Unsigned_To_Float_LI(size + 1);
    const std::uint64_t buckets = self->Bucket_Count;
    const float max_load = self->Max_Load;
    if (!(max_load >= next_size / Unsigned_To_Float_LI(buckets))) {
        float needed = next_size / max_load;
        const auto integer = _mm_cvttss_si32(_mm_set_ss(needed));
        if (integer != (-2147483647 - 1) && static_cast<float>(integer) != needed) {
            const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(integer) +
                (std::signbit(needed) ? 0u : 1u));
            needed = static_cast<float>(rounded);
        }
        std::uint64_t bias = 0;
        constexpr float high_bit = 9223372036854775808.0f; // .rdata 140800808
        if (needed >= high_bit) {
            needed = needed - high_bit;
            if (!(needed >= high_bit)) bias = std::uint64_t{1} << 63;
        }
        const auto count = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(needed))) + bias;
        const auto minimum = count > 8 ? count : 8;
        auto requested = buckets;
        if (buckets < minimum) {
            requested = buckets < 0x200 ? buckets * 8 : minimum;
            if (requested < minimum) requested = minimum;
        }
        Rehash_String_Nodes_KV(self, requested);
        const auto* found = static_cast<Asset_Position_LI*>(Find_String_Hash_Position_KO(self, &position, &node->Value.Key, hash));
        size = self->Size;
        position = *found;
    }
    auto* at = position.Position;
    auto* previous = at->Prev;
    self->Size = size + 1;
    node->Next = at;
    node->Prev = previous;
    previous->Next = node;
    at->Prev = node;
    auto& bucket = self->Buckets.First[hash & self->Mask];
    if (bucket.First == self->Head) { bucket.First = node; bucket.Last = node; }
    else if (bucket.First == at) bucket.First = node;
    else if (bucket.Last == previous) bucket.Last = node;
    result->Node = node;
    result->Inserted = 1;
    return output;
}
REIMPL_REPLACE(0x140144d00, leaf::Insert_Moved_Asset_LI);

void* Construct_Render_Task_State_LI(void* object,void* context,void* target) {return engine::graphics::Construct_Render_Task_Context(object,context,target);}
}

#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cmath>
#include <cstring>

void Set_Slot_Object_Flags(std::int32_t slot, void* object, std::uint8_t first, std::uint8_t second);

namespace {
struct LI_M_Vec3 { float X, Y, Z; };
static_assert(sizeof(LI_M_Vec3) == 12);
static_assert(offsetof(LI_M_Vec3, X) == 0);
static_assert(offsetof(LI_M_Vec3, Y) == 4);
static_assert(offsetof(LI_M_Vec3, Z) == 8);
struct LI_M_Box { float Center[3], Extent[3]; };
static_assert(offsetof(LI_M_Box, Center) == 0);
static_assert(offsetof(LI_M_Box, Extent) == 12);
// Original names unknown: linked spatial buckets, as traversed by 1401496d0.
struct LI_M_Bounded_Object { std::uint8_t Pad[0x20]; LI_M_Box* Bounds; };
static_assert(offsetof(LI_M_Bounded_Object, Bounds) == 0x20);
struct LI_M_Node { void* Unused; LI_M_Node* Next; void* Unused_10; LI_M_Bounded_Object* Object; };
static_assert(offsetof(LI_M_Node, Next) == 8);
static_assert(offsetof(LI_M_Node, Object) == 0x18);
struct LI_M_Bucket { LI_M_Node Head; std::uint8_t Pad[0x28]; };
static_assert(sizeof(LI_M_Bucket) == 0x48);
static_assert(offsetof(LI_M_Bucket, Head) == 0);
struct LI_M_Bucket_Owner { std::uint8_t Pad[0x6c2f0]; LI_M_Bucket Buckets[12]; };
static_assert(offsetof(LI_M_Bucket_Owner, Buckets) == 0x6c2f0);

// Spline owner fields used by the chunk serializer. SplineClass occupies c8 bytes.
struct LI_M_Spline_Owner {
    std::uint8_t Pad_00[0x20]; std::uint8_t Spline[0xc8];
    std::uint32_t Value_E8; std::uint8_t Pad_EC[0x10];
    std::uint32_t Value_FC, Value_100; std::uint8_t Pad_104[0xa0];
    std::uint32_t Value_1A4, Value_1A8; std::uint8_t Pad_1AC[4]; float* Point_Values;
    std::uint8_t Pad_1B8[0x2c]; std::uint32_t Value_1E4, Value_1E8, Value_1EC;
    std::uint8_t Pad_1F0[0x38]; game_stl::String Name;
    std::uint32_t Value_248; std::uint8_t Pad_24C[4]; game_stl::Vector<float> Values;
    std::uint32_t Value_268, Value_26C; std::uint8_t Flag_270, Flag_271;
};
#define LI_M_OFFSET(type, field, offset) static_assert(offsetof(type, field) == offset)
LI_M_OFFSET(LI_M_Spline_Owner, Spline, 0x20);
LI_M_OFFSET(LI_M_Spline_Owner, Value_E8, 0xe8);
LI_M_OFFSET(LI_M_Spline_Owner, Value_FC, 0xfc);
LI_M_OFFSET(LI_M_Spline_Owner, Value_100, 0x100);
LI_M_OFFSET(LI_M_Spline_Owner, Value_1A4, 0x1a4);
LI_M_OFFSET(LI_M_Spline_Owner, Value_1A8, 0x1a8);
LI_M_OFFSET(LI_M_Spline_Owner, Point_Values, 0x1b0);
LI_M_OFFSET(LI_M_Spline_Owner, Value_1E4, 0x1e4);
LI_M_OFFSET(LI_M_Spline_Owner, Value_1E8, 0x1e8);
LI_M_OFFSET(LI_M_Spline_Owner, Value_1EC, 0x1ec);
LI_M_OFFSET(LI_M_Spline_Owner, Name, 0x228);
LI_M_OFFSET(LI_M_Spline_Owner, Value_248, 0x248);
LI_M_OFFSET(LI_M_Spline_Owner, Values, 0x250);
LI_M_OFFSET(LI_M_Spline_Owner, Value_268, 0x268);
LI_M_OFFSET(LI_M_Spline_Owner, Value_26C, 0x26c);
LI_M_OFFSET(LI_M_Spline_Owner, Flag_270, 0x270);
LI_M_OFFSET(LI_M_Spline_Owner, Flag_271, 0x271);

// Debug path points have a 44-byte stride; each point owns a count of segment pairs.
struct LI_M_Path_Point { LI_M_Vec3 Position; std::uint32_t Segments; std::uint8_t Pad[0x1c]; };
static_assert(sizeof(LI_M_Path_Point) == 0x2c);
LI_M_OFFSET(LI_M_Path_Point, Position, 0);
LI_M_OFFSET(LI_M_Path_Point, Segments, 0xc);
struct LI_M_Vertex { LI_M_Vec3 Position; std::uint32_t Color; std::uint64_t UV; };
static_assert(sizeof(LI_M_Vertex) == 0x18);
LI_M_OFFSET(LI_M_Vertex, Position, 0);
LI_M_OFFSET(LI_M_Vertex, Color, 0xc);
LI_M_OFFSET(LI_M_Vertex, UV, 0x10);
struct LI_M_Path {
    std::uint8_t Pad_00[0x50]; void* Terrain; std::uint8_t Pad_58[0x2c];
    std::int32_t Stream_Next; std::uint8_t Pad_88[0x10];
    LI_M_Path_Point* First; LI_M_Path_Point* Last;
    std::uint8_t Pad_A8[0x50]; LI_M_Vec3* Segment_First; LI_M_Vec3* Segment_Last;
};
LI_M_OFFSET(LI_M_Path, Terrain, 0x50);
LI_M_OFFSET(LI_M_Path, Stream_Next, 0x84);
LI_M_OFFSET(LI_M_Path, First, 0x98);
LI_M_OFFSET(LI_M_Path, Last, 0xa0);
LI_M_OFFSET(LI_M_Path, Segment_First, 0xf8);
LI_M_OFFSET(LI_M_Path, Segment_Last, 0x100);

std::int64_t LI_M_Path_Count(const LI_M_Path* path) {
    return static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(path->Last) - reinterpret_cast<std::uintptr_t>(path->First)) / 44;
}
void LI_M_Put_Vertex(LI_M_Vertex* vertex, const LI_M_Vec3& position, std::uint32_t color) {
    vertex->Position.X = position.X; vertex->Position.Y = position.Y; vertex->Position.Z = position.Z;
    vertex->Color = color; vertex->UV = 0;
}
std::int32_t LI_M_Fill_Path(LI_M_Path* path, LI_M_Vertex* output, std::int32_t count) {
    auto* const storage = output;
    std::uint32_t written = 0;
    std::uint64_t segment = 0;
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(LI_M_Path_Count(path)); ++i) {
        for (std::uint32_t j = 0; j < path->First[i].Segments; ++j) {
            const auto a = path->Segment_First[segment];
            const auto b = path->Segment_First[segment + 1];
            const LI_M_Vec3 middle{(a.X + b.X) * 0.5f, (a.Y + b.Y) * 0.5f, (a.Z + b.Z) * 0.5f};
            LI_M_Put_Vertex(output++, a, 0xffff0000);
            LI_M_Put_Vertex(output++, middle, 0xffff0000);
            LI_M_Put_Vertex(output++, middle, 0xff0000ff);
            LI_M_Put_Vertex(output++, path->Segment_First[segment + 1], 0xff0000ff);
            segment += 2; written += 4;
        }
    }
    output = storage + static_cast<std::int32_t>(written);
    for (std::int64_t i = 0; i < static_cast<std::int64_t>(count) - 1; ++i) {
        LI_M_Put_Vertex(output++, path->First[i].Position, 0xff00ff00);
        LI_M_Put_Vertex(output++, path->First[i + 1].Position, 0xff00ff00);
        written += 2;
    }
    return static_cast<std::int32_t>(written);
}
#undef LI_M_OFFSET
} // namespace

namespace leaf {
void Accumulate_Spatial_Bucket_Bounds_LI(void* self,float* out){engine::graphics::Accumulate_Queued_Task_Bounds(self,out);}
REIMPL_REPLACE(0x1401496d0, leaf::Accumulate_Spatial_Bucket_Bounds_LI);

bool Save_Spline_Owner_LI(void* self, void* stream) {
    auto* object = static_cast<LI_M_Spline_Owner*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    std::int32_t count = static_cast<std::int32_t>(statics::Vector_Size_Divided<0x10, 12>(object->Spline));
    bool ok = writer->Begin_Chunk(0x100);
    ok &= writer->Begin_Chunk(0x101);
    const auto scalar = [&](std::uint8_t id, const void* value, std::int32_t size) {
        ok &= writer->Begin_Micro_Chunk(id);
        ok &= writer->Write(value, size, nullptr);
        ok &= writer->End_Micro_Chunk();
    };
    scalar(0, &object->Value_E8, 4); scalar(1, &object->Value_FC, 4);
    scalar(2, &object->Value_1A4, 4); scalar(3, &object->Value_1E8, 4);
    scalar(4, &object->Value_1EC, 4); scalar(5, &object->Value_248, 4);
    scalar(6, &count, 4); scalar(10, &object->Value_268, 4);
    scalar(11, &object->Value_26C, 4); scalar(12, &object->Value_100, 4);
    scalar(13, &object->Value_1E4, 4); scalar(14, &object->Flag_270, 1);
    scalar(15, &object->Flag_271, 1); scalar(16, &object->Value_1A8, 4);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(0x103);
    writer->Write_String(object->Name.c_str(), nullptr); // Original deliberately ignores this result.
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(0x102);
    for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < count; ++i) {
        LI_M_Vec3 point;
        const auto* source = static_cast<LI_M_Vec3*>(Copy_Vec3_At_Index(object->Spline, &point, i));
        LI_M_Vec3 copy = *source;
        ok &= writer->Begin_Micro_Chunk(7);
        ok &= writer->Write(&copy.X, 4, nullptr);
        ok &= writer->Write(&copy.Y, 4, nullptr);
        ok &= writer->Write(&copy.Z, 4, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(0x104);
    for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < count; ++i) {
        const float value = object->Point_Values[i]; scalar(8, &value, 4);
    }
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(0x105);
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(object->Values.Last - object->Values.First); ++i) {
        const float value = object->Values.First[i]; scalar(9, &value, 4);
    }
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_REPLACE(0x140154270, leaf::Save_Spline_Owner_LI);

std::uint32_t Draw_Debug_Path_LI(void* self) {
    auto* path = static_cast<LI_M_Path*>(self);
    const auto count64 = LI_M_Path_Count(path);
    const auto count = static_cast<std::int32_t>(count64);
    if (count <= 2) return static_cast<std::uint32_t>(path->Last < path->First);
    const auto segment_count = static_cast<std::int32_t>(path->Segment_Last - path->Segment_First);
    std::uint64_t storage;
    Add_Int_To_Indexed_Entry_And_Lock(static_cast<std::int32_t>((static_cast<std::uint32_t>(segment_count) + static_cast<std::uint32_t>(count)) * 2 - 2), &storage);
    LI_M_Fill_Path(path, reinterpret_cast<LI_M_Vertex*>(storage), count);
    Set_Slot_Object_Flags(0, nullptr, 0, 0);
    return Bump_Slot_B_Then_Tail_14017fc70(3, 2, 0, 0);
}
REIMPL_REPLACE(0x14015b180, leaf::Draw_Debug_Path_LI);

void Fill_Debug_Path_And_Crosses_LI(void* self) {engine::graphics::Fill_Terrain_Ribbon_Debug(self,engine::graphics::Terrain_Ribbon_Debug()!=0);}
REIMPL_REPLACE(0x14015bf20, leaf::Fill_Debug_Path_And_Crosses_LI);


} // namespace leaf

#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"

namespace leaf {
std::uint32_t Advance_Stride2_Cursor_LI_Entry(std::int32_t delta, void** address, std::int32_t* value); // 0x1401802b0 // 0x1401802b0
}

namespace {
// Original names unknown: three partition specializations operating on 8-byte
// values, ordered by the second float, or pointers ordered by object +0x28.
using namespace engine::graphics::sorting_detail;

// Frame-statistics ring: twenty 48-byte samples and twelve accumulated fields.
struct Statistics_Sample_LI { float Values[12]; };
static_assert(sizeof(Statistics_Sample_LI) == 0x30);
static_assert(offsetof(Statistics_Sample_LI, Values) == 0);
struct Frame_Statistics_LI {
    std::int32_t Index;
    float Rate;
    std::uint8_t Unknown[8];
    Statistics_Sample_LI Samples[20];
    Statistics_Sample_LI Average;
};
static_assert(offsetof(Frame_Statistics_LI, Index) == 0);
static_assert(offsetof(Frame_Statistics_LI, Rate) == 4);
static_assert(offsetof(Frame_Statistics_LI, Samples) == 0x10);
static_assert(offsetof(Frame_Statistics_LI, Average) == 0x3d0);

// Global render batches: +4/+8 element counts, +0x30 list, +0x58 cached
// index and +0x60 cached list node. The node's +0x18 points into geometry.
struct Batch_Geometry_LI { std::uint8_t Prefix[0x10]; std::uint8_t Member; };
static_assert(offsetof(Batch_Geometry_LI, Member) == 0x10);
struct Batch_Node_LI {
    void* Unknown0;
    Batch_Node_LI* Next;
    void* Unknown10;
    std::uint8_t* Geometry_Member;
};
static_assert(offsetof(Batch_Node_LI, Next) == 8);
static_assert(offsetof(Batch_Node_LI, Geometry_Member) == 0x18);
struct Render_Batch_LI {
    std::uint32_t Unknown0;
    std::int32_t Vertex_Count;
    std::int32_t Index_Count;
    std::uint32_t Vertex_State;
    std::int32_t Vertex_Start;
    std::uint32_t Index_State;
    std::int32_t Index_Start;
    std::uint8_t Unknown1c[0x14];
    Batch_Node_LI* Head;
    std::uint8_t Unknown38[0x18];
    std::int32_t Count;
    std::uint32_t Unknown54;
    std::int32_t Cached_Index;
    std::uint32_t Unknown5c;
    Batch_Node_LI* Cached_Node;
    std::uint8_t Unknown68[0x18];
};
static_assert(sizeof(Render_Batch_LI) == 0x80);
static_assert(offsetof(Render_Batch_LI, Vertex_Count) == 4);
static_assert(offsetof(Render_Batch_LI, Index_Count) == 8);
static_assert(offsetof(Render_Batch_LI, Vertex_State) == 0xc);
static_assert(offsetof(Render_Batch_LI, Vertex_Start) == 0x10);
static_assert(offsetof(Render_Batch_LI, Index_State) == 0x14);
static_assert(offsetof(Render_Batch_LI, Index_Start) == 0x18);
static_assert(offsetof(Render_Batch_LI, Head) == 0x30);
static_assert(offsetof(Render_Batch_LI, Count) == 0x50);
static_assert(offsetof(Render_Batch_LI, Cached_Index) == 0x58);
static_assert(offsetof(Render_Batch_LI, Cached_Node) == 0x60);
}

namespace leaf {
void* Partition_Ascending_Values_LI(void* result, void* first, void* last) {
    return Partition_Equal_LI<Partition_Order_LI::Ascending_Qword>(result, static_cast<Partition_Value_LI*>(first), static_cast<Partition_Value_LI*>(last), Median_Ascending_KV);
}
REIMPL_REPLACE(0x14016d700, leaf::Partition_Ascending_Values_LI);
void* Partition_Ascending_Float_Pairs_LI(void* result, void* first, void* last) {
    return Partition_Equal_LI<Partition_Order_LI::Ascending_Pair>(result, static_cast<Partition_Value_LI*>(first), static_cast<Partition_Value_LI*>(last), Median_Ascending_Float_Pair_KV);
}
REIMPL_REPLACE(0x14016da70, leaf::Partition_Ascending_Float_Pairs_LI);

void* Advance_Frame_Statistics_LI(float elapsed) {return engine::graphics::Advance_Render_Statistics(elapsed);}

// No xrefs found for this callback. Only entry r8 is read; rcx/rdx are unused.
std::uintptr_t Emit_Render_Batches_LI(void*, void*, const std::uint32_t* state) {
    std::int32_t count = *engine::graphics::Shadow_Batch_Count_Field();
    const std::int64_t initial_count = count;
    std::uintptr_t result = static_cast<std::uintptr_t>(initial_count);
    for (std::int64_t index = 0; index < initial_count; ++index) {
        auto* batches = *engine::graphics::Shadow_Batch_Data<Render_Batch_LI*>();
        auto* batch = batches + (static_cast<std::int32_t>(index) >= count ? 0 : index);
        const std::int32_t entries = batch->Count;
        if (entries <= 0 || batch->Vertex_Count <= 0) continue;
        batch->Vertex_State = state[0];
        batch->Index_State = state[2];
        void* vertices;
        void* indices_raw;
        Take_Record_Slot_KK_Entry(batch->Vertex_Count, &vertices, &batch->Vertex_Start);
        Advance_Stride2_Cursor_LI_Entry(batch->Index_Count, &indices_raw, &batch->Index_Start);
        auto* indices = static_cast<std::uint16_t*>(indices_raw);
        std::uint32_t base = 0;
        for (std::int32_t entry = 0; entry < entries; ++entry) {
            const std::int32_t next = static_cast<std::int32_t>(static_cast<std::uint32_t>(batch->Cached_Index) + 1);
            if (entry == next) {
                batch->Cached_Index = next;
                batch->Cached_Node = batch->Cached_Node->Next;
            } else if (entry != batch->Cached_Index) {
                batch->Cached_Node = batch->Head;
                batch->Cached_Index = 0;
                for (std::int32_t position = 0; position < entry; ++position) {
                    batch->Cached_Node = batch->Cached_Node->Next;
                    batch->Cached_Index = position + 1;
                }
            }
            auto* member = batch->Cached_Node->Geometry_Member;
            void* geometry = member == nullptr ? nullptr : reinterpret_cast<Batch_Geometry_LI*>(member - offsetof(Batch_Geometry_LI, Member));
            Append_Geometry_KO(geometry, &vertices, &indices, &base);
        }
        count = *engine::graphics::Shadow_Batch_Count_Field();
        result = static_cast<std::uint32_t>(count);
    }
    return result;
}
REIMPL_REPLACE(0x140191590, leaf::Emit_Render_Batches_LI);
}
