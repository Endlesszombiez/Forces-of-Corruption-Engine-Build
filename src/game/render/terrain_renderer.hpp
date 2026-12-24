#pragma once
#include "terrain_renderer_patches.hpp"
#include "terrain_renderer_resources.hpp"
#include "terrain_decal.hpp"
#include "render_target.hpp"
namespace engine::graphics {
// Recovered fourteen-method ABI. This is an owned native function table, with
// no image table or RTTI dependency. Methods borrow the live renderer owner.
struct Terrain_Renderer_Methods {
 void* (*Delete)(void*,std::uint32_t);
 std::uintptr_t (*Update)(void*,float);
 void (*Submit)(void*,void*);
 std::uint32_t (*Trace)(void*,void*,void*);
 void (*Update_Region)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
 void (*Update_All)(void*,std::uint8_t,std::uint8_t,std::uint8_t);
 void (*Update_Patch)(void*,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
 void (*Refresh_Water)(void*);
 std::uintptr_t (*Bake_Grid)(void*);
 std::uint32_t (*Visibility)(void*,std::int32_t,std::int32_t);
 bool (*Reflection)(const void*);
 bool (*Refraction)(const void*);
 bool (*High_Quality_Water)(void*);
 std::uintptr_t (*Bake_Fourth_Patch)(void*);
};
static_assert(sizeof(Terrain_Renderer_Methods)==14*sizeof(void*));
struct Terrain_Renderer {
 const Terrain_Renderer_Methods* Methods;Terrain_Query_Data* Terrain;
 std::int32_t Columns=0,Rows=0;foundation::OwnedTrivialVector<Terrain_Patch*> Patches;
 std::uint32_t Vertex_Format=0,Reserved34=0;IDirect3DIndexBuffer9* Patch_Indices=nullptr;
 std::int32_t Triangle_Count=0,Vertex_Count=0;std::uint32_t Grid_Format=0,Grid_Stride=0;
 IDirect3DIndexBuffer9* Grid_Indices=nullptr;IDirect3DVertexBuffer9* Grid_Vertices=nullptr;
 alD3dEffect* Water=nullptr;std::uint32_t Water_Generation=~0u;std::int32_t Reflection=-1,Refraction=-1,Bump0=-1,Bump1=-1,Base=-1;
 std::uint64_t Water_Identity=UINT32_MAX;alD3dTexture2D* Water_Copy=nullptr;
 alD3dEffect* Lava=nullptr;std::uint32_t Lava_Generation=~0u;std::int32_t Lava_Base=-1,Lava_Crust=-1,Lava_Bump=-1;
 alD3dEffect* Ice=nullptr;std::uint32_t Ice_Generation=~0u;std::int32_t Ice_Base=-1,Ice_Reflection=-1,Ice_Bump=-1;
 alD3dEffect* Bump=nullptr;std::uint32_t Bump_Generation=~0u;std::int32_t Diffuse=-1,Blend=-1,Normal=-1;
 float Inverse_Cloud[8]{};alD3dEffect* Dual=nullptr;alD3dEffect* Passability=nullptr;alD3dEffect* Fog=nullptr;
 std::uint32_t Fog_Generation=~0u,Reserved114=0;Terrain_Query_Tree* Tree=nullptr;
 game_stl::Vector<Terrain_Patch*> Visible{};float Bounds[6]{};Terrain_Decal_Bucket Batches[14];
 std::uint32_t Bake_Resolution=256,Reserved3f4=0;alD3dRenderTarget* Target=nullptr;alD3dDepthBuffer* Depth=nullptr;alD3dEffect* Baked=nullptr;
 std::uint8_t Baked_Ready=0;std::byte Reserved411[7]{};
};
#define TERRAIN_RENDERER_FIELD(F,O) static_assert(offsetof(Terrain_Renderer,F)==O)
TERRAIN_RENDERER_FIELD(Methods,0);TERRAIN_RENDERER_FIELD(Terrain,8);TERRAIN_RENDERER_FIELD(Patches,0x18);
TERRAIN_RENDERER_FIELD(Patch_Indices,0x38);TERRAIN_RENDERER_FIELD(Triangle_Count,0x40);TERRAIN_RENDERER_FIELD(Grid_Indices,0x50);TERRAIN_RENDERER_FIELD(Grid_Vertices,0x58);
TERRAIN_RENDERER_FIELD(Water,0x60);TERRAIN_RENDERER_FIELD(Water_Copy,0x88);TERRAIN_RENDERER_FIELD(Lava,0x90);TERRAIN_RENDERER_FIELD(Ice,0xa8);TERRAIN_RENDERER_FIELD(Bump,0xc0);
TERRAIN_RENDERER_FIELD(Inverse_Cloud,0xd8);TERRAIN_RENDERER_FIELD(Dual,0xf8);TERRAIN_RENDERER_FIELD(Fog,0x108);TERRAIN_RENDERER_FIELD(Tree,0x118);
TERRAIN_RENDERER_FIELD(Visible,0x120);TERRAIN_RENDERER_FIELD(Bounds,0x138);TERRAIN_RENDERER_FIELD(Batches,0x150);TERRAIN_RENDERER_FIELD(Bake_Resolution,0x3f0);
TERRAIN_RENDERER_FIELD(Target,0x3f8);TERRAIN_RENDERER_FIELD(Depth,0x400);TERRAIN_RENDERER_FIELD(Baked,0x408);TERRAIN_RENDERER_FIELD(Baked_Ready,0x410);
#undef TERRAIN_RENDERER_FIELD
static_assert(sizeof(Terrain_Renderer)==0x418);
const Terrain_Renderer_Methods& Native_Terrain_Renderer_Methods() noexcept;
// Caller owns allocation; source must outlive renderer and queued work. Failed
// construction releases acquired resources, leaves dead owner, and rethrows.
void* Construct_Terrain_Renderer(void*,void*,const Effect_Load_Options&,bool may_load);
std::uintptr_t Bake_Terrain_Renderer_Fourth_Patch(void*);
Terrain_Renderer* Create_Terrain_Renderer(void*,const Effect_Load_Options&,bool may_load);
void* Create_Terrain_Renderer_With_Shared_Quality(void*);
// These retain the shared current/pending quality owner until held pixel-tier
// behavior is resolved. Submit and water-mode query still read image settings.
void* Construct_Terrain_Renderer_With_Shared_Quality(void*,void*);
void Submit_Terrain_With_Shared_Quality(void*,void*);
bool Terrain_High_Quality_Water_From_Shared_Settings(void*);
}
