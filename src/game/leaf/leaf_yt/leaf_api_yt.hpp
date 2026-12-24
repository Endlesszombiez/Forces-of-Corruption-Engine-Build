#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
void* Combine_Geometry_Thunk_YT(void* objects); // 0x14013ed40
void* Clone_Particle_Identifiers_YT(void* self); // 0x140162980
void* Create_Mesh_YT(const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds); // 0x14013def0
bool Load_And_Append_Emitter_YT(void* unused,ChunkReaderClass* reader,void* owner); // 0x1401444c0
void Update_Buy_Dialog_YT(); // 0x140037760
void* Construct_Texture_From_Stream_YT(void* self,void* stream,std::uint32_t kind,std::uint8_t managed); // 0x14018d3c0
std::uintptr_t Render_Blend_Grid_YT(void* self); // 0x14018fc60
void Update_Particle_Suspension_YT(void* self); // 0x140173c90
void Generate_Height_Map_YT(void* self); // 0x140137930
std::uint32_t Load_Terrain_Material_YT(void* self,ChunkReaderClass* reader); // 0x140134b20
void Load_Texture_Bindings_YT(void* self); // 0x140427e20
void Process_Tactical_Production_YT(void* self); // 0x140524130
void Handle_Story_Dialog_Event_YT(void* event); // 0x140107bb0
bool Consume_Collision_Signal_YT(void* self,void* unused,void** cursor); // 0x1406e5aa0
void Render_Trail_YT(void* self); // 0x14015b730
bool Load_D3D_Mesh_YT(void* self,ChunkReaderClass* reader,void* source); // 0x140187d40
bool Find_Collision_Yield_Path_YT(void* self); // 0x140687720
void Rebuild_Terrain_Tile_YT(void* self,void* terrain,std::int32_t tile_x,std::int32_t tile_y,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors); // 0x1401b62a0
void Populate_Income_Summary_YT(void* self); // 0x1401104a0
void Populate_Fleet_Summary_YT(void* self); // 0x140115510
}
