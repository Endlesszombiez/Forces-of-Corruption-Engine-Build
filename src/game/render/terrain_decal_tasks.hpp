#pragma once
#include "terrain_decal.hpp"
#include "terrain_tasks.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::graphics {
struct Camera_Geometry;
// Terrain owns one reference per entry. Renderer buckets borrow these objects.
struct Terrain_Decal_Source {std::byte Prefix[0x128];DynamicVectorClass<Terrain_Decal*> Decals;};
static_assert(offsetof(Terrain_Decal_Source,Decals)==0x128);
void Update_Terrain_Decals(void* terrain,int quality);
bool Terrain_Decal_Source_Projection_Requires_Quality(void* terrain) noexcept;
bool Decal_Source_Requires_Quality(void* renderer) noexcept;
void Collect_Terrain_Decal_Buckets(void* renderer,const Camera_Geometry&,std::uint32_t* vertices,std::uint32_t* indices,int quality);
// Shared 0x78 decoration-task ABI; Mode=1 and trailing quality captured per frame.
using Terrain_Decal_Task=Terrain_Shadow_Task;
void* Construct_Terrain_Decal_Task(void*,const void* context,void* renderer,void* bounds,int quality);
Terrain_Decal_Task* Queue_Terrain_Decal_Task(void* context,void* renderer,void* bounds,int quality);
void Fill_Terrain_Decal_Task(void*,void*,std::int32_t narrow,std::int32_t wide,std::int32_t indices);
void Draw_Terrain_Decal_Task(void*,void* context);
void Draw_Terrain_Decal_Buckets(void* renderer,Camera_Geometry&,int quality);
}
