#pragma once
#include "render_task.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
// alMeshRenderTask extends the recovered base by three pointers.
struct Mesh_Render_Task {
 Render_Task Base;
 const std::uint32_t* Matrix;
 void* Mesh;
 void* Material;
};
static_assert(sizeof(Mesh_Render_Task)==0x80 && offsetof(Mesh_Render_Task,Mesh)==0x70);
struct Mesh_Geometry {
 std::uint8_t Unknown00[0x20];std::int32_t Vertices,Primitives,Format;
 std::uint8_t Unknown2c[4];std::uint32_t Stride;std::int32_t Levels;
 std::uint8_t Scale_Level,Unknown39[7];
 game_stl::Vector<std::int32_t> Primitive_Levels,Vertex_Levels;
 void* Indices;void* Vertices_Buffer;std::uint8_t Skin_Indices[0x20];void* Snapshot;
};
static_assert(sizeof(Mesh_Geometry)==0xa8 && offsetof(Mesh_Geometry,Indices)==0x70 && offsetof(Mesh_Geometry,Snapshot)==0xa0);
// Shared with shadow selection. Initial value is the recovered initialized data1.
float* Mesh_Level_Scale() noexcept;
void* Construct_Mesh_Task_With_Rows(void*,void*,void*,std::uintptr_t,void*,void*,void*);
void* Construct_Mesh_Render_Task(void*,void*,void*,std::uintptr_t,void*,void*);
void Bind_Mesh_Transforms(void*);
void Bind_Mesh_Transforms_If_Present(void*);
std::uintptr_t Draw_Mesh_Render_Task(void*,void*,std::uintptr_t,std::uintptr_t);
namespace opaque { class Range; struct Packet; }
bool Known_Mesh_Task(const Mesh_Render_Task&) noexcept;
unsigned Draw_Opaque_Run(void** first,void** last,void* effect,void* context,
                         const opaque::Range& range,const opaque::Packet* packet);
std::uintptr_t Draw_Mesh_Level(void*,std::uint8_t);
std::uintptr_t Draw_Primitive_Mesh(void* mesh,unsigned mode,int alternate,int cull,int quality);
std::uintptr_t Draw_Effect_Mesh(void* mesh,void* effect);
}
