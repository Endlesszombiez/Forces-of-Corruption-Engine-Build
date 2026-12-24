#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
class ChunkReaderClass;
class alD3dTexture;
namespace engine::graphics {
class Texture_Cache;
// alTerrain::Mtl: owning record. Rendering borrows these texture references.
struct Terrain_Material {
 alD3dTexture* Texture;game_stl::String Name;
 float Diffuse[3],Specular[3],Shininess,Scale,AngleA,AngleB,Matrix[12];
 std::uint8_t Enabled,Cover,Overlay,Reserved;std::uint32_t Value;
 alD3dTexture* Normal;game_stl::String Normal_Name;
};
static_assert(sizeof(Terrain_Material)==0xb0&&offsetof(Terrain_Material,Diffuse)==0x28&&offsetof(Terrain_Material,Scale)==0x44&&offsetof(Terrain_Material,Matrix)==0x50&&offsetof(Terrain_Material,Enabled)==0x80&&offsetof(Terrain_Material,Normal)==0x88&&offsetof(Terrain_Material,Normal_Name)==0x90);
using Terrain_Material_Vector=DynamicVectorClass<Terrain_Material>;
Texture_Cache& Terrain_Material_Textures();
void* Construct_Terrain_Material(void*,Texture_Cache&);
void Build_Terrain_Material_Matrix(void*);
std::uintptr_t Destroy_Terrain_Material(void*);
void* Copy_Terrain_Material(void*,const void*);
void* Delete_Terrain_Materials(void*,std::uint32_t);
void Initialize_Terrain_Material_Vector(void*,bool heap=false)noexcept;
void Clear_Terrain_Material_Vector(void*);
void Destroy_Terrain_Material_Vector(void*);
void* Delete_Terrain_Material_Vector(void*,std::uint32_t);
void Resize_Terrain_Materials(void*,std::int32_t,bool activate,bool preserve,Texture_Cache&);
void Reset_Terrain_Materials(void*,Texture_Cache&);
// One record opens/closes its own chunk3. Collection reads inside an open
// material container. Reused record fields inherit across consecutive chunks,
// as recovered. Invalid reads return false without publishing staged ownership.
bool Load_Terrain_Material(void*,ChunkReaderClass&,Texture_Cache&,bool low_memory);
bool Load_Terrain_Materials(void* source,ChunkReaderClass&,std::int32_t,Texture_Cache&,bool low_memory);
}
