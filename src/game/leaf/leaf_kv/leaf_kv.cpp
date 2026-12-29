#include "game/render/particle_slots.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_decal.hpp"
#include "game/render/texture_transform.hpp"
#include "game/anim/skeleton.hpp"
#include "game/render/task_sort.hpp"
#include "game/render/render_statistics.hpp"
#include "leaf_api_kv.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/io/file_class.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <utility>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);
void Set_Slot_Object_Flags(std::int32_t slot, void* object, std::uint8_t first, std::uint8_t second);
namespace leaf { bool Save_Chunk_900(void* owner, void* writer); }

namespace {
// Original type names unknown. Layouts follow the named buffers and scalar accesses
// in the assigned instructions; no compiled vtables are substituted.
#define KV_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Asset_KV {
    std::uint8_t Pad00[0xd8];
    char Basename[0xfe];
    char Model_Path[0x106];
    std::int32_t Id;
};
KV_FIELD(Asset_KV, Basename, 0xd8);
KV_FIELD(Asset_KV, Model_Path, 0x1d6);
KV_FIELD(Asset_KV, Id, 0x2dc);
struct Asset_Manager_KV {
    std::uint8_t Pad00[0x40];
    Asset_KV** Assets;
    std::int32_t Count;
};
KV_FIELD(Asset_Manager_KV, Assets, 0x40);
KV_FIELD(Asset_Manager_KV, Count, 0x48);

struct Hash_Node_KV { Hash_Node_KV* Next; Hash_Node_KV* Prev; game_stl::String Key; };
KV_FIELD(Hash_Node_KV, Next, 0);
KV_FIELD(Hash_Node_KV, Prev, 8);
KV_FIELD(Hash_Node_KV, Key, 0x10);
struct String_Hash_KV {
    float Load_Factor;
    std::uint32_t Pad04;
    Hash_Node_KV* Head;
    std::uint64_t Size;
    game_stl::Vector<Hash_Node_KV*> Buckets;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
KV_FIELD(String_Hash_KV, Head, 8);
KV_FIELD(String_Hash_KV, Buckets, 0x18);
KV_FIELD(String_Hash_KV, Mask, 0x30);
KV_FIELD(String_Hash_KV, Bucket_Count, 0x38);
bool Key_At_Least(const game_stl::String& key, const game_stl::String& other) {
    const auto count = key.Size < other.Size ? key.Size : other.Size;
    const int order = std::memcmp(key.c_str(), other.c_str(), static_cast<std::size_t>(count));
    return order > 0 || (order == 0 && key.Size >= other.Size);
}
// Move [node,next) before target. Store order follows the six original links.
void Splice_Node(Hash_Node_KV* node, Hash_Node_KV* next, Hash_Node_KV* target) {
    Hash_Node_KV* before = node->Prev;
    before->Next = next;
    Hash_Node_KV* tail = next->Prev;
    tail->Next = target;
    Hash_Node_KV* previous = target->Prev;
    previous->Next = node;
    target->Prev = tail;
    next->Prev = before;
    node->Prev = previous;
}
struct Matrix34_KV { float Row[3][4]; };
static_assert(sizeof(Matrix34_KV) == 0x30);
KV_FIELD(Matrix34_KV, Row, 0);
struct Bone_Definition_KV {
    std::uint8_t Pad00[0x30];
    std::int16_t* Parents;
    std::uint8_t Pad38[0x28];
    Matrix34_KV* Local;
    std::uint8_t Pad68[0x10];
    Matrix34_KV* Inverse_Bind;
};
KV_FIELD(Bone_Definition_KV, Parents, 0x30);
KV_FIELD(Bone_Definition_KV, Local, 0x60);
KV_FIELD(Bone_Definition_KV, Inverse_Bind, 0x78);
struct Bone_Instance_KV {
    Bone_Definition_KV* Definition;
    std::int32_t Count;
    std::uint32_t Pad0c;
    std::uint8_t* Flags;
    std::uint8_t Pad18[0x10];
    Matrix34_KV* World;
    std::uint8_t Pad30[0x10];
    Matrix34_KV* Skin;
};
KV_FIELD(Bone_Instance_KV, Definition, 0);
KV_FIELD(Bone_Instance_KV, Count, 8);
KV_FIELD(Bone_Instance_KV, Flags, 0x10);
KV_FIELD(Bone_Instance_KV, World, 0x28);
KV_FIELD(Bone_Instance_KV, Skin, 0x40);
struct Frame_Stats_KV { std::uint8_t Pad[0x24]; float Bone_Count; std::uint8_t Tail[8]; };
static_assert(sizeof(Frame_Stats_KV) == 0x30);
KV_FIELD(Frame_Stats_KV, Bone_Count, 0x24);
void Compose_Bone(Matrix34_KV& out, const Matrix34_KV& parent, const Matrix34_KV& local) {
    for (int row = 0; row != 3; ++row) {
        for (int column = 0; column != 3; ++column) {
            out.Row[row][column] = (local.Row[1][column] * parent.Row[row][1] +
                local.Row[0][column] * parent.Row[row][0]) + parent.Row[row][2] * local.Row[2][column];
        }
        out.Row[row][3] = (parent.Row[row][1] * local.Row[1][3] + parent.Row[row][0] * local.Row[0][3]) +
            (local.Row[2][3] * parent.Row[row][2] + parent.Row[row][3]);
    }
}
struct Vec3_KV { float X, Y, Z; };
struct Vec2_KV { float U, V; };
static_assert(sizeof(Vec3_KV) == 12);
static_assert(sizeof(Vec2_KV) == 8);
KV_FIELD(Vec3_KV, X, 0); KV_FIELD(Vec3_KV, Y, 4); KV_FIELD(Vec3_KV, Z, 8);
KV_FIELD(Vec2_KV, U, 0); KV_FIELD(Vec2_KV, V, 4);
struct Geometry_Clock_KV { std::uint8_t Pad[0x2e0]; float Time; };
KV_FIELD(Geometry_Clock_KV, Time, 0x2e0);
struct Geometry_KV {
    std::uint8_t Pad00[0x20]; Geometry_Clock_KV* Clock;
    std::uint8_t Pad28[4]; std::uint8_t Active; std::uint8_t Visible;
    std::uint8_t Pad2e[0x6a]; std::uint64_t Resource;
    std::uint32_t State_A0; Vec3_KV Position; float Opacity;
    std::uint8_t Padb4[4]; Vec3_KV Color;
    std::uint8_t Padc4[0x20]; std::uint8_t Expired;
    std::uint8_t Pade5[0x17]; std::uint32_t Packed_Color;
    std::uint8_t Pad100[0x48]; float Start_Time; float Age; float Lifetime;
    std::uint32_t State154; std::uint32_t State158;
    std::uint8_t Pad15c[4]; std::uint32_t State160;
    std::uint8_t Pad164[0x3c]; game_stl::Vector<Vec3_KV> Positions;
    game_stl::Vector<Vec3_KV> Normals;
    std::uint8_t Pad1d0[0x18]; game_stl::Vector<Vec2_KV> UVs;
    game_stl::Vector<std::uint16_t> Indices;
    std::uint32_t Source_Color; std::int32_t Mode; std::uint32_t State220; std::uint8_t State224;
};
KV_FIELD(Geometry_KV, Clock, 0x20);
KV_FIELD(Geometry_KV, Active, 0x2c);
KV_FIELD(Geometry_KV, Visible, 0x2d);
KV_FIELD(Geometry_KV, Resource, 0x98);
KV_FIELD(Geometry_KV, State_A0, 0xa0);
KV_FIELD(Geometry_KV, Position, 0xa4);
KV_FIELD(Geometry_KV, Opacity, 0xb0);
KV_FIELD(Geometry_KV, Color, 0xb8);
KV_FIELD(Geometry_KV, Expired, 0xe4);
KV_FIELD(Geometry_KV, Packed_Color, 0xfc);
KV_FIELD(Geometry_KV, Start_Time, 0x148);
KV_FIELD(Geometry_KV, Age, 0x14c);
KV_FIELD(Geometry_KV, Lifetime, 0x150);
KV_FIELD(Geometry_KV, State154, 0x154);
KV_FIELD(Geometry_KV, State158, 0x158);
KV_FIELD(Geometry_KV, State160, 0x160);
KV_FIELD(Geometry_KV, Positions, 0x1a0);
KV_FIELD(Geometry_KV, Normals, 0x1b8);
KV_FIELD(Geometry_KV, UVs, 0x1e8);
KV_FIELD(Geometry_KV, Indices, 0x200);
KV_FIELD(Geometry_KV, Source_Color, 0x218);
KV_FIELD(Geometry_KV, Mode, 0x21c);
KV_FIELD(Geometry_KV, State220, 0x220);
KV_FIELD(Geometry_KV, State224, 0x224);
struct Vertex_KV { Vec3_KV Position; std::uint32_t Color; Vec2_KV UV; };
struct Lit_Vertex_KV { Vec3_KV Position; Vec3_KV Normal; std::uint32_t Color; Vec2_KV UV; };
static_assert(sizeof(Vertex_KV) == 0x18);
static_assert(sizeof(Lit_Vertex_KV) == 0x24);
KV_FIELD(Vertex_KV, Position, 0); KV_FIELD(Vertex_KV, Color, 0xc); KV_FIELD(Vertex_KV, UV, 0x10);
KV_FIELD(Lit_Vertex_KV, Position, 0); KV_FIELD(Lit_Vertex_KV, Normal, 0xc);
KV_FIELD(Lit_Vertex_KV, Color, 0x18); KV_FIELD(Lit_Vertex_KV, UV, 0x1c);
// Both legacy shader getters now use the owned render/shader_quality service.
std::int32_t Geometry_Level() { return static_cast<std::int32_t>(engine::graphics::Shader_Quality()); }
} // namespace

namespace leaf {
std::uint32_t Save_First_Asset_KV(void* object, std::int32_t id, const char* path) {
    auto* self = static_cast<Asset_Manager_KV*>(object);
    FileClass file;
    bool result = file.FileClass::Open_Name(path, FILE_ACCESS_WRITE, false, false);
    if (result) {
        ChunkWriterClass writer(&file);
        for (std::int32_t index = 0; index < self->Count; ++index) {
            if (self->Assets[index]->Id != id) continue;
            char basename[1024];
            char filename[1024];
            Normalize_Asset_Basename_BY(basename, path);
            std::strcpy(self->Assets[index]->Basename, basename);
            std::strcpy(filename, path);
            for (auto n = static_cast<std::int32_t>(std::strlen(filename)) - 1; n >= 0; --n) {
                if (filename[n] == '.') { filename[n] = 0; break; }
            }
            std::strcpy(basename, filename);
            foundation::Lowercase(basename); // CRT _strlwr
            std::memcpy(basename + std::strlen(basename), ".alo\000", 5);
            std::strcpy(self->Assets[index]->Model_Path, basename);
            result = static_cast<bool>(result & Save_Chunk_900(self->Assets[index], &writer));
            break;
        }
    }
    file.FileClass::Close();
    return result ? 1u : 0u;
}
REIMPL_REPLACE(0x140143510, leaf::Save_First_Asset_KV);

void Update_Bone_Matrices_KV(void* object) {
    engine::animation::Update_Skeleton_Bind_Pose(object);
}
// Registration moved to anim/skeleton.cpp.


bool Save_Geometry_State_KV(void* object, void* output) {
    auto* self = static_cast<Geometry_KV*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    bool result = writer->Begin_Chunk(0x10);
    auto field = [&](std::uint8_t id, const void* value, std::int32_t size) {
        result = static_cast<bool>(result & writer->Begin_Micro_Chunk(id));
        result = static_cast<bool>(result & writer->Write(value, size, nullptr));
        result = static_cast<bool>(result & writer->End_Micro_Chunk());
    };
    field(0, &self->State220, 4); field(1, &self->State224, 1);
    field(2, &self->Mode, 4); field(3, &self->Position, 12);
    field(4, &self->State_A0, 4); field(5, &self->Resource, 8);
    field(6, &self->Opacity, 4); field(7, &self->State154, 4);
    field(8, &self->State158, 4); field(10, &self->Lifetime, 4); field(11, &self->State160, 4);
    return static_cast<bool>(result & writer->End_Chunk());
}
REIMPL_REPLACE(0x14014f420, leaf::Save_Geometry_State_KV);

void Update_Geometry_Fade_KV(void* object,std::uint32_t* vertices,std::uint32_t* indices){auto* d=static_cast<engine::graphics::Terrain_Decal*>(object);engine::graphics::Update_Terrain_Decal_Fade(object,vertices,indices,d->Mode==12?Geometry_Level():3);}
REIMPL_REPLACE(0x14014ff60,leaf::Update_Geometry_Fade_KV);
void Emit_Lit_Geometry_KV(void* object,void** vertices,std::uint16_t** indices,std::uint32_t* base){auto* d=static_cast<engine::graphics::Terrain_Decal*>(object);engine::graphics::Emit_Terrain_Decal(object,vertices,indices,base,d->Mode==12?Geometry_Level():3,true);}
REIMPL_REPLACE(0x1401501c0,leaf::Emit_Lit_Geometry_KV);
void Emit_Geometry_KV(void* object,void** vertices,std::uint16_t** indices,std::uint32_t* base){auto* d=static_cast<engine::graphics::Terrain_Decal*>(object);engine::graphics::Emit_Terrain_Decal(object,vertices,indices,base,d->Mode==12?Geometry_Level():3,false);}
REIMPL_REPLACE(0x1401503c0, leaf::Emit_Geometry_KV);
} // namespace leaf

namespace {
struct Spline_Point_KV { float X, Y; std::uint32_t State; std::int32_t Segment_Count; std::uint32_t Data[7]; };
static_assert(sizeof(Spline_Point_KV) == 0x2c);
KV_FIELD(Spline_Point_KV, X, 0); KV_FIELD(Spline_Point_KV, Y, 4);
KV_FIELD(Spline_Point_KV, State, 8); KV_FIELD(Spline_Point_KV, Segment_Count, 0xc); KV_FIELD(Spline_Point_KV, Data, 0x10);
struct Spline_KV {
    std::uint8_t Pad00[0x50]; void* Terrain;
    std::uint8_t Pad58[0x20]; std::int32_t Selected; float Selection_Radius;
    std::uint8_t Pad80[0x18]; game_stl::Vector<Spline_Point_KV> Points;
    game_stl::Vector<std::uint32_t> Values_B0;
    game_stl::Vector<std::uint32_t> Values_C8;
    game_stl::Vector<std::uint8_t> Flags;
    game_stl::Vector<Vertex_KV> Segments;
};
KV_FIELD(Spline_KV, Terrain, 0x50); KV_FIELD(Spline_KV, Selected, 0x78);
KV_FIELD(Spline_KV, Selection_Radius, 0x7c); KV_FIELD(Spline_KV, Points, 0x98);
KV_FIELD(Spline_KV, Values_B0, 0xb0); KV_FIELD(Spline_KV, Values_C8, 0xc8);
KV_FIELD(Spline_KV, Flags, 0xe0); KV_FIELD(Spline_KV, Segments, 0xf8);
void Copy_Point(Spline_Point_KV& to, const Spline_Point_KV& from) {
    to.X = from.X; to.Y = from.Y; to.State = from.State; to.Segment_Count = from.Segment_Count;
    for (int i = 0; i != 7; ++i) to.Data[i] = from.Data[i];
}
template<class T> void Erase_Parallel(game_stl::Vector<T>& vector, std::int32_t index) {
    T* position = vector.First + index;
    std::memmove(position, position + 1, static_cast<std::size_t>(vector.Last - (position + 1)) * sizeof(T));
    --vector.Last;
}
// The 0x70 particle record: positions, base/effective velocities, age and lifetime.
struct Particle_KV {
    Vec3_KV Position, Velocity, Effective_Velocity;
    std::uint8_t Pad24[0x18]; float Age, Delta, Lifetime;
    std::uint8_t Pad48[0x28];
};
static_assert(sizeof(Particle_KV) == 0x70);
KV_FIELD(Particle_KV, Position, 0); KV_FIELD(Particle_KV, Velocity, 0xc);
KV_FIELD(Particle_KV, Effective_Velocity, 0x18); KV_FIELD(Particle_KV, Age, 0x3c);
KV_FIELD(Particle_KV, Delta, 0x40); KV_FIELD(Particle_KV, Lifetime, 0x44);
struct Particle_Source_KV { std::uint8_t Pad00[0x21c]; Vec3_KV Velocity; };
KV_FIELD(Particle_Source_KV, Velocity, 0x21c);
struct Particle_Def_KV {
    std::uint8_t Pad00[0x464]; std::uint8_t Wrap_Box[0x20];
    std::uint8_t Pad484[0xc58]; std::uint8_t Apply_Direction;
    std::uint8_t Pad10dd[3]; float Direction_Scale;
    std::uint8_t Pad10e4[0x20]; std::uint8_t Inherit_Velocity;
};
KV_FIELD(Particle_Def_KV, Wrap_Box, 0x464); KV_FIELD(Particle_Def_KV, Apply_Direction, 0x10dc);
KV_FIELD(Particle_Def_KV, Direction_Scale, 0x10e0); KV_FIELD(Particle_Def_KV, Inherit_Velocity, 0x1104);
struct Particle_Owner_KV {
    std::uint8_t Pad00[0xc8]; Particle_KV* Particles;
    std::uint8_t Padd0[0x30]; Particle_Source_KV* Source;
    std::uint8_t Pad108[0x10]; Particle_Def_KV* Definition;
    std::uint8_t Pad120[0x68]; Vec3_KV Direction;
    std::uint8_t Pad194[0x48]; Vec3_KV Minimum, Maximum;
    std::int32_t Count;
    std::uint8_t Pad1f8[0x98]; std::uint8_t Active;
};
KV_FIELD(Particle_Owner_KV, Particles, 0xc8); KV_FIELD(Particle_Owner_KV, Source, 0x100);
KV_FIELD(Particle_Owner_KV, Definition, 0x118); KV_FIELD(Particle_Owner_KV, Direction, 0x188);
KV_FIELD(Particle_Owner_KV, Minimum, 0x1dc); KV_FIELD(Particle_Owner_KV, Maximum, 0x1e8);
KV_FIELD(Particle_Owner_KV, Count, 0x1f4); KV_FIELD(Particle_Owner_KV, Active, 0x290);
// MINSS/MAXSS choose their second operand on ties and unordered comparisons.
float Min_Second(float first, float second) { return first < second ? first : second; }
float Max_Second(float first, float second) { return first > second ? first : second; }
} // namespace

namespace leaf {
bool Select_Nearest_Spline_Point_KV(void* object, const float* point) {
    auto* self = static_cast<Spline_KV*>(object);
    const float x = point[0], y = point[1];
    const auto count = static_cast<std::int32_t>(self->Points.Last - self->Points.First);
    float closest = 1.0e17f; // 0x14081991c
    std::uint32_t selected = 0xffffffff;
    // The four-way unrolling has exactly these two separate compare decisions.
    for (std::int32_t i = 0; i < count; ++i) {
        const float dx = self->Points.First[i].X - x;
        const float dy = self->Points.First[i].Y - y;
        const float distance = std::sqrt(dy * dy + dx * dx);
        const float old = closest;
        if (!(distance >= old)) closest = distance;
        if (old > distance) selected = static_cast<std::uint32_t>(i);
    }
    if (closest >= self->Selection_Radius) { self->Selected = -1; return false; }
    self->Selected = static_cast<std::int32_t>(selected);
    return true;
}
REIMPL_REPLACE(0x140159cf0, leaf::Select_Nearest_Spline_Point_KV);

bool Erase_Selected_Spline_Point_KV(void* object) {
    auto* self = static_cast<Spline_KV*>(object);
    const auto selected = self->Selected;
    if (selected < 0) return false;
    const auto count = static_cast<std::int32_t>(self->Points.Last - self->Points.First);
    if (selected >= count) return false;
    const bool last = selected == count - 1;
    if (last) {
        const auto segments = self->Points.First[count - 1].Segment_Count;
        for (std::int32_t i = 0; i < segments; ++i) --self->Segments.Last;
        auto* position = self->Points.First + selected;
        for (auto* source = position + 1; source != self->Points.Last; ++source, ++position) Copy_Point(*position, *source);
        --self->Points.Last;
    } else {
        void* result;
        Erase_Pod44_KV_Entry(&self->Points, &result, self->Points.First + selected);
    }
    Erase_Parallel(self->Values_B0, self->Selected);
    Erase_Parallel(self->Values_C8, self->Selected);
    Erase_Parallel(self->Flags, self->Selected);
    --self->Selected;
    if (!last) Rebuild_Spline_Segments_BY(self);
    return true;
}
REIMPL_REPLACE(0x140159f10, leaf::Erase_Selected_Spline_Point_KV);

std::uint8_t Draw_Spline_Point_Crosses_KV(void* object) {
    auto* self = static_cast<Spline_KV*>(object);
    const auto count = static_cast<std::int32_t>(self->Points.Last - self->Points.First);
    std::uint64_t storage;
    Add_Int_To_Indexed_Entry_And_Lock(static_cast<std::int32_t>(static_cast<std::uint32_t>(count) * 6), &storage);
    auto* vertices = reinterpret_cast<Vertex_KV*>(storage);
    for (std::int32_t i = 0; i < count; ++i) {
        const float x = self->Points.First[i].X, y = self->Points.First[i].Y;
        const float z = Terrain_Bilinear_Height_CE(self->Terrain, x, y) + 0.1f; // 0x1408007b4
        vertices[0] = {{x, y - 2.0f, z}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices[1] = {{x, y + 2.0f, z}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices[2] = {{x - 2.0f, y, z}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices[3] = {{x + 2.0f, y, z}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices[4] = {{x, y, z - 2.0f}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices[5] = {{x, y, z + 2.0f}, 0xff7f7fff, {0.0f, 0.0f}};
        vertices += 6;
    }
    Set_Slot_Object_Flags(0, nullptr, 0, 0);
    return Bump_Slot_B_Then_Tail_14017fc70(3, 0, 0, 0);
}
REIMPL_REPLACE(0x14015bcd0, leaf::Draw_Spline_Point_Crosses_KV);

void Build_Texture_Matrix_KV(const float* parameters,float time,const float* matrix,float* out) {
    engine::graphics::Build_Texture_Matrix(parameters,time,matrix,out);
}

void Advance_Particles_KV(void* object, float delta) {
    auto* self = static_cast<Particle_Owner_KV*>(object);
    if (!self->Active) return;
    // Continuous emitters advance all ages, even previously free slots.
    engine::graphics::particle_slots::Index::Forget(self->Particles);
    for (std::int32_t i = 0; i < self->Count; ++i) {
        auto* particle = self->Particles + i;
        auto* definition = self->Definition;
        float x = particle->Velocity.X, y = particle->Velocity.Y, z = particle->Velocity.Z;
        if (definition->Apply_Direction) {
            const float scale = definition->Direction_Scale;
            x = scale * self->Direction.X + x;
            y = scale * self->Direction.Y + y;
            z = scale * self->Direction.Z + z;
        }
        if (definition->Inherit_Velocity && self->Source) {
            x = x + self->Source->Velocity.X * 5.0f;
            y = y + self->Source->Velocity.Y * 5.0f;
            z = z + self->Source->Velocity.Z * 5.0f;
        }
        particle->Effective_Velocity = {x, y, z};
        particle->Position.X = x * delta + particle->Position.X;
        particle->Position.Y = y * delta + particle->Position.Y;
        particle->Position.Z = z * delta + particle->Position.Z;
        Vec3_KV wrapped;
        if (Wrap_Vector_KV_Entry(self->Definition->Wrap_Box, &particle->Position, &wrapped)) particle->Position = wrapped;
        self->Minimum.X = Min_Second(self->Minimum.X, particle->Position.X);
        self->Minimum.Y = Min_Second(self->Minimum.Y, particle->Position.Y);
        self->Minimum.Z = Min_Second(self->Minimum.Z, particle->Position.Z);
        self->Maximum.X = Max_Second(self->Maximum.X, particle->Position.X);
        self->Maximum.Y = Max_Second(particle->Position.Y, self->Maximum.Y);
        self->Maximum.Z = Max_Second(particle->Position.Z, self->Maximum.Z);
        const float age = delta + particle->Age;
        particle->Delta = delta;
        particle->Age = age;
        if (age > particle->Lifetime) particle->Age = reimpl::call<float>(0x140782638, age, particle->Lifetime); // CRT fmodf
    }
}
REIMPL_REPLACE(0x1401670f0, leaf::Advance_Particles_KV);
} // namespace leaf

namespace {
struct Sort_Record_KV { std::uint32_t Value; float Key; };
static_assert(sizeof(Sort_Record_KV) == 8);
KV_FIELD(Sort_Record_KV, Value, 0); KV_FIELD(Sort_Record_KV, Key, 4);
// The branch flags differ between the compiler's three instantiations on NaNs.
void Ascending_Triple(Sort_Record_KV* a, Sort_Record_KV* b, Sort_Record_KV* c,
                      bool unordered_first, bool unordered_second, bool unordered_third) {
    if (unordered_first ? !(b->Key >= a->Key) : a->Key > b->Key) std::swap(*a, *b);
    if (unordered_second ? !(c->Key >= b->Key) : b->Key > c->Key) {
        std::swap(*b, *c);
        if (unordered_third ? !(b->Key >= a->Key) : a->Key > b->Key) std::swap(*a, *b);
    }
}
struct Heap_Record28_KV {
    std::uint16_t First, Second;
    std::uint32_t Data[5];
    float Key;
};
static_assert(sizeof(Heap_Record28_KV) == 0x1c);
KV_FIELD(Heap_Record28_KV, First, 0); KV_FIELD(Heap_Record28_KV, Second, 2);
KV_FIELD(Heap_Record28_KV, Data, 4); KV_FIELD(Heap_Record28_KV, Key, 0x18);
void Copy_Heap_Record(Heap_Record28_KV& to, const Heap_Record28_KV& from) {
    to.First = from.First; to.Second = from.Second;
    for (int i = 0; i != 5; ++i) to.Data[i] = from.Data[i];
    to.Key = from.Key;
}
} // namespace

namespace leaf {
void Median_Ascending_KV(void* first, void* middle, void* last) {
    auto* a = static_cast<Sort_Record_KV*>(first);
    auto* b = static_cast<Sort_Record_KV*>(middle);
    auto* c = static_cast<Sort_Record_KV*>(last);
    const auto distance = c - a;
    if (distance > 40) {
        const auto step = (distance + 1) >> 3;
        Ascending_Triple(a, a + step, a + step * 2, false, false, false);
        Ascending_Triple(b - step, b, b + step, false, false, false);
        Ascending_Triple(c - step * 2, c - step, c, false, false, false);
        Ascending_Triple(a + step, b, c - step, false, false, false);
    } else Ascending_Triple(a, b, c, false, false, false);
}
REIMPL_REPLACE(0x14016c370, leaf::Median_Ascending_KV);

void Median_Ascending_Float_Pair_KV(void* first, void* middle, void* last) {
    auto* a = static_cast<Sort_Record_KV*>(first);
    auto* b = static_cast<Sort_Record_KV*>(middle);
    auto* c = static_cast<Sort_Record_KV*>(last);
    const auto distance = c - a;
    if (distance > 40) {
        const auto step = (distance + 1) >> 3;
        Ascending_Triple(a, a + step, a + step * 2, true, true, true);
        Ascending_Triple(b - step, b, b + step, false, true, false);
        Ascending_Triple(c - step * 2, c - step, c, true, false, true);
        Ascending_Triple(a + step, b, c - step, false, true, false);
    } else Ascending_Triple(a, b, c, false, false, false);
}
REIMPL_REPLACE(0x14016c580, leaf::Median_Ascending_Float_Pair_KV);

std::uint32_t Adjust_Min_Heap_Record28_KV(void* first, std::int64_t hole, std::uint64_t count, const void* input) {
    auto* records = static_cast<Heap_Record28_KV*>(first);
    auto* value = static_cast<const Heap_Record28_KV*>(input);
    const auto last_parent = static_cast<std::int64_t>(count - 1) >> 1;
    const auto top = hole;
    while (hole < last_parent) {
        auto child = hole * 2 + 1;
        // CMOVBE chooses the right child for ties and unordered comparisons.
        if (!(records[child + 1].Key > records[child].Key)) ++child;
        Copy_Heap_Record(records[hole], records[child]);
        hole = child;
    }
    if (hole == last_parent && (count & 1) == 0) {
        Copy_Heap_Record(records[hole], records[count - 1]);
        hole = static_cast<std::int64_t>(count - 1);
    }
    while (top < hole) {
        const auto parent = (hole - 1) >> 1;
        if (value->Key >= records[parent].Key) break;
        Copy_Heap_Record(records[hole], records[parent]);
        hole = parent;
    }
    Copy_Heap_Record(records[hole], *value);
    return std::bit_cast<std::uint32_t>(value->Key);
}
REIMPL_REPLACE(0x14016de10, leaf::Adjust_Min_Heap_Record28_KV);

} // namespace leaf
