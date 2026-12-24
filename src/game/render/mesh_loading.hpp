#pragma once
#include "mesh_object.hpp"
class ChunkReaderClass;
namespace engine::graphics {
// Returns one owned reference. Worker loads retain a separate callback reference.
alD3dMesh* Create_Loaded_Mesh(ChunkReaderClass*,void* source);
// Keeps the existing object and its accounting unchanged until a complete
// replacement is ready. Worker callers must already hold an owned reference.
bool Load_Mesh_Chunks(void*,ChunkReaderClass*,void* source);
alD3dMesh* Create_General_Mesh(const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds);
bool Create_Mesh_From_General(void*,const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds);
void Read_Mesh_Raw_Chunk(void*,void* reader);
std::uintptr_t Read_Mesh_Index_Chunk(void*,void* reader);
HRESULT Upload_Mesh_Storage(void*);
std::uint32_t Upload_Mesh_Storage_Entry(void*);
bool Load_Mesh_Collision_Chunks(void*,void* reader);
void Read_Mesh_General_Chunk(void*,void* reader);
void Read_Mesh_Legacy_Chunk(void*,void* reader);
}
