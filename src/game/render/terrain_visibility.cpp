#include "terrain_visibility.hpp"
#include "terrain_renderer_patches.hpp"
#include "game/foundation/array_storage.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
namespace engine::graphics {
std::size_t Collect_Visible_Terrain_Patches(void* object,const Camera_Geometry& camera){
 if(!object)throw std::invalid_argument("Missing terrain visibility owner");
 auto& grid=*static_cast<Terrain_Renderer_Patches*>(object);auto& output=*static_cast<Terrain_Renderer_Visibility*>(object);
 if(grid.Columns<0||grid.Rows<0)throw std::invalid_argument("Invalid terrain visibility dimensions");
 const auto count=std::uint64_t(grid.Columns)*std::uint64_t(grid.Rows);
 if(count>std::uint64_t(INT32_MAX)|| (count&&!grid.Patches.Vector)||count>std::uint64_t(PTRDIFF_MAX)/sizeof(Terrain_Patch*)||count!=std::uint64_t(grid.Patches.Count()))throw std::invalid_argument("Incomplete terrain visibility grid");
 const auto& frustum=*reinterpret_cast<const Camera_Frustum*>(camera.FullFrustum);
 for(const auto& plane:frustum.Planes)for(float v:plane)if(!std::isfinite(v))throw std::invalid_argument("Invalid terrain camera plane");
 const auto visible=[&](const Terrain_Patch& patch){std::uint32_t mask=0;return Classify_Frustum_Box(&frustum,patch.Center,&mask)!=1;};
 std::size_t needed=0;float low[3]={1e18f,1e18f,1e18f},high[3]={-1e18f,-1e18f,-1e18f};
 for(std::uint64_t i=0;i<count;++i){const auto* patch=grid.Patches[int(i)];if(!patch)throw std::invalid_argument("Missing terrain visibility patch");
  for(unsigned axis=0;axis<3;++axis)if(!std::isfinite(patch->Center[axis])||!std::isfinite(patch->Extent[axis])||patch->Extent[axis]<0)throw std::invalid_argument("Invalid terrain visibility bounds");
  if(visible(*patch)){++needed;for(unsigned axis=0;axis<3;++axis){const float a=patch->Center[axis]-patch->Extent[axis],b=patch->Center[axis]+patch->Extent[axis];low[axis]=a<low[axis]?a:low[axis];high[axis]=b>high[axis]?b:high[axis];}}
 }
 auto& queue=output.Visible;const auto capacity=queue.First?std::size_t(queue.End-queue.First):0;
 if(needed>capacity)foundation::Reallocate_Qwords(&queue,needed);
 // No throwing operations follow reservation. The render thread serializes
 // camera/grid changes with selection and consumption of this borrowed queue.
 queue.Last=queue.First;
 for(std::uint64_t i=0;i<count;++i){auto* patch=grid.Patches[int(i)];patch->Dirty=visible(*patch)?1:0;if(patch->Dirty)*queue.Last++=patch;}
 for(unsigned axis=0;axis<3;++axis){output.Bounds[axis]=needed?(high[axis]+low[axis])*.5f:0;output.Bounds[axis+3]=needed?std::fabs(high[axis]-low[axis])*.5f:0;}
 return needed;
}
void Rebuild_Terrain_Visibility_Grid(void* object){
 Build_Terrain_Renderer_Patches(object);
 auto& output=*static_cast<Terrain_Renderer_Visibility*>(object);output.Visible.Last=output.Visible.First;
 for(float& v:output.Bounds)v=0;
}
void Clear_Terrain_Visibility(void* object) noexcept{
 auto& output=*static_cast<Terrain_Renderer_Visibility*>(object);if(output.Visible.First)game_stl::Free_Storage(&output.Visible);else output.Visible={};
 for(float& v:output.Bounds)v=0;
}
}
