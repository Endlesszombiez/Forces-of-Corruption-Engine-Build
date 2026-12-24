#pragma once
#include "terrain_shadow.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Decal_Position {float X,Y,Z;};
struct Decal_UV {float U,V;};
struct Lit_Decal_Vertex {Decal_Position Position,Normal;std::uint32_t Color;Decal_UV UV;};
static_assert(sizeof(Lit_Decal_Vertex)==36);
// alTerrainDecal extends the shadow footprint. Its own generated geometry has
// positions/normals/UV/index vectors. The base footprint buffers remain separate.
class Terrain_Decal:public Terrain_Shadow_Blob {
public:
 Terrain_Decal();
 ~Terrain_Decal() override;
 void Destroy() override;
 float Start_Time=0,Age=0,Lifetime=0;
 std::uint32_t Flags154=0,Flags158=0,Reserved15c=0,Flags160=0;
 std::uint32_t Geometry_Vertices=0,Geometry_Indices=0,Source_Triangles=0;float Texture_Transform[12]{};
 game_stl::Vector<Decal_Position> Positions{},Normals{};
 game_stl::Vector<Decal_Position> Coordinates{};
 game_stl::Vector<Decal_UV> UVs{};
 game_stl::Vector<std::uint16_t> Triangles{};
 std::uint32_t Source_Color=0xffffffff;std::int32_t Mode=0;
 std::uint32_t Flags220=0;std::uint8_t Flags224=0;
 float Radius=1,Bounds_Center[3]{},Bounds_Extents[3]{};
};
static_assert(sizeof(Terrain_Decal)==0x248&&offsetof(Terrain_Decal,Start_Time)==0x148&&offsetof(Terrain_Decal,Positions)==0x1a0&&offsetof(Terrain_Decal,Normals)==0x1b8&&offsetof(Terrain_Decal,UVs)==0x1e8&&offsetof(Terrain_Decal,Triangles)==0x200&&offsetof(Terrain_Decal,Mode)==0x21c);
static_assert(offsetof(Terrain_Decal,Coordinates)==0x1d0&&offsetof(Terrain_Decal,Texture_Transform)==0x170&&offsetof(Terrain_Decal,Radius)==0x228&&offsetof(Terrain_Decal,Bounds_Center)==0x22c&&offsetof(Terrain_Decal,Bounds_Extents)==0x238);
void Update_Terrain_Decal_Age(void*);
// Count/fade gate is quality>=3 for mode12; emission gate is quality>0.
// Preserve both recovered contracts; preparation counts determine packed ranges.
void Update_Terrain_Decal_Fade(void*,std::uint32_t* vertices,std::uint32_t* indices,int quality);
void Emit_Terrain_Decal(void*,void** vertices,std::uint16_t** indices,std::uint32_t* base,int quality,bool lit);
struct Terrain_Decal_Bucket {
 game_stl::Vector<Terrain_Decal*> Items{};
 std::int32_t Vertices=0,Indices=0,Vertex_Buffer=-1,Vertex_Start=-1,Index_Buffer=-1,Index_Start=-1;
};
static_assert(sizeof(Terrain_Decal_Bucket)==0x30&&offsetof(Terrain_Decal_Bucket,Vertex_Buffer)==0x20);
Terrain_Decal_Bucket* Terrain_Decal_Buckets(void* renderer) noexcept;
bool Decal_Buckets_Require_Quality(void*) noexcept;
// Fill selected mode1 buckets while the wide/index primitive ranges are locked.
// Validate all geometry/counts before writing; publish buffer metadata together.
void Fill_Terrain_Decal_Buckets(void* renderer,int wide,int indices,int quality);
}
