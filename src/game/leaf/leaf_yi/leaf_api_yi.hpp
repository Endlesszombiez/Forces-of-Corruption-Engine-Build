#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
std::uintptr_t Refresh_Particles_YI(void* self,std::uint8_t resize); // 0x140168130
void* Construct_Texture2D_YI(void* self,const char* name,const char* path,std::uint32_t quality,std::uint8_t managed); // 0x14018d090
std::int32_t Create_Texture2D_Resource_YI(void* self); // 0x14018d9f0
void* Load_Texture2D_YI(const char* name,std::uint8_t fallback,std::uint8_t managed); // 0x14013db20
void* Find_Load_Texture_YI(void* self,const char* name,std::uint8_t fallback,std::uint8_t managed,std::int32_t kind); // 0x1401427f0
void Update_Particle_Activity_YI(void* self); // 0x140161e60
void Resize_Particles_YI(void* self); // 0x140163da0
void* Construct_Particles_YI(void* self,void* group,void* definition); // 0x14015e2d0
std::uint64_t Add_Particles_YI(void* self); // 0x140172790
bool Load_Particle_Group_YI(void* self,ChunkReaderClass* reader); // 0x140171eb0
void* Construct_Emitter_YI(void* self); // 0x14013b820
bool Load_Emitter_YI(void* self,ChunkReaderClass* reader); // 0x14013bcd0
std::uint32_t Load_Asset_File_YI(void* self,const char* name); // 0x140141f70
void* Find_Load_Model_YI(void* self,const char* name); // 0x140142d70
bool Load_Asset_Chunks_YI(void* self,ChunkReaderClass* reader,const char* path); // 0x140142170
bool Load_HModel_YI(void* self,ChunkReaderClass* reader,const void* context); // 0x14012b920
}
