#pragma once
#include "camera_geometry.hpp"
#include "terrain_patch.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Terrain_Renderer_Visibility {
 std::byte Prefix[0x120];game_stl::Vector<Terrain_Patch*> Visible;float Bounds[6];
};
static_assert(sizeof(Terrain_Renderer_Visibility)==0x150&&offsetof(Terrain_Renderer_Visibility,Visible)==0x120&&offsetof(Terrain_Renderer_Visibility,Bounds)==0x138);
// Borrow camera/grid/patches; own only the visible-pointer vector storage.
// Validate and reserve before publishing flags, membership or aggregate bounds.
std::size_t Collect_Visible_Terrain_Patches(void*,const Camera_Geometry&);
// Full renderer operation: successful grid replacement invalidates its borrowed
// visibility queue; failed replacement retains the old grid and selection.
void Rebuild_Terrain_Visibility_Grid(void*);
void Clear_Terrain_Visibility(void*) noexcept;
}
