#include "terrain_renderer.hpp"
#include "terrain_frame.hpp"
#include "terrain_shadow_resources.hpp"
#include "terrain_visibility.hpp"
#include "terrain_rendering.hpp"
#include "terrain_baking.hpp"
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
std::uintptr_t Bake_Grid(void* p){return Bake_Terrain_Renderer_Textures(p);}
std::uint32_t Visibility(void* p,std::int32_t x,std::int32_t y){return Terrain_Patch_Visibility(p,x,y);}
const Terrain_Renderer_Methods Methods={
 Delete_Terrain_Renderer,Update_Terrain_Renderer_Frame,Submit_Terrain_With_Shared_Quality,Trace_Terrain_Grid,
 Update_Terrain_Renderer_Region,Update_All_Terrain_Renderer_Patches,Update_Terrain_Renderer_Patch,Refresh_Terrain_Renderer_Water,
 Bake_Grid,Visibility,Terrain_Uses_Reflection,Terrain_Uses_Refraction,
 Terrain_High_Quality_Water_From_Shared_Settings,Bake_Terrain_Renderer_Fourth_Patch
};
}
const Terrain_Renderer_Methods& Native_Terrain_Renderer_Methods()noexcept{return Methods;}
void* Construct_Terrain_Renderer(void* memory,void* source,const Effect_Load_Options& options,bool may_load){
 if(!memory||!source)throw std::invalid_argument("Missing terrain renderer owner/source");
 auto* owner=::new(memory)Terrain_Renderer;owner->Methods=&Methods;owner->Terrain=static_cast<Terrain_Query_Data*>(source);
 // The original initializes buffer IDs to -1 and their offsets to zero.
 for(auto& batch:owner->Batches){batch.Vertex_Start=0;batch.Index_Start=0;}
 try{
  Refresh_Terrain_Renderer_Shaders(owner,options,may_load);owner->Vertex_Format=0x782;
  Initialize_Terrain_Renderer_Tree(owner);Build_Terrain_Renderer_Grid(owner);Rebuild_Terrain_Visibility_Grid(owner);
 }catch(...){Destroy_Terrain_Renderer(owner);throw;}
 return owner;
}
Terrain_Renderer* Create_Terrain_Renderer(void* source,const Effect_Load_Options& options,bool may_load){
 auto* memory=foundation::Allocate(sizeof(Terrain_Renderer));
 try{return static_cast<Terrain_Renderer*>(Construct_Terrain_Renderer(memory,source,options,may_load));}
 catch(...){foundation::Deallocate_Sized(memory,sizeof(Terrain_Renderer));throw;}
}
std::uintptr_t Bake_Terrain_Renderer_Fourth_Patch(void* object){
 auto& owner=*static_cast<Terrain_Renderer*>(object);
 // Original18fe40 loads [renderer+20], then [array+18]: ordinal3, not0.
 if(owner.Patches.Count()<4)throw std::out_of_range("Terrain fourth-patch bake requires four patches");
 return Bake_Terrain_Patch_Texture(owner.Patches[3]);
}
}
