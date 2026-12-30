#include "game/render/collision_walk.hpp"
#include "game/application/development_session.hpp"
#include "mesh_object.hpp"
#include "material_frame.hpp"
#include "unit_models.hpp"
#include "memory_usage.hpp"
#include "callback_queue.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>
#include <atomic>
#include <new>
namespace engine::graphics {
Mesh_Bone_Indices::Mesh_Bone_Indices() noexcept:Values(nullptr),Count(0),Capacity(0){}
void Mesh_Bone_Indices::Clear() noexcept {foundation::free_dynamic_vector_storage(this);}
Mesh_Bone_Indices::~Mesh_Bone_Indices(){Clear();}
void* Initialize_Mesh_Collision_Data(void* object){
 auto* p=static_cast<Mesh_Collision_Data*>(object);
 for(auto& f:p->Origin)f=0;for(auto& f:p->Extents)f=1;
 p->Records={};p->Words={};p->Field48=0;p->Field50=0;p->Field58=0;return object;
}
bool collision_walk::Enabled() {
 static const bool enabled = !engine::development::Background() ||
     engine::development::Environment("EAW_FORK_COLLISION_WALK") != "0";
 return enabled;
}
void Clear_Mesh_Collision_Data(void* object) noexcept {
 collision_walk::Invalidate(object);
 auto* p=static_cast<Mesh_Collision_Data*>(object);
 if(p->Words.First)game_stl::Free_Storage(&p->Words);
 if(p->Records.First)game_stl::Free_Storage(&p->Records);
}
std::uint32_t Release_Mesh_Storage(void* object) noexcept {
 auto* mesh=static_cast<alD3dMesh*>(object);
 if(mesh->Indices){mesh->Indices->Release();mesh->Indices=nullptr;}
 if(mesh->Vertex_Buffer){mesh->Vertex_Buffer->Release();mesh->Vertex_Buffer=nullptr;}
 if(mesh->Collision){Clear_Mesh_Collision_Data(mesh->Collision);foundation::Deallocate_Sized(mesh->Collision,0x60);mesh->Collision=nullptr;}
 if(mesh->Snapshot){Clear_Mesh_Snapshot(mesh->Snapshot);foundation::Deallocate_Sized(mesh->Snapshot,0x28);mesh->Snapshot=nullptr;}
 if(mesh->Deferred){foundation::Deallocate(mesh->Deferred->Indices);foundation::Deallocate(mesh->Deferred->Vertices);foundation::Deallocate_Sized(mesh->Deferred,0x10);mesh->Deferred=nullptr;}
 const auto bytes=mesh->Stride*static_cast<std::uint32_t>(mesh->Vertices)+static_cast<std::uint32_t>(mesh->Primitives)*6u;
 if(bytes)*Memory_Usage_Field()-=static_cast<float>(static_cast<std::int32_t>(bytes));return bytes;
}
void* Construct_Mesh_Object(void* object){return ::new(object) alD3dMesh;}
void* Destroy_Mesh_Object(void* object){
 auto* mesh=static_cast<alD3dMesh*>(object);mesh->~alD3dMesh();
 void* table=nullptr;std::memcpy(&table,object,sizeof table);return table;
}
void* Delete_Mesh_Object(void* object,std::uint32_t flags){
 static_cast<alD3dMesh*>(object)->~alD3dMesh();if(flags&1)foundation::Deallocate_Sized(object,sizeof(alD3dMesh));return object;
}
void* Delete_Mesh_Secondary(void* object,std::uint32_t flags){return Delete_Mesh_Object(static_cast<std::uint8_t*>(object)-0x10,flags);}
}
void* alD3dMesh::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void alD3dMesh::operator delete(void* object) noexcept {foundation::Deallocate_Sized(object,sizeof(alD3dMesh));}
alD3dMesh::alD3dMesh() noexcept:
 Vertices(0),Primitives(0),Format(-1),FVF(0),Stride(0),Levels(1),
 Primitive_Levels{},Vertex_Levels{},Indices(nullptr),Vertex_Buffer(nullptr),
 Collision(nullptr),Snapshot(nullptr),Centre{},Half_Extent{1,1,1},CPU{},Deferred(nullptr){
 engine::graphics::materials::mesh_asset.Register(this);
}
alD3dMesh::~alD3dMesh(){
 engine::graphics::units::Forget(this);
 engine::graphics::Release_Mesh_Storage(this);engine::graphics::Clear_Mesh_CPU_Arrays(&CPU);Bones.Clear();
 if(Vertex_Levels.First)game_stl::Free_Storage(&Vertex_Levels);
 if(Primitive_Levels.First)game_stl::Free_Storage(&Primitive_Levels);
 // Native base/member destructors install their owned tables and unlink all
 // memberships. The already-cleared bone vector's final destructor is safe.
}
REIMPL_REPLACE(0x140186730,engine::graphics::Construct_Mesh_Object);
REIMPL_REPLACE(0x1401889d0,engine::graphics::Release_Mesh_Storage);
REIMPL_REPLACE(0x1401868b0,engine::graphics::Destroy_Mesh_Object);
REIMPL_REPLACE(0x140189df0,engine::graphics::Delete_Mesh_Object);
REIMPL_REPLACE(0x140189de0,engine::graphics::Delete_Mesh_Secondary);
REIMPL_REPLACE(0x1401a20e0,engine::graphics::Initialize_Mesh_Collision_Data);
REIMPL_REPLACE(0x1401a2130,engine::graphics::Clear_Mesh_Collision_Data);

std::uint32_t alD3dMesh::AddRef(){return std::atomic_ref<std::uint32_t>(RefCount).fetch_add(1,std::memory_order_relaxed)+1;}
std::uint32_t alD3dMesh::Release(){const auto count=std::atomic_ref<std::uint32_t>(RefCount).fetch_sub(1,std::memory_order_acq_rel)-1;if(!count)Destroy();return count;}

void alD3dMesh::Destroy(){(void)engine::graphics::Destroy_Render_Object(this);}
