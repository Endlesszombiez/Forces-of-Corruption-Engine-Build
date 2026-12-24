#pragma once
#include <cstddef>
#include <cstdint>
class alD3dEffect;
class alD3dTexture;
namespace engine::graphics {
// Borrowed terrain settings shared by water/lava/ice. Texture meanings vary by
// kind: water base/bump, lava base/crust/normal, ice diffuse/bump.
struct Terrain_Surface_Settings {
 std::byte Prefix[0x200];float Height;std::int32_t Kind;
 alD3dTexture* Base;alD3dTexture* Secondary;alD3dTexture* Normal;
 std::byte Gap220[0x60];float Rows[4],Transform[4],Color[4];
 std::byte Gap2B0[0x10];float Reflectivity,Alpha,Reflection_Distortion,Refraction_Distortion;
 std::byte Gap2D0[0x10];float Time;
};
static_assert(offsetof(Terrain_Surface_Settings,Height)==0x200&&offsetof(Terrain_Surface_Settings,Rows)==0x280&&offsetof(Terrain_Surface_Settings,Transform)==0x290&&offsetof(Terrain_Surface_Settings,Color)==0x2a0&&offsetof(Terrain_Surface_Settings,Time)==0x2e0);
// Configure parameters/textures only; the caller owns the effect lifecycle.
alD3dEffect* Configure_Terrain_Surface_Effect(void* renderer,void* context);
// Legacy setup entries begin a visible pass0; their callers own End_Pass/End.
std::uintptr_t Begin_Terrain_Water_Effect(void* renderer,void* context);
void Begin_Terrain_Ice_Effect(void* renderer,void* context);
// Complete native setup -> pass0 -> selected water patches -> cleanup chain.
std::uintptr_t Render_Terrain_Surface(void* renderer,void* context);
}
