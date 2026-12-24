#include "game/render/terrain_overlay.hpp"
#include "game/render/terrain_spline.hpp"
#include "terrain_ribbon.hpp"
#include "terrain_submission.hpp"
#include "terrain_visibility.hpp"
#include "terrain_renderer_patches.hpp"
#include "terrain_renderer_resources.hpp"
#include "terrain_tasks.hpp"
#include "terrain_decal_tasks.hpp"
#include "render_features.hpp"
#include "render_references.hpp"
#include "render_state.hpp"
#include <stdexcept>
namespace engine::graphics {
namespace {
struct Terrain_Cloud_Source {std::byte Prefix[0xe0];void* Texture;};
struct Terrain_Submission_View {Camera_Geometry* Camera;std::byte Gap08[0x14];std::uint32_t Flags;};
static_assert(offsetof(Terrain_Cloud_Source,Texture)==0xe0&&offsetof(Terrain_Submission_View,Flags)==0x1c);
}
void Submit_Visible_Terrain(void* object,void* input,const Terrain_Submission_Options& options){
 if(!object||!input)throw std::invalid_argument("Missing terrain submission input");
 auto& grid=*static_cast<Terrain_Renderer_Patches*>(object);auto& view=*static_cast<Terrain_Submission_View*>(input);
 if(!grid.Terrain||!view.Camera)throw std::invalid_argument("Missing terrain submission source/camera");
 Set_Cloud_Texture(reinterpret_cast<Terrain_Cloud_Source*>(grid.Terrain)->Texture);
 const auto* cloud=reinterpret_cast<const float*>(static_cast<const std::byte*>(object)+0xd8);
 Set_Cloud_Texture_U(cloud);Set_Cloud_Texture_V(cloud+4);
 if(!Collect_Visible_Terrain_Patches(object,*view.Camera))return;
 Refresh_Terrain_Renderer_Effects(object,options.Water_Level);
 const auto flags=Terrain_Features();auto* bounds=static_cast<Terrain_Renderer_Visibility*>(object)->Bounds;
 if(flags.Ground)Queue_Terrain_Render_Task(input,object,bounds);
 if(!(view.Flags&6)){
  if(flags.Ribbons){Queue_Terrain_Spline_Task(input,object,bounds,3,Terrain_Spline_Surface_Only()!=0);Queue_Terrain_Ribbon_Task(input,object,bounds,Terrain_Ribbon_Debug()!=0,options.Shadow_Quality);}
  if(flags.Models)Queue_Terrain_Decal_Task(input,object,bounds,options.Shadow_Quality);
  if(flags.Shadows)Queue_Terrain_Shadow_Task(input,object,bounds,options.Shadow_Quality);
  if(flags.Overlay)Queue_Terrain_Overlay_Task(input,object,bounds);
  if(Terrain_Water_Query_Enabled()&&grid.Terrain->Water_Kind){Queue_Terrain_Water_Task(input,object,bounds);Queue_Terrain_Spline_Task(input,object,bounds,5,Terrain_Spline_Surface_Only()!=0);}
 }
}
}
