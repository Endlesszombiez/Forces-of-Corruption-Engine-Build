#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/render/plane_dispatch.hpp"
#include "game/statics/static_templates.hpp"
#include <new>
#include "game/render/fog_resources.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/callback_queue.hpp"
#include "game/threading/thread_identity.hpp"
#include "leaf_api_acm.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
// alRenderablePlane, RTTI at 0x1408ffb80 / 0x1408ffc18 / 0x1408ffc28.
// Constructors and deleting destructor establish these member offsets.
struct Plane_Vertex_ACM { std::uint32_t Components[6]; };
struct Triple_ACM { float X, Y, Z; };
struct Plane_Vectors_ACM {
    game_stl::Vector<Plane_Vertex_ACM> Vertices;
    game_stl::Vector<Triple_ACM> Triples;
};
static_assert(sizeof(Plane_Vertex_ACM) == 0x18 && offsetof(Plane_Vertex_ACM, Components) == 0);
static_assert(sizeof(Triple_ACM) == 0xc);
static_assert(offsetof(Triple_ACM, X) == 0 && offsetof(Triple_ACM, Y) == 4 && offsetof(Triple_ACM, Z) == 8);
static_assert(offsetof(Plane_Vectors_ACM, Vertices) == 0 && offsetof(Plane_Vectors_ACM, Triples) == 0x18);
struct Renderable_Plane_ACM {
    void* Vtable;
    std::uint8_t Unknown08[8];
    void* LinksVtable;
    std::uint8_t Unknown18[8];
    void* CullVtable;
    std::uint8_t Unknown28[0xa0];
    std::uint32_t Transform[12];
    std::uint32_t Color[4];
    void* Texture;
    void* Effect;
    Plane_Vectors_ACM Geometry;
};
static_assert(offsetof(Renderable_Plane_ACM, Vtable) == 0);
static_assert(offsetof(Renderable_Plane_ACM, LinksVtable) == 0x10);
static_assert(offsetof(Renderable_Plane_ACM, CullVtable) == 0x20);
static_assert(offsetof(Renderable_Plane_ACM, Transform) == 0xc8);
static_assert(offsetof(Renderable_Plane_ACM, Color) == 0xf8);
static_assert(offsetof(Renderable_Plane_ACM, Texture) == 0x108);
static_assert(offsetof(Renderable_Plane_ACM, Effect) == 0x110);
static_assert(offsetof(Renderable_Plane_ACM, Geometry) == 0x118 && sizeof(Renderable_Plane_ACM) == 0x148);

// Original name unknown: the assignment at 1407b3a30 copies a resource,
// its name and scalar settings, and two float4s without touching the gap.
struct Cable_Description_ACM {
    void* Resource;
    game_stl::String Name;
    std::uint32_t Setting28, Setting2c;
    std::uint8_t Unknown30[0xb4];
    std::uint32_t SettingsE4[3];
    std::uint8_t UnknownF0[0x30];
    std::uint32_t Vector120[4], Vector130[4];
    std::uint32_t Setting140, Setting144;
};
static_assert(offsetof(Cable_Description_ACM, Resource) == 0 && offsetof(Cable_Description_ACM, Name) == 8);
static_assert(offsetof(Cable_Description_ACM, Setting28) == 0x28 && offsetof(Cable_Description_ACM, Setting2c) == 0x2c);
static_assert(offsetof(Cable_Description_ACM, SettingsE4) == 0xe4);
static_assert(offsetof(Cable_Description_ACM, Vector120) == 0x120 && offsetof(Cable_Description_ACM, Vector130) == 0x130);
static_assert(offsetof(Cable_Description_ACM, Setting140) == 0x140 && offsetof(Cable_Description_ACM, Setting144) == 0x144);

// al3DCable (vtable 1408fce48, bounds slot 10). Save at 1407b0590
// establishes the point, constraint, collision-body and serialized fields.
struct Cable_Point_ACM {
    Triple_ACM Position, PreviousPosition, Acceleration;
    std::uint8_t Fixed;
    std::uint8_t Unknown25[3];
    std::uint32_t Id;
};
static_assert(offsetof(Cable_Point_ACM, Position) == 0 && offsetof(Cable_Point_ACM, PreviousPosition) == 0xc);
static_assert(offsetof(Cable_Point_ACM, Acceleration) == 0x18 && offsetof(Cable_Point_ACM, Fixed) == 0x24);
static_assert(offsetof(Cable_Point_ACM, Id) == 0x28);
struct Cable_Constraint_ACM {
    void* Vtable;
    Cable_Point_ACM* First;
    Cable_Point_ACM* Second;
    std::uint32_t RestLength;
};
static_assert(offsetof(Cable_Constraint_ACM, First) == 8 && offsetof(Cable_Constraint_ACM, Second) == 0x10);
static_assert(offsetof(Cable_Constraint_ACM, RestLength) == 0x18);
struct Cable_Collision_Body_ACM {
    void** Vtable;
    std::uint8_t Unknown08[0x68];
    std::uint32_t Kind;
};
static_assert(offsetof(Cable_Collision_Body_ACM, Vtable) == 0 && offsetof(Cable_Collision_Body_ACM, Kind) == 0x70);
struct Cable_Bounds_ACM { Triple_ACM Center, Extent; };
static_assert(offsetof(Cable_Bounds_ACM, Center) == 0 && offsetof(Cable_Bounds_ACM, Extent) == 0xc);
static_assert(sizeof(Cable_Bounds_ACM) == 0x18);
struct Cable_ACM {
    std::uint8_t Unknown00[0xc8];
    std::uint32_t SettingsC8[3];
    std::uint32_t SettingD4;
    game_stl::Vector<Cable_Point_ACM*> Points;
    game_stl::Vector<Cable_Constraint_ACM*> Constraints;
    game_stl::Vector<Cable_Collision_Body_ACM*> CollisionBodies;
    std::uint8_t Unknown120[8];
    game_stl::String Name;
    std::uint32_t Setting148;
    std::uint8_t Unknown14C[4];
    std::uint32_t Setting150;
    std::uint8_t Unknown154[0x110];
    std::uint32_t Setting264;
    std::uint8_t Unknown268[8];
    Cable_Bounds_ACM Bounds;
    std::uint8_t Enabled;
    std::uint8_t Unknown289[3];
    std::uint32_t Setting28C;
};
static_assert(offsetof(Cable_ACM, SettingsC8) == 0xc8 && offsetof(Cable_ACM, SettingD4) == 0xd4);
static_assert(offsetof(Cable_ACM, Points) == 0xd8 && offsetof(Cable_ACM, Constraints) == 0xf0);
static_assert(offsetof(Cable_ACM, CollisionBodies) == 0x108 && offsetof(Cable_ACM, Name) == 0x128);
static_assert(offsetof(Cable_ACM, Setting148) == 0x148 && offsetof(Cable_ACM, Setting150) == 0x150);
static_assert(offsetof(Cable_ACM, Setting264) == 0x264 && offsetof(Cable_ACM, Bounds) == 0x270);
static_assert(offsetof(Cable_ACM, Enabled) == 0x288 && offsetof(Cable_ACM, Setting28C) == 0x28c);

struct Affine_Matrix_ACM { float Values[12]; };
static_assert(sizeof(Affine_Matrix_ACM) == 0x30 && offsetof(Affine_Matrix_ACM, Values) == 0);
// alCamera, relative to the subobject passed to 140140100/1401417c0.
// Its constructor reaches the tail byte at 304; the grid's next field is 308.
struct Fog_Camera_ACM {
    Affine_Matrix_ACM Transform;
    float Near, Far;
    std::uint8_t Unknown38[4];
    float FarOverride;
    std::uint8_t Unknown40[4];
    std::int32_t Orthographic;
    float Fov, Aspect, Left, Right, Bottom, Top;
    std::uint8_t Unknown60[0x24];
    Affine_Matrix_ACM InverseTransform;
    std::uint8_t UnknownB4[0x254];
};
static_assert(offsetof(Fog_Camera_ACM, Transform) == 0);
static_assert(offsetof(Fog_Camera_ACM, Near) == 0x30 && offsetof(Fog_Camera_ACM, Far) == 0x34);
static_assert(offsetof(Fog_Camera_ACM, FarOverride) == 0x3c && offsetof(Fog_Camera_ACM, Orthographic) == 0x44);
static_assert(offsetof(Fog_Camera_ACM, Fov) == 0x48 && offsetof(Fog_Camera_ACM, Aspect) == 0x4c);
static_assert(offsetof(Fog_Camera_ACM, Left) == 0x50 && offsetof(Fog_Camera_ACM, Right) == 0x54);
static_assert(offsetof(Fog_Camera_ACM, Bottom) == 0x58 && offsetof(Fog_Camera_ACM, Top) == 0x5c);
static_assert(offsetof(Fog_Camera_ACM, InverseTransform) == 0x84 && sizeof(Fog_Camera_ACM) == 0x308);
// Original name unknown: space fog-of-war grid, allocation 1390 in 14035eb40.
struct Fog_Grid_ACM {
    std::uint32_t Dimensions[2];
    float Scale, Falloff;
    std::uint32_t Mode;
    std::uint8_t Enabled;
    std::uint8_t Unknown15[3];
    Affine_Matrix_ACM WorldToGrid;
    Fog_Camera_ACM Camera;
    Renderable_Plane_ACM* Plane;
    std::int64_t Stamp;
    void* Texture;
    void* WhiteTexture;
    void* Effect;
    void* Cells;
    void* CachedTexture0;
    void* CachedTexture1;
    std::uint32_t DarkTable[256], LightTable[256], OverlayTable[256], RedTable[256];
};
static_assert(offsetof(Fog_Grid_ACM, Dimensions) == 0);
static_assert(offsetof(Fog_Grid_ACM, Scale) == 8 && offsetof(Fog_Grid_ACM, Falloff) == 0xc);
static_assert(offsetof(Fog_Grid_ACM, Mode) == 0x10 && offsetof(Fog_Grid_ACM, Enabled) == 0x14);
static_assert(offsetof(Fog_Grid_ACM, WorldToGrid) == 0x18 && offsetof(Fog_Grid_ACM, Camera) == 0x48);
static_assert(offsetof(Fog_Grid_ACM, Plane) == 0x350 && offsetof(Fog_Grid_ACM, Stamp) == 0x358);
static_assert(offsetof(Fog_Grid_ACM, Texture) == 0x360 && offsetof(Fog_Grid_ACM, WhiteTexture) == 0x368);
static_assert(offsetof(Fog_Grid_ACM, Effect) == 0x370 && offsetof(Fog_Grid_ACM, Cells) == 0x378);
static_assert(offsetof(Fog_Grid_ACM, CachedTexture0) == 0x380 && offsetof(Fog_Grid_ACM, CachedTexture1) == 0x388);
static_assert(offsetof(Fog_Grid_ACM, DarkTable) == 0x390 && offsetof(Fog_Grid_ACM, LightTable) == 0x790);
static_assert(offsetof(Fog_Grid_ACM, OverlayTable) == 0xb90 && offsetof(Fog_Grid_ACM, RedTable) == 0xf90);
static_assert(sizeof(Fog_Grid_ACM) == 0x1390);

void Identity_Affine_ACM(Affine_Matrix_ACM& matrix) {
    for (unsigned i = 0; i != 12; ++i) matrix.Values[i] = (i == 0 || i == 5 || i == 10) ? 1.0f : 0.0f;
}

void Reserve_Plane_Triples_ACM(Plane_Vectors_ACM* vectors,std::uint64_t capacity) {
    auto& v=vectors->Triples;
    const auto count=v.size();
    if(capacity>UINT64_MAX/sizeof(Triple_ACM))throw std::bad_array_new_length();
    auto* storage=static_cast<Triple_ACM*>(game_stl::Allocate_Bytes(capacity*sizeof(Triple_ACM)));
    auto* destination=storage;
    for(auto* source=v.First;source!=v.Last;++source,++destination)std::memcpy(destination,source,sizeof(Triple_ACM));
    statics::Change_Vector_Array<12>(reinterpret_cast<std::uint8_t**>(&v),reinterpret_cast<std::uint8_t*>(storage),count,capacity);
}

void Set_Plane_Vtables_ACM(Renderable_Plane_ACM* plane) {
    engine::graphics::Install_Plane_Tables(plane);
}

// RefCountClass's slot 0 (1401f92b0) and slot 1 (1401f92c0)
// read RCX only and return the count in EAX. The resource classes retain
// those slots; callers here discard the result. Keep dispatch virtual.
void Add_Reference_ACM(void* object) {
    using Function = std::uint32_t (*)(void*);
    (*static_cast<Function**>(object))[0](object);
}
void Release_Reference_ACM(void* object) {
    using Function = std::uint32_t (*)(void*);
    (*static_cast<Function**>(object))[1](object);
}

void Copy_Plane_Fields_ACM(Renderable_Plane_ACM* destination, const Renderable_Plane_ACM* source) {
    Set_Plane_Vtables_ACM(destination);
    const auto first = source->Transform[0];
    void* texture = source->Texture;
    destination->Transform[0] = first;
    for (unsigned i = 1; i != 12; ++i) destination->Transform[i] = source->Transform[i];
    for (unsigned i = 0; i != 4; ++i) destination->Color[i] = source->Color[i];
    destination->Texture = texture;
    if (texture) Add_Reference_ACM(texture);
    destination->Effect = nullptr;
    leaf::Construct_Plane_Vectors_ACM(&destination->Geometry);
}
}

namespace leaf {
void* Delete_Renderable_Plane_ACM(void* self, std::uint32_t flags) {
    auto* plane = static_cast<Renderable_Plane_ACM*>(self);
    Set_Plane_Vtables_ACM(plane);
    // RefCountClass slot 1, call sites 1407df458/1407df4a9/1407df4bb.
    if (plane->Texture) {
        Release_Reference_ACM(plane->Texture);
        plane->Texture = nullptr;
    }
    leaf::Resize_Plane_Vertices_ADE(&plane->Geometry.Vertices, 0);
    Resize_Uninitialized_Triples_SV(&plane->Geometry.Triples, 0);
    foundation::Tidy_Trivial_Vector12(&plane->Geometry.Triples);
    statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(&plane->Geometry.Vertices));
    if (plane->Effect) Release_Reference_ACM(plane->Effect);
    if (plane->Texture) Release_Reference_ACM(plane->Texture);
    Destroy_Al_Renderable_LK(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x148);
    return self;
}
REIMPL_REPLACE(0x1407df410, leaf::Delete_Renderable_Plane_ACM);

void* Delete_Renderable_Plane_Cull_ACM(void* self, std::uint32_t flags) {
    return Delete_Renderable_Plane_ACM(static_cast<std::uint8_t*>(self) - 0x20, flags);
}
REIMPL_REPLACE(0x1407df400, leaf::Delete_Renderable_Plane_Cull_ACM);
void* Delete_Renderable_Plane_Links_ACM(void* self, std::uint32_t flags) {
    return Delete_Renderable_Plane_ACM(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x1407df3f4, leaf::Delete_Renderable_Plane_Links_ACM);

void Reserve_Plane_Vertices_ACM(void* self, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<Plane_Vertex_ACM>*>(self);
    const auto count = vector->size();
    if (capacity > UINT64_MAX / sizeof(Plane_Vertex_ACM)) throw std::bad_array_new_length();
    auto* storage = static_cast<Plane_Vertex_ACM*>(game_stl::Allocate_Bytes(capacity * sizeof(Plane_Vertex_ACM)));
    auto* destination = storage;
    const auto* end = vector->Last;
    for (auto* source = vector->First; source != end; ++source, ++destination) {
        for (unsigned component = 0; component != 6; ++component)
            destination->Components[component] = source->Components[component];
    }
    // Rule 15: the tail callee is void, with no deliberate return value.
    statics::Change_Vector_Array<0x18>(static_cast<std::uint8_t**>(self),reinterpret_cast<std::uint8_t*>(storage),count,capacity);
}
REIMPL_REPLACE(0x1407dffe0, leaf::Reserve_Plane_Vertices_ACM);

void* Construct_Plane_Vectors_ACM(void* self) {
    auto* vectors = static_cast<Plane_Vectors_ACM*>(self);
    vectors->Vertices.First = nullptr; vectors->Vertices.Last = nullptr; vectors->Vertices.End = nullptr;
    vectors->Triples.First = nullptr; vectors->Triples.Last = nullptr; vectors->Triples.End = nullptr;
    try {
        Reserve_Plane_Vertices_ACM(&vectors->Vertices, 0x20);
        if (vectors->Triples.capacity() < 0x20) Reserve_Plane_Triples_ACM(vectors, 0x20);
    } catch(...) {
        foundation::Tidy_Trivial_Vector12(&vectors->Triples);
        statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(&vectors->Vertices));
        throw;
    }
    return self;
}
REIMPL_REPLACE(0x1407df380, leaf::Construct_Plane_Vectors_ACM);

void* Construct_Renderable_Plane_ACM(void* self) {
    auto* plane = static_cast<Renderable_Plane_ACM*>(self);
    Construct_Al_Renderable_LK(self);
    Set_Plane_Vtables_ACM(plane);
    plane->Transform[2] = 0; plane->Transform[3] = 0; plane->Transform[4] = 0;
    plane->Transform[7] = 0; plane->Transform[8] = 0; plane->Transform[9] = 0;
    plane->Transform[0] = 0x3f800000; plane->Transform[1] = 0;
    plane->Transform[5] = 0x3f800000; plane->Transform[6] = 0;
    plane->Transform[10] = 0x3f800000; plane->Transform[11] = 0;
    plane->Color[0] = 0; plane->Color[1] = 0;
    plane->Color[2] = 0x3f800000; plane->Color[3] = 0;
    plane->Texture = nullptr; plane->Effect = nullptr;
    try {Construct_Plane_Vectors_ACM(&plane->Geometry);}
    catch(...) {Destroy_Al_Renderable_LK(self);throw;}
    return self;
}
REIMPL_REPLACE(0x1407ddfc0, leaf::Construct_Renderable_Plane_ACM);

void Assign_Cable_Description_ACM(void* self, const void* source) {
    auto* destination = static_cast<Cable_Description_ACM*>(self);
    const auto* description = static_cast<const Cable_Description_ACM*>(source);
    if (destination->Resource != description->Resource) {
        if (destination->Resource) Release_Reference_ACM(destination->Resource);
        destination->Resource = description->Resource;
        if (destination->Resource) Add_Reference_ACM(destination->Resource);
    }
    // Resource refcount slots 1 and 0, call sites 1407b3a56/1407b3a67.
    if (&destination->Name != &description->Name)
        Assign_String_TA(&destination->Name, description->Name.c_str(), description->Name.Size);
    destination->Setting28 = description->Setting28;
    destination->Setting2c = description->Setting2c;
    for (unsigned i = 0; i != 3; ++i) destination->SettingsE4[i] = description->SettingsE4[i];
    std::memmove(destination->Vector120, description->Vector120, 0x10);
    std::memmove(destination->Vector130, description->Vector130, 0x10);
    destination->Setting140 = description->Setting140;
    destination->Setting144 = description->Setting144;
    // Rule 15: EAX is the last copied field, not a deliberate result.
}
REIMPL_REPLACE(0x1407b3a30, leaf::Assign_Cable_Description_ACM);

void* Copy_Construct_Renderable_Plane_ACM(void* self, const void* source) {
    Construct_Al_Renderable_LK(self);
    // RefCountClass slot 0 at 1407de17b, texture RCX only.
    Copy_Plane_Fields_ACM(static_cast<Renderable_Plane_ACM*>(self), static_cast<const Renderable_Plane_ACM*>(source));
    return self;
}
REIMPL_REPLACE(0x1407de070, leaf::Copy_Construct_Renderable_Plane_ACM);

void* Clone_Renderable_Plane_ACM(void* self) {
    auto* plane = static_cast<Renderable_Plane_ACM*>(game_stl::Game_New(0x148));
    if (!plane) return nullptr;
    Construct_Al_Renderable_LK(plane);
    // RefCountClass slot 0 at 1407de3a1, texture RCX only.
    Copy_Plane_Fields_ACM(plane, static_cast<const Renderable_Plane_ACM*>(self));
    return plane;
}
REIMPL_REPLACE(0x1407de280, leaf::Clone_Renderable_Plane_ACM);

void Grow_Plane_Vertices_ACM(void* self, std::uint64_t count) {
    constexpr std::uint64_t maximum = 0xaaaaaaaaaaaaaaa;
    if (count > maximum) {
        leaf::Throw_Container_Length_RX();
        __assume(0);
    }
    auto* vector = static_cast<game_stl::Vector<Plane_Vertex_ACM>*>(self);
    const auto old_count = vector->size();
    const auto old_capacity = vector->capacity();
    auto capacity = maximum;
    if (old_capacity <= maximum - old_capacity / 2) {
        capacity = old_capacity + old_capacity / 2;
        if (capacity < count) capacity = count;
    }
    if (capacity > UINT64_MAX / sizeof(Plane_Vertex_ACM)) throw std::bad_array_new_length();
    auto* storage = static_cast<Plane_Vertex_ACM*>(game_stl::Allocate_Bytes(capacity * sizeof(Plane_Vertex_ACM)));
    auto* destination = storage + old_count;
    for (std::uint64_t remaining = count - old_count; remaining != 0; --remaining, ++destination)
        for (auto& component : destination->Components) component = 0;
    destination = storage;
    const auto* end = vector->Last;
    for (auto* source = vector->First; source != end; ++source, ++destination)
        for (unsigned i = 0; i != 6; ++i) destination->Components[i] = source->Components[i];
    // Rule 15: void tail helper.
    statics::Change_Vector_Array<0x18>(static_cast<std::uint8_t**>(self),reinterpret_cast<std::uint8_t*>(storage),count,capacity);
}
REIMPL_REPLACE(0x1407df1f0, leaf::Grow_Plane_Vertices_ACM);

void Compute_Cable_Bounds_ACM(void* self, void* output) {
    auto* cable = static_cast<Cable_ACM*>(self);
    auto* bounds = static_cast<Cable_Bounds_ACM*>(output);
    auto** points = cable->Points.First;
    const auto count = static_cast<std::int32_t>(cable->Points.size());
    if (count <= 0) {
        bounds->Center = {0.0f, 0.0f, 0.0f};
        bounds->Extent = {0.1f, 0.1f, 0.1f}; // 1408007b4 and immediate 3dcccccd
        cable->Bounds.Center.X = 0.0f;
    } else {
        float x = 0.0f, y = 0.0f, z = 0.0f;
        const auto groups_end = count & ~3;
        std::int32_t i = 0;
        for (; i < groups_end; i += 4) {
            // The first X addition in an unrolled group has reversed operands.
            x = points[i]->Position.X + x;
            y = y + points[i]->Position.Y; z = z + points[i]->Position.Z;
            for (std::int32_t j = 1; j != 4; ++j) {
                x = x + points[i + j]->Position.X;
                y = y + points[i + j]->Position.Y;
                z = z + points[i + j]->Position.Z;
            }
        }
        for (; i < count; ++i) {
            x = x + points[i]->Position.X;
            y = y + points[i]->Position.Y;
            z = z + points[i]->Position.Z;
        }
        const float reciprocal = 1.0f / static_cast<float>(count); // 1407ffaf8
        x = x * reciprocal; y = y * reciprocal; z = z * reciprocal;
        float maximum_squared = 0.0f;
        for (i = 0; i < count; ++i) {
            const auto* point = points[i];
            const float dx = x - point->Position.X;
            const float dy = y - point->Position.Y;
            const float dz = z - point->Position.Z;
            const float squared = (dy * dy + dx * dx) + dz * dz;
            // MAXSS(new distance, old maximum): unordered/equal picks the old maximum.
            maximum_squared = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(squared), _mm_set_ss(maximum_squared)));
        }
        float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(maximum_squared)));
        // UCOMISS/JNE takes the 0.1 path for unordered as well as zero.
        if (_mm_ucomieq_ss(_mm_set_ss(radius), _mm_setzero_ps())) radius = 0.1f;
        bounds->Center.X = x; bounds->Center.Y = y; bounds->Center.Z = z;
        bounds->Extent.X = radius; bounds->Extent.Y = radius; bounds->Extent.Z = radius;
        cable->Bounds.Center.X = x;
    }
    // Re-read the output between stores, as in the original (it may alias self).
    cable->Bounds.Center.Y = bounds->Center.Y;
    cable->Bounds.Center.Z = bounds->Center.Z;
    cable->Bounds.Extent.X = bounds->Extent.X;
    cable->Bounds.Extent.Y = bounds->Extent.Y;
    cable->Bounds.Extent.Z = bounds->Extent.Z;
    // Rule 15: the final EAX is only the copied extent's bits.
}
REIMPL_REPLACE(0x1407b1e00, leaf::Compute_Cable_Bounds_ACM);

void Build_Color_Blend_Table_ACM(const std::uint32_t* first, const std::uint32_t* second, std::uint32_t* output) {
    for (std::uint32_t weight = 0; weight != 256; ++weight) {
        // Each unrolled original element reloads BOTH inputs before its store,
        // allowing the table to overlap either source color.
        const auto a = *first;
        const auto b = *second;
        const auto inverse = 255 - weight;
        std::uint32_t packed = 0;
        for (unsigned shift = 0; shift != 32; shift += 8) {
            const auto component = (((a >> shift) & 255) * weight + ((b >> shift) & 255) * inverse) >> 8;
            packed |= component << shift;
        }
        output[weight] = packed;
    }
    // Rule 15: the last packed color/loop registers are residual values.
}
REIMPL_REPLACE(0x1407db510, leaf::Build_Color_Blend_Table_ACM);

void* Construct_Fog_Grid_ACM(void* self) {
    auto* grid = static_cast<Fog_Grid_ACM*>(self);
    grid->Scale = 1000.0f;
    grid->Dimensions[0] = 0; grid->Dimensions[1] = 0;
    grid->Falloff = 1000.0f; grid->Mode = 0; grid->Enabled = 1;
    Identity_Affine_ACM(grid->WorldToGrid);
    Construct_Float_Defaults_KJ(&grid->Camera);
    grid->Plane = nullptr; grid->Stamp = -1;
    grid->Texture = nullptr; grid->WhiteTexture = nullptr; grid->Effect = nullptr;
    grid->Cells = nullptr; grid->CachedTexture0 = nullptr; grid->CachedTexture1 = nullptr;
    auto* alpha = engine::graphics::fog::Alpha_Table();
    for (std::int32_t i = 0; i <= 0xee; ++i) {
        float amount = static_cast<float>(i) * 0.0625f; // 14081b968
        if (!(amount >= 0.0f)) amount = 0.0f;
        else amount = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(amount), _mm_set_ss(1.0f))); // 1407ffaf8
        alpha[i] = static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(amount * 255.0f))); // 1408054e8
    }
    for (std::int32_t i = 0xef, multiplier = 2; i <= 0xff; ++i, ++multiplier) {
        const float value = static_cast<float>(multiplier) * 14.16666698455810546875f; // 1408ff0ac
        alpha[i] = static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(value)));
    }
    void* effect = leaf::Create_Named_Effect_Instance(engine::graphics::fog::Effect_Name); // SpaceFogOfWar
    // alD3dEffectInstance/RefCountClass slots 1 and 0 at
    // 1407da666/1407da67b. Only RCX is an argument; RDX holds the vtable.
    if (grid->Effect != effect) {
        if (grid->Effect) Release_Reference_ACM(grid->Effect);
        grid->Effect = effect;
        if (effect) Add_Reference_ACM(effect);
    }
    void* white = Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),
                                     engine::graphics::fog::White_Texture_Name(), 1, 1, 0);
    // alD3dTexture/RefCountClass slots 1 and 0, 1407da6b3/1407da6c8.
    if (grid->WhiteTexture != white) {
        if (grid->WhiteTexture) Release_Reference_ACM(grid->WhiteTexture);
        grid->WhiteTexture = white;
        if (white) Add_Reference_ACM(white);
    }
    auto* allocated = game_stl::Game_New(0x148);
    Renderable_Plane_ACM* plane;
    try {plane=allocated ? static_cast<Renderable_Plane_ACM*>(Construct_Renderable_Plane_ACM(allocated)) : nullptr;}
    catch(...) {game_stl::Game_Delete(allocated,0x148);throw;}
    // alRenderablePlane/RefCountClass slots 1 and 0, 1407da6fd/1407da712.
    if (grid->Plane != plane) {
        if (grid->Plane) Release_Reference_ACM(grid->Plane);
        grid->Plane = plane;
        if (plane) Add_Reference_ACM(plane);
    }
    // The original also dereferences null when allocation failed.
    plane = grid->Plane;
    plane->Color[0] = 0; plane->Color[1] = 0;
    plane->Color[2] = 0x3f800000; plane->Color[3] = 0;
    plane = grid->Plane;
    effect = grid->Effect;
    // alD3dEffectInstance/RefCountClass slots 1 and 0, 1407da74f/1407da764.
    if (plane->Effect != effect) {
        if (plane->Effect) Release_Reference_ACM(plane->Effect);
        plane->Effect = effect;
        if (effect) Add_Reference_ACM(effect);
    }
    grid->Falloff = 1000.0f;
    grid->Dimensions[0] = 0; grid->Dimensions[1] = 0;
    const float falloff = grid->Falloff;
    grid->Scale = 1000.0f;
    grid->Falloff = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(falloff), _mm_setzero_ps()));
    Identity_Affine_ACM(grid->WorldToGrid);
    auto& matrix = grid->WorldToGrid.Values;
    // MULSS and ADDSS in the same order as 1407da7c5..1407da833;
    // the negative-zero entries are intentional (1408007f8 / 14087b48c).
    matrix[7] = matrix[5] * 1000.0f + matrix[7];
    matrix[11] = matrix[9] * 1000.0f + matrix[11];
    matrix[0] = 1000.0f;
    matrix[1] = matrix[1] * -1000.0f;
    matrix[4] = matrix[4] * 1000.0f;
    matrix[5] = matrix[5] * -1000.0f;
    matrix[8] = matrix[8] * 1000.0f;
    matrix[9] = matrix[9] * -1000.0f;
    Affine_Matrix_ACM inverse;
    Invert_Affine_Matrix_RC(&grid->WorldToGrid, &inverse);
    std::memcpy(&grid->WorldToGrid, &inverse, sizeof inverse);
    Set_Transform_C8_12(grid->Plane, reinterpret_cast<const std::uint32_t*>(&grid->WorldToGrid));
    Identity_Affine_ACM(grid->Camera.Transform);
    grid->Camera.Transform.Values[11] = 1.0f; // grid+74 is the matrix's last component, not Near.
    Invert_Affine_Matrix_RC(&grid->Camera.Transform, &grid->Camera.InverseTransform);
    Update_Camera_Frusta_QP(&grid->Camera);
    grid->Camera.Orthographic = 1;
    grid->Camera.Left = -1.0f; grid->Camera.Right = 1.0f;
    grid->Camera.Bottom = -1.0f; grid->Camera.Top = 1.0f;
    Dispatch_Box_Layout_By_Mode(&grid->Camera);
    Update_Camera_Frusta_QP(&grid->Camera);
    grid->Camera.Near = 0.5f; grid->Camera.Far = 1.5f;
    Dispatch_Box_Layout_By_Mode(&grid->Camera);
    Update_Camera_Frusta_QP(&grid->Camera);
    std::uint32_t first = 0xffffffff, second = 0xd0ffffff;
    Build_Color_Blend_Table_ACM(&first, &second, grid->LightTable);
    first = 0xff000000; second = 0xff002040;
    Build_Color_Blend_Table_ACM(&first, &second, grid->DarkTable);
    first = 0xffffffff; second = 0xd0ffffff;
    Build_Color_Blend_Table_ACM(&first, &second, grid->OverlayTable);
    first = 0xff000000; second = 0xff600000;
    Build_Color_Blend_Table_ACM(&first, &second, grid->RedTable);
    // IAT 1407fd358 verified as GetCurrentThreadId.
    const auto thread = (*reimpl::at<std::uint32_t (*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if (thread == *engine::threading::Main_Id_Field<std::uint32_t>()) {
        Refresh_Fog_Cached_Handles_Entry(self);
    } else {
        // 1407da500 is the original refresh callback thunk, not a raw VA pointer.
        engine::graphics::Enqueue_Before(
            reinterpret_cast<engine::graphics::Render_Callback>(reimpl::at<void>(0x1407da500)), self);
    }
    return self;
}
REIMPL_REPLACE(0x1407da510, leaf::Construct_Fog_Grid_ACM);

std::uint32_t Save_Cable_ACM(void* self, void* writer_pointer) {
    if (!writer_pointer) return 0;
    auto* cable = static_cast<Cable_ACM*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(writer_pointer);
    const auto setting148 = cable->Setting148;
    const auto setting264 = cable->Setting264;
    const auto setting150 = cable->Setting150;
    const auto length = cable->Name.Size;
    const char* source = cable->Name.c_str();
    game_stl::String name;
    if (length < 16) {
        std::memcpy(name.Buffer, source, 16);
        name.Capacity = 15;
    } else {
        auto capacity = length | 15;
        if (capacity > 0x7fffffffffffffff) capacity = 0x7fffffffffffffff;
        name.Pointer = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
        std::memmove(name.Pointer, source, length + 1);
        name.Capacity = capacity;
    }
    name.Size = length;
    // Every operation runs even after failure: the original ANDs all ALs.
    std::uint8_t success = static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
    const auto begin_chunk = [&](std::uint32_t id) { success &= static_cast<std::uint8_t>(writer->Begin_Chunk(id)); };
    const auto end_chunk = [&] { success &= static_cast<std::uint8_t>(writer->End_Chunk()); };
    const auto begin_micro = [&](std::uint8_t id) { success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id)); };
    const auto end_micro = [&] { success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk()); };
    const auto write = [&](const void* data, std::int32_t bytes) {
        success &= static_cast<std::uint8_t>(writer->Write(data, bytes, nullptr));
    };
    const auto micro = [&](std::uint8_t id, const void* data, std::int32_t bytes) {
        begin_micro(id); write(data, bytes); end_micro();
    };
    begin_micro(0);
    write(&cable->SettingsC8[0], 4);
    write(&cable->SettingsC8[1], 4);
    write(&cable->SettingsC8[2], 4);
    end_micro();
    micro(1, &cable->SettingD4, 4);
    micro(2, &cable->Enabled, 1);
    micro(3, &cable->Setting28C, 4);
    micro(4, &setting264, 4);
    micro(5, &setting148, 4);
    micro(7, &setting150, 4);
    begin_micro(6);
    success &= static_cast<std::uint8_t>(writer->Write_String(name.c_str(), nullptr));
    end_micro();
    end_chunk();
    begin_chunk(1);
    if (cable->Points.size() != 0) {
        std::uint32_t index = 0;
        do {
            const auto* point = cable->Points.First[index];
            begin_chunk(0);
            micro(1, &point->Id, 4);
            micro(2, &point->Position, 0xc);
            micro(3, &point->PreviousPosition, 0xc);
            micro(5, &point->Acceleration, 0xc);
            micro(4, &point->Fixed, 1);
            end_chunk();
            ++index;
        } while (static_cast<std::uint64_t>(index) < cable->Points.size());
    }
    end_chunk();
    begin_chunk(2);
    if (cable->Constraints.size() != 0) {
        std::uint32_t index = 0;
        do {
            const auto* constraint = cable->Constraints.First[index];
            begin_chunk(0);
            begin_micro(1); write(&constraint->First->Id, 4); end_micro();
            begin_micro(2); write(&constraint->Second->Id, 4); end_micro();
            micro(3, &constraint->RestLength, 4);
            end_chunk();
            ++index;
        } while (static_cast<std::uint64_t>(index) < cable->Constraints.size());
    }
    end_chunk();
    if (cable->CollisionBodies.size() != 0) {
        std::uint32_t index = 0;
        do {
            const auto kind = cable->CollisionBodies.First[index]->Kind;
            begin_chunk(3);
            begin_chunk(0);
            micro(2, &kind, 4);
            end_chunk();
            begin_chunk(1);
            auto* body = cable->CollisionBodies.First[index];
            // Signature from call site 1407b0bed: RCX is the body, RDX is
            // the writer, no defined R8/R9 or XMM arguments after Begin_Chunk.
            // Slot 4's return is ignored and does NOT participate in success.
            using Save_Body = void (*)(void*, void*);
            reinterpret_cast<Save_Body>(body->Vtable[4])(body, writer_pointer);
            end_chunk();
            end_chunk();
            ++index;
        } while (static_cast<std::uint64_t>(index) < cable->CollisionBodies.size());
    }
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    // The successful path explicitly MOVZXes the accumulated byte into EAX.
    return success;
}
REIMPL_REPLACE(0x1407b0590, leaf::Save_Cable_ACM);
}
