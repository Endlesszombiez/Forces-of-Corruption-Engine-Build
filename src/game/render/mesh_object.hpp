#pragma once
#include "ref_count.hpp"
#include "multi_linked_list_member.hpp"
#include "mesh_readback.hpp"
#include "mesh_snapshot.hpp"
namespace engine::graphics {
struct Mesh_Geometry_Record {std::uint8_t Bytes[10];};
struct Mesh_Collision_Data {
 float Origin[3],Extents[3];
 game_stl::Vector<Mesh_Geometry_Record> Records;
 game_stl::Vector<std::uint16_t> Words;
 std::uint64_t Field48;std::uint32_t Field50,Padding54;std::uint64_t Field58;
};
static_assert(sizeof(Mesh_Collision_Data)==0x60 && offsetof(Mesh_Collision_Data,Records)==0x18 && offsetof(Mesh_Collision_Data,Words)==0x30);
void* Initialize_Mesh_Collision_Data(void*);
void Clear_Mesh_Collision_Data(void*) noexcept;
struct Mesh_Deferred_Data {void* Indices;void* Vertices;};
// This is the mesh's owned bone-index vector. Other DynamicVectorClass
// instances still require separate recovery of their original virtual tables.
class Mesh_Bone_Indices {
public:
 Mesh_Bone_Indices() noexcept;
 virtual ~Mesh_Bone_Indices();
 void Clear() noexcept;
 std::int32_t* Values;std::int32_t Count;std::uint32_t Capacity;
};
static_assert(sizeof(Mesh_Bone_Indices)==0x18 && offsetof(Mesh_Bone_Indices,Values)==8 && offsetof(Mesh_Bone_Indices,Count)==0x10);
}
class alD3dMesh final:public RefCountClass,public MultiLinkedListMember {
public:
 alD3dMesh() noexcept;
 std::uint32_t AddRef() override;
 std::uint32_t Release() override;
 void Destroy() override;
 ~alD3dMesh() override;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 std::int32_t Vertices,Primitives,Format;
 std::uint32_t FVF,Stride;std::int32_t Levels;
 std::uint8_t Scale_Level,Padding39[7];
 game_stl::Vector<std::int32_t> Primitive_Levels,Vertex_Levels;
 IDirect3DIndexBuffer9* Indices;IDirect3DVertexBuffer9* Vertex_Buffer;
 engine::graphics::Mesh_Bone_Indices Bones;
 engine::graphics::Mesh_Collision_Data* Collision;
 engine::graphics::Mesh_Snapshot* Snapshot;
 float Centre[3],Half_Extent[3];
 engine::graphics::Mesh_CPU_Arrays CPU;
 engine::graphics::Mesh_Deferred_Data* Deferred;
};
static_assert(sizeof(alD3dMesh)==0x110 && offsetof(alD3dMesh,Vertices)==0x20 && offsetof(alD3dMesh,Scale_Level)==0x38 && offsetof(alD3dMesh,Primitive_Levels)==0x40 && offsetof(alD3dMesh,Vertex_Levels)==0x58);
static_assert(offsetof(alD3dMesh,Indices)==0x70 && offsetof(alD3dMesh,Vertex_Buffer)==0x78 && offsetof(alD3dMesh,Bones)==0x80 && offsetof(alD3dMesh,Collision)==0x98 && offsetof(alD3dMesh,Snapshot)==0xa0);
static_assert(offsetof(alD3dMesh,Centre)==0xa8 && offsetof(alD3dMesh,Half_Extent)==0xb4 && offsetof(alD3dMesh,CPU)==0xc0 && offsetof(alD3dMesh,Deferred)==0x108);
namespace engine::graphics {
void* Construct_Mesh_Object(void*);
// Recovered accounting: subtracts the signed32-bit wrapped estimate, retaining
// counts. Repeated explicit release subtracts again, as in the recovered entry.
std::uint32_t Release_Mesh_Storage(void*) noexcept;
void* Destroy_Mesh_Object(void*);
void* Delete_Mesh_Object(void*,std::uint32_t);
void* Delete_Mesh_Secondary(void*,std::uint32_t);
}
