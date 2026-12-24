#pragma once
#include <cstddef>
#include <cstdint>
#include "game/statics/msvc_stl.hpp"
class alD3dEffect;
class alD3dTexture;
namespace engine::graphics {
struct Terrain_Patch;
// Borrow the existing visibility queue; collection and task scheduling remain
// separate. This view also names the baked target resolution/success state.
struct Terrain_Renderer_Submission {
 std::byte Prefix[0xc0];alD3dEffect* Normal;std::byte GapC8[0x58];
 game_stl::Vector<Terrain_Patch*> Visible;std::byte Gap138[0x2b8];
 std::uint32_t Resolution;std::byte Gap3F4[0x14];alD3dEffect* Baked;
 std::uint8_t Baked_Ready;std::byte Tail[7];
};
static_assert(sizeof(Terrain_Renderer_Submission)==0x418&&offsetof(Terrain_Renderer_Submission,Visible)==0x120&&offsetof(Terrain_Renderer_Submission,Resolution)==0x3f0&&offsetof(Terrain_Renderer_Submission,Baked)==0x408&&offsetof(Terrain_Renderer_Submission,Baked_Ready)==0x410);
std::uintptr_t Render_Terrain_Passes(void* renderer,void* input,void* argument);
// Terrain material ABI shared with the loader and patch mask builder. Textures
// are borrowed here; their material owner and effect records retain references.
struct Terrain_Render_Material {
 alD3dTexture* Texture;std::byte Gap08[0x20];float Diffuse[3],Specular[3],Shininess;
 std::byte Gap44[0xc];float U[4],V[4];std::byte Gap70[0x18];alD3dTexture* Normal;
 std::byte Gap90[0x20];
};
static_assert(sizeof(Terrain_Render_Material)==0xb0&&offsetof(Terrain_Render_Material,Diffuse)==0x28&&offsetof(Terrain_Render_Material,U)==0x50&&offsetof(Terrain_Render_Material,Normal)==0x88);
// Serialized on the render/mode owner, like other render-feature state. Preserve
// the byte value for scoped save/restore; any nonzero value selects baked terrain.
std::uint8_t* Terrain_Baked_Mode_Field() noexcept;
std::uint32_t Get_Terrain_Baked_Mode() noexcept;
void Set_Terrain_Baked_Mode(std::uint8_t) noexcept;
// Native renderer predicates use the loaded effect texture semantics. Quality
// stays explicit because the shared legacy current/pending owner remains held.
bool Terrain_Uses_Reflection(const void*) noexcept;
bool Terrain_Uses_Refraction(const void*) noexcept;
bool Terrain_High_Quality_Water(const void*,int water_level) noexcept;
// Requires an active effect pass. Bind material/mask/normal textures, material
// constants and layer indices; commit and submit actual indexed D3D draws.
void Draw_Terrain_Material(void* patch,void* layer);
void Render_Terrain_Layers(void* patch);
// Recovered baked projection uses a fixed 20-unit terrain cell and 31 cells.
// Outputs float4 planes mapping world position to the patch texture, with Y flipped.
void Terrain_Baked_Texture_Coordinates(void* patch,float* horizontal,float* vertical);
void Draw_Baked_Terrain_Patch(void* patch);
void Draw_Terrain_Stored_Colors(void* patch);
std::uintptr_t Render_Terrain_Stored_Color_Passes(void* renderer,void* input,void* argument);
}
