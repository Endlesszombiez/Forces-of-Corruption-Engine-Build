#pragma once
namespace engine::graphics {
class Terrain_Decal;
void Build_Terrain_Decal_Projection(Terrain_Decal&,int,int,int,int);
// Project the footprint onto the source heightfield and clip every source
// triangle with interpolated palette normals. Stages geometry before publication.
bool Terrain_Decal_Projection_Requires_Quality(const Terrain_Decal&) noexcept;
void Rebuild_Terrain_Decal(Terrain_Decal&,const float*,float,const float*,int quality);
// Selection retains an existing association; explicit attachment resets its clock.
void Set_Terrain_Decal_Source(Terrain_Decal&,void*,int quality);
void Attach_Terrain_Decal_Source(Terrain_Decal&,void*,int quality);
}
