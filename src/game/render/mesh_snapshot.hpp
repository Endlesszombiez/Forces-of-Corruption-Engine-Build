#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Snapshot_Point {float X,Y,Z;};
struct Snapshot_UV {float X,Y;};
struct Mesh_Snapshot {
 std::int32_t Count;std::uint32_t Padding;
 Snapshot_Point* Positions;Snapshot_Point* Normals;Snapshot_UV* UV;std::uint8_t* MatrixIndices;
};
static_assert(sizeof(Mesh_Snapshot)==0x28 && offsetof(Mesh_Snapshot,Positions)==8 && offsetof(Mesh_Snapshot,Normals)==0x10 && offsetof(Mesh_Snapshot,UV)==0x18 && offsetof(Mesh_Snapshot,MatrixIndices)==0x20);
void* Initialize_Mesh_Snapshot(void* object);
// Release the four arrays, retaining the count and padding as recovered.
void Clear_Mesh_Snapshot(void* object) noexcept;
// Stage all arrays before committing; allocation failure retains the old snapshot.
void Decode_Mesh_Snapshot(void* object,const void* vertices,std::int32_t count,std::int32_t format);
std::uint8_t* Indexed_Snapshot_Mode() noexcept;
std::uint8_t Get_Indexed_Snapshot_Mode() noexcept;
void Draw_Mesh_Snapshot(void* object,void* indices,std::uint32_t primitive_count);
void Draw_Indexed_Mesh_Snapshot(void* object,void* indices,std::uint32_t primitive_count);
}
