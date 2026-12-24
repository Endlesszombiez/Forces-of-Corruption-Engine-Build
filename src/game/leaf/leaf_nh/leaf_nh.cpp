#include "game/audio/music_database.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/ai/data_manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/scene.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/terrain_decal_loading.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/mesh_queries.hpp"
// Ready group nh. Names describe the operations where original names are unknown.
#include "leaf_api_nh.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
#define NH_FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)
struct Vec3 { float X, Y, Z; };
NH_FIELD(Vec3, X, 0); NH_FIELD(Vec3, Y, 4); NH_FIELD(Vec3, Z, 8);
static_assert(sizeof(Vec3) == 12);

// alTerrainDecal (RTTI 0x140819878 / 0x1408198a0). Three 12-byte
// element vectors precede the pointer and 16-bit index vectors in its dtor.
struct TerrainDecal {
    void* Vtable;
    std::uint8_t Pad08[8];
    void* LinkVtable;
    std::uint8_t Pad18[8];
    void* Link;
    std::uint8_t Pad28[0x178];
    game_stl::Vector<Vec3> Positions, Normals, Coordinates;
    game_stl::Vector<void*> References;
    game_stl::Vector<std::uint16_t> Indices;
};
NH_FIELD(TerrainDecal, Vtable, 0); NH_FIELD(TerrainDecal, LinkVtable, 0x10);
NH_FIELD(TerrainDecal, Link, 0x20); NH_FIELD(TerrainDecal, Positions, 0x1a0);
NH_FIELD(TerrainDecal, Normals, 0x1b8); NH_FIELD(TerrainDecal, Coordinates, 0x1d0);
NH_FIELD(TerrainDecal, References, 0x1e8); NH_FIELD(TerrainDecal, Indices, 0x200);

// Mesh's optional quantized acceleration tree and 6-byte indexed triangles.
struct Mesh {
    std::uint8_t Pad00[0x24]; std::int32_t TriangleCount;
    std::uint8_t Pad28[0x70]; void* Tree;
    std::uint8_t PadA0[0x20]; Vec3* Vertices;
    std::uint8_t PadC8[0x28]; std::uint16_t (*Triangles)[3];
};
NH_FIELD(Mesh, TriangleCount, 0x24); NH_FIELD(Mesh, Tree, 0x98);
NH_FIELD(Mesh, Vertices, 0xc0); NH_FIELD(Mesh, Triangles, 0xf0);
struct MeshQuery { void* Hit; std::uint8_t Pad08[0x10]; float Ray[9]; };
NH_FIELD(MeshQuery, Hit, 0); NH_FIELD(MeshQuery, Ray, 0x18);
// The original reserves the entire 0x30 bytes from rsp+0x30 through +0x60.
struct TriangleWork { const Vec3* Vertices[3]; Vec3 Edge1, Edge2; };
NH_FIELD(TriangleWork, Vertices, 0); NH_FIELD(TriangleWork, Edge1, 0x18);
NH_FIELD(TriangleWork, Edge2, 0x24); static_assert(sizeof(TriangleWork) == 0x30);

// Fourteen layers, each with a pointer vector followed by emission counters.
struct RenderLayer {
    game_stl::Vector<void*> Objects;
    std::int32_t VertexCount, IndexCount;
    std::uint32_t SourceVertex;
    std::int32_t VertexStart;
    std::uint32_t SourceIndex;
    std::int32_t IndexStart;
};
NH_FIELD(RenderLayer, Objects, 0); NH_FIELD(RenderLayer, VertexCount, 0x18);
NH_FIELD(RenderLayer, IndexCount, 0x1c); NH_FIELD(RenderLayer, SourceVertex, 0x20);
NH_FIELD(RenderLayer, VertexStart, 0x24); NH_FIELD(RenderLayer, SourceIndex, 0x28);
NH_FIELD(RenderLayer, IndexStart, 0x2c); static_assert(sizeof(RenderLayer) == 0x30);
struct LayerOwner { std::uint8_t Pad00[0x150]; RenderLayer Layers[14]; };
NH_FIELD(LayerOwner, Layers, 0x150);

struct RenderLink {
    std::uint8_t Pad00[8]; RenderLink* Next;
    std::uint8_t Pad10[8]; void* Member;
};
NH_FIELD(RenderLink, Next, 8); NH_FIELD(RenderLink, Member, 0x18);
struct RenderListOwner {
    std::uint8_t Pad00[0x1c8]; RenderLink* First;
    std::uint8_t Pad1D0[0x18]; std::uint32_t Count;
    std::uint8_t Pad1EC[4]; std::int32_t CursorIndex;
    std::uint8_t Pad1F4[4]; RenderLink* Cursor;
};
NH_FIELD(RenderListOwner, First, 0x1c8); NH_FIELD(RenderListOwner, Count, 0x1e8);
NH_FIELD(RenderListOwner, CursorIndex, 0x1f0); NH_FIELD(RenderListOwner, Cursor, 0x1f8);
struct TerrainOwner { std::uint8_t Pad00[8]; RenderListOwner* Renderables; };
NH_FIELD(TerrainOwner, Renderables, 8);
struct Renderable {
    std::uint8_t Pad00[0x10]; std::uint8_t Member[0x10];
    std::uint8_t Pad20[0x39]; std::uint8_t Removed;
    std::uint8_t Pad5A[0xe6]; std::uint8_t Classified;
};
NH_FIELD(Renderable, Member, 0x10); NH_FIELD(Renderable, Removed, 0x59);
NH_FIELD(Renderable, Classified, 0x140);

// Embedded MultiLinkedListClass<alRenderable> and ReferenceListClass<alRenderable>
// (RTTI 0x14081bbc0 / 0x14081bbd8); the sentinel occupies five qwords.
struct SceneLink { SceneLink* Next; SceneLink* Prev; void* Owner; void* Member; void* Extra; };
NH_FIELD(SceneLink, Next, 0); NH_FIELD(SceneLink, Prev, 8);
NH_FIELD(SceneLink, Owner, 0x10); NH_FIELD(SceneLink, Member, 0x18); NH_FIELD(SceneLink, Extra, 0x20);
struct SceneList {
    void* Vtable; SceneLink Sentinel;
    std::int32_t Count, Enabled, CursorIndex; std::uint8_t Pad3C[4]; void* Cursor;
};
NH_FIELD(SceneList, Vtable, 0); NH_FIELD(SceneList, Sentinel, 8);
NH_FIELD(SceneList, Count, 0x30); NH_FIELD(SceneList, Enabled, 0x34);
NH_FIELD(SceneList, CursorIndex, 0x38); NH_FIELD(SceneList, Cursor, 0x40);
static_assert(sizeof(SceneList) == 0x48);
// alScene: RTTI at 0x14081bbf0, secondary vtables +0x10 and +0x20.
struct Scene {
    void* Vtable; std::uint8_t Pad08[8]; void* LinkVtable;
    std::uint8_t Pad18[8]; void* CullVtable; std::uint8_t Pad28[8];
    std::uint8_t Flags; std::uint8_t Pad31[0x97];
    SceneList Renderables, Visible, References;
    void* Object1A0; std::uint32_t Value1A8; float Origin[3];
    float Value1B8, Value1BC, ClearValues[6], Unit1D8;
    std::uint32_t Zero1DC, Zero1E0;
    float HalfValues[3], Distances[2], Scale[3];
    std::uint8_t Flag204, Pad205[3]; void* Object208;
    std::uint8_t Defaults[0x10];
};
NH_FIELD(Scene, Vtable, 0); NH_FIELD(Scene, LinkVtable, 0x10); NH_FIELD(Scene, CullVtable, 0x20);
NH_FIELD(Scene, Flags, 0x30); NH_FIELD(Scene, Renderables, 0xc8); NH_FIELD(Scene, Visible, 0x110);
NH_FIELD(Scene, References, 0x158); NH_FIELD(Scene, Object1A0, 0x1a0); NH_FIELD(Scene, Value1A8, 0x1a8);
NH_FIELD(Scene, Origin, 0x1ac); NH_FIELD(Scene, Value1B8, 0x1b8); NH_FIELD(Scene, Value1BC, 0x1bc);
NH_FIELD(Scene, ClearValues, 0x1c0); NH_FIELD(Scene, Unit1D8, 0x1d8); NH_FIELD(Scene, Zero1DC, 0x1dc);
NH_FIELD(Scene, Zero1E0, 0x1e0); NH_FIELD(Scene, HalfValues, 0x1e4); NH_FIELD(Scene, Distances, 0x1f0);
NH_FIELD(Scene, Scale, 0x1f8); NH_FIELD(Scene, Flag204, 0x204); NH_FIELD(Scene, Object208, 0x208);
NH_FIELD(Scene, Defaults, 0x210);

// Ray/box result occupies 0x24 bytes, between original stack offsets -0x48
// and -0x24. The two padding bytes following the flag word are not read.
struct RayBoxResult {
    std::uint16_t Flags; std::uint8_t Pad02[2]; float Fraction;
    std::uint32_t Value08; Vec3 Normal, Point;
};
NH_FIELD(RayBoxResult, Flags, 0); NH_FIELD(RayBoxResult, Fraction, 4);
NH_FIELD(RayBoxResult, Value08, 8); NH_FIELD(RayBoxResult, Normal, 0xc);
NH_FIELD(RayBoxResult, Point, 0x18); static_assert(sizeof(RayBoxResult) == 0x24);
struct TerrainPatch {
    std::uint8_t Pad00[8]; void* Terrain;
    std::uint8_t Pad10[0x20]; std::int32_t X, Y;
    std::uint8_t Pad38[0x18]; float Left, Bottom, Right, Top;
    std::uint8_t Pad60[0x48]; float Box[6];
};
NH_FIELD(TerrainPatch, Terrain, 8); NH_FIELD(TerrainPatch, X, 0x30); NH_FIELD(TerrainPatch, Y, 0x34);
NH_FIELD(TerrainPatch, Left, 0x50); NH_FIELD(TerrainPatch, Bottom, 0x54);
NH_FIELD(TerrainPatch, Right, 0x58); NH_FIELD(TerrainPatch, Top, 0x5c); NH_FIELD(TerrainPatch, Box, 0xa8);
struct Transform { std::uint32_t Components[12]; };
NH_FIELD(Transform, Components, 0); static_assert(sizeof(Transform) == 0x30);
struct Triangle { const Vec3* Vertices[3]; };
NH_FIELD(Triangle, Vertices, 0);
struct SegmentRay {
    Vec3 Origin; std::uint8_t Pad0C[0x18]; Vec3 Direction;
    float LengthSquared, Length;
};
NH_FIELD(SegmentRay, Origin, 0); NH_FIELD(SegmentRay, Direction, 0x24);
NH_FIELD(SegmentRay, LengthSquared, 0x30); NH_FIELD(SegmentRay, Length, 0x34);
struct IdentityTable {
    std::uint8_t Comparator, Pad01[3]; float MaximumLoad;
    foundation::IdentityNode* Head; std::uint64_t Count;
    game_stl::Vector<foundation::IdentityNode*> Buckets;
    std::uint64_t Mask, BucketCount;
};
NH_FIELD(IdentityTable, Comparator, 0); NH_FIELD(IdentityTable, MaximumLoad, 4);
NH_FIELD(IdentityTable, Head, 8); NH_FIELD(IdentityTable, Count, 0x10);
NH_FIELD(IdentityTable, Buckets, 0x18); NH_FIELD(IdentityTable, Mask, 0x30);
NH_FIELD(IdentityTable, BucketCount, 0x38); static_assert(sizeof(IdentityTable) == 0x40);
struct IdentityWork {
    std::uint8_t Active, Pad01[3]; std::uint32_t Value04, Mode, Index;
    IdentityTable Identities;
    game_stl::Vector<void*> First, Second;
    std::uint8_t Flag80, Pad81[7]; game_stl::Vector<void*> Third;
};
NH_FIELD(IdentityWork, Active, 0); NH_FIELD(IdentityWork, Value04, 4);
NH_FIELD(IdentityWork, Mode, 8); NH_FIELD(IdentityWork, Index, 0xc);
NH_FIELD(IdentityWork, Identities, 0x10); NH_FIELD(IdentityWork, First, 0x50);
NH_FIELD(IdentityWork, Second, 0x68); NH_FIELD(IdentityWork, Flag80, 0x80);
NH_FIELD(IdentityWork, Third, 0x88);
struct MapPair { std::uint64_t Key; std::uint32_t Value, Pad0C; };
NH_FIELD(MapPair, Key, 0); NH_FIELD(MapPair, Value, 8); static_assert(sizeof(MapPair) == 0x10);
struct DeferredPairs { game_stl::Vector<MapPair> Pairs; void* Map; };
NH_FIELD(DeferredPairs, Pairs, 0); NH_FIELD(DeferredPairs, Map, 0x18);
struct MapResult { void* Node; std::uint8_t Inserted, Padding[7]; };
static_assert(sizeof(MapResult) == 0x10);
struct FileDateNode { std::uint8_t Pad00[0x30]; std::uint64_t Date; };
NH_FIELD(FileDateNode, Date, 0x30);
struct FileDateCache { std::uint8_t Pad00[8]; std::uint8_t Map[8]; FileDateNode* Head; };
NH_FIELD(FileDateCache, Map, 8); NH_FIELD(FileDateCache, Head, 0x10);
struct HashPosition { FileDateNode* Next; FileDateNode* Found; };
NH_FIELD(HashPosition, Next, 0); NH_FIELD(HashPosition, Found, 8);
static_assert(sizeof(HashPosition) == 0x10);

float Sin(float x) { return foundation::Sine(x); }
float Cos(float x) { return foundation::Cosine(x); }
float Sqrt(float x) { return foundation::Square_Root(x); }
bool Needs_Trig(float x) { return (std::bit_cast<std::uint32_t>(x) & 0x7f800000u) > 0x1d000000u; }
void Initialize_List(SceneList& list,bool references) {
    if(references) engine::graphics::Construct_Scene_Reference_List(&list);
    else engine::graphics::Construct_Scene_Object_List(&list);
}
#undef NH_FIELD
}

namespace leaf {
void* Destroy_Terrain_Decal_NH(void* self) {return engine::graphics::Destroy_Terrain_Decal(self);}
REIMPL_REPLACE(0x14014ef40, leaf::Destroy_Terrain_Decal_NH);

std::uint32_t Query_Mesh_Triangles_NH(void* self,void* query){return engine::graphics::Query_Mesh_Triangles(self,query);}

void Emit_Render_Layers_NH(void* self, void*, const std::uint32_t* source) {
    auto* owner = static_cast<LayerOwner*>(self);
    for (auto& layer : owner->Layers) {
        const auto count = static_cast<std::uint32_t>((reinterpret_cast<std::intptr_t>(layer.Objects.Last) -
            reinterpret_cast<std::intptr_t>(layer.Objects.First)) >> 3);
        if (count == 0 || layer.VertexCount <= 0) continue;
        layer.SourceVertex = source[1]; layer.SourceIndex = source[2];
        void* vertices; void* indices;
        // These recovered cursor helpers are private to leaf_hu. The tiny
        // forwarding entries use exactly the same three-argument signature.
        reimpl::original<std::uint32_t(*)(std::int32_t, void**, std::int32_t*)>(0x14013d710)(layer.VertexCount, &vertices, &layer.VertexStart);
        reimpl::original<std::uint32_t(*)(std::int32_t, void**, std::int32_t*)>(0x14013d690)(layer.IndexCount, &indices, &layer.IndexStart);
        auto* index_out = static_cast<std::uint16_t*>(indices);
        std::uint32_t base = 0;
        for (std::uint32_t i = 0; i != count; ++i)
            Emit_Lit_Geometry_KV(layer.Objects.First[i], &vertices, &index_out, &base);
    }
}
REIMPL_REPLACE(0x140191b10, leaf::Emit_Render_Layers_NH);

void Classify_Terrain_Renderables_NH(void* self, const void* const* view, std::uint32_t* totals) {
    auto* owner = static_cast<TerrainOwner*>(self);
    std::uint32_t count = owner->Renderables->Count;
    std::uint32_t third = 0, first = 0, second = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto* list = owner->Renderables;
        const auto index = static_cast<std::int32_t>(i);
        const auto next_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(list->CursorIndex) + 1);
        if (index == next_index) {
            list->CursorIndex = next_index; list->Cursor = list->Cursor->Next;
        } else if (index != list->CursorIndex) {
            list->Cursor = list->First; list->CursorIndex = 0;
            for (std::int32_t j = 0; j < index; ++j) {
                list->Cursor = list->Cursor->Next; list->CursorIndex = j + 1;
            }
        }
        auto* member = static_cast<std::uint8_t*>(list->Cursor->Member);
        // The list stores the secondary base at +0x10, not the object start.
        auto* object = member ? reinterpret_cast<Renderable*>(member - offsetof(Renderable, Member)) : nullptr;
        if (!object->Removed) {
            Classify_Render_Box_LK(object, view);
            if (object->Classified) {
                Count_Ribbon_Primitives_CT(object, &first, &second, &third);
                totals[0] += second; totals[1] += first; totals[2] += third;
            }
        } else {
            Detach_Terrain_Renderable_MF(owner->Renderables, object); --i; --count;
        }
    }
}
REIMPL_REPLACE(0x140191d90, leaf::Classify_Terrain_Renderables_NH);

void* Construct_Al_Scene_NH(void* self) {
 return engine::graphics::Construct_Scene(self);
}

std::uint32_t Query_Terrain_Patches_NH(void* self, const float* ray, void* hit) {
    auto* patch = static_cast<TerrainPatch*>(self);
    RayBoxResult box;
    box.Flags = 1; box.Fraction = 1.0f; box.Value08 = 0;
    box.Normal = {0, 0, 1}; box.Point = {0, 0, 0};
    if (!Intersect_Ray_Box_BY(ray, patch->Box, &box)) return 0;
    std::uint8_t result = 0;
    for (std::int32_t y = 0; y < 31; ++y)
        for (std::int32_t x = 0; x < 31; ++x)
            result |= static_cast<std::uint8_t>(Ray_Patch_Hit_KP(self, x, y, const_cast<float*>(ray), hit));
    return result;
}
REIMPL_REPLACE(0x1401b7060, leaf::Query_Terrain_Patches_NH);

void Set_Terrain_Camera_Bounds_NH(void* self, const float* first, const float* second) {
    auto* patch = static_cast<TerrainPatch*>(self);
    float matrix[4] = {first[0], 1.0f, second[0], 1.0f}, inverse[4] = {};
    Invert_Matrix2_LQ(matrix, inverse);
    // .rdata 0x14084e09c = 1/64; 0x14084e0a0 = 63/64.
    patch->Right = inverse[1]*0.984375f + inverse[0]*0.015625f;
    patch->Left = inverse[3]*0.984375f + inverse[2]*0.015625f;
    matrix[0] = first[1]; matrix[1] = 1.0f; matrix[2] = second[1]; matrix[3] = 1.0f;
    for (auto& value : inverse) value = 0;
    Invert_Matrix2_LQ(matrix, inverse);
    patch->Top = inverse[1]*0.984375f + inverse[0]*0.015625f;
    patch->Bottom = inverse[3]*0.984375f + inverse[2]*0.015625f;
}
REIMPL_REPLACE(0x1401b73a0, leaf::Set_Terrain_Camera_Bounds_NH);

void Get_Terrain_Patch_Bounds_NH(void* self, float* horizontal, float* vertical) {
    engine::graphics::Terrain_Baked_Texture_Coordinates(self,horizontal,vertical);
}





float Evaluate_Real_SH_NH(std::int32_t degree, std::int32_t order, float theta, float phi) {
    // CRT double sqrt(2) at 0x1407862dc; original always calls it first.
    const double root_two = foundation::Square_Root_Double(2.0);
    float denominator = 3.1415927410125732421875f * 4.0f; // .rdata 0x1408007dc / 0x1408007e0
    float numerator = static_cast<float>(degree)*2.0f + 1.0f;
    const auto* factorial = reimpl::at<float>(0x140a155f0);
    if (order == 0) {
        numerator = numerator * factorial[degree]; denominator = denominator * factorial[degree];
        const float normalization = Sqrt(numerator/denominator);
        const float cosine = Cos(theta);
        return Associated_Legendre_LQ(static_cast<std::uint32_t>(degree), 0, cosine)*normalization;
    }
    const auto sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(degree)+static_cast<std::uint32_t>(order));
    const auto difference = static_cast<std::int32_t>(static_cast<std::uint32_t>(degree)-static_cast<std::uint32_t>(order));
    const bool positive = order > 0;
    numerator = numerator * factorial[positive ? difference : sum];
    denominator = denominator * factorial[positive ? sum : difference];
    if (!positive) order = static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(order));
    const float normalization = Sqrt(numerator/denominator);
    const float cosine = Cos(theta);
    const double legendre = Associated_Legendre_LQ(static_cast<std::uint32_t>(degree), static_cast<std::uint32_t>(order), cosine);
    const float angle = static_cast<float>(order)*phi;
    const float trig = positive ? Cos(angle) : Sin(angle);
    const double scale = static_cast<double>(normalization)*root_two;
    return static_cast<float>((static_cast<double>(trig)*scale)*legendre);
}
REIMPL_REPLACE(0x140236060, leaf::Evaluate_Real_SH_NH);

void Evaluate_SH_Angles_NH(const float* coefficients, float theta, float phi, float* color) {
    const float sin_theta = Needs_Trig(theta) ? Sin(theta) : theta;
    const float cos_phi = Needs_Trig(phi) ? Cos(phi) : 1.0f;
    float direction[3]; direction[0] = cos_phi*sin_theta;
    const float sin_theta_again = Needs_Trig(theta) ? Sin(theta) : theta;
    const float sin_phi = Needs_Trig(phi) ? Sin(phi) : phi;
    direction[1] = sin_phi*sin_theta_again;
    direction[2] = Needs_Trig(theta) ? Cos(theta) : 1.0f;
    Evaluate_SH_Color_KX(coefficients, direction, color);
}
REIMPL_REPLACE(0x140237330, leaf::Evaluate_SH_Angles_NH);

bool Intersect_Triangle_Segment_NH(const void* self, const void* ray, float* point, float* fraction) {
    const auto* segment = static_cast<const SegmentRay*>(ray);
    float barycentric[4]; // rsp+0x20..+0x30, before saved xmm8.
    if (!Intersect_Triangle_Ray_KX(self, &segment->Origin.X, &segment->Direction.X, barycentric)) return false;
    const auto* triangle = static_cast<const Triangle*>(self);
    const auto* a = triangle->Vertices[0]; const auto* b = triangle->Vertices[1]; const auto* c = triangle->Vertices[2];
    const float x = (barycentric[0]*a->X + barycentric[1]*b->X) + barycentric[2]*c->X;
    const float y = (barycentric[0]*a->Y + barycentric[1]*b->Y) + barycentric[2]*c->Y;
    const float z = (barycentric[0]*a->Z + barycentric[1]*b->Z) + barycentric[2]*c->Z;
    float dx = x-segment->Origin.X, dy = y-segment->Origin.Y, dz = z-segment->Origin.Z;
    if (!(segment->LengthSquared > (dx*dx+dy*dy)+dz*dz)) return false;
    if (fraction) {
        dx = x-segment->Origin.X; dy = y-segment->Origin.Y; dz = z-segment->Origin.Z;
        *fraction = Sqrt((dy*dy+dx*dx)+dz*dz)/segment->Length;
    }
    if (point) { point[0] = x; point[1] = y; point[2] = z; }
    return true;
}
REIMPL_REPLACE(0x140237ed0, leaf::Intersect_Triangle_Segment_NH);

void* Construct_Identity_Work_NH(void* self) {
    audio::Construct_Music_Manager(*static_cast<audio::Music_Manager*>(self)); return self;
}
REIMPL_REPLACE(0x1402d1b60, leaf::Construct_Identity_Work_NH);

bool Check_Cached_File_Date_NH(const void* filename) {return leaf::Registry_File_Date_Matches_KZ(engine::ai::Get_Data_Manager(),filename)!=0;}
REIMPL_REPLACE(0x1404748d0, leaf::Check_Cached_File_Date_NH);
}
