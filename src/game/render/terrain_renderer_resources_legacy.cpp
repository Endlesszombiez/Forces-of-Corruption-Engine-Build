#include "game/render/shader_quality.hpp"
#include <stdexcept>
#include "terrain_loading.hpp"
#include "terrain_source.hpp"
#include "terrain_material.hpp"
#include "texture_policy.hpp"
// Terrain uses the shared owned shader and water quality settings.
#include "terrain_renderer_resources.hpp"
#include "terrain_renderer.hpp"
#include "terrain_source_grid.hpp"
#include "game/threading/thread_identity.hpp"
#include "terrain_submission.hpp"
#include "terrain_rendering.hpp"
#include "terrain_shadow_resources.hpp"
#include "terrain_decal_tasks.hpp"
#include "terrain_ribbon.hpp"
#include "render_features.hpp"
#include "render_thread.hpp"
#include "core/hook.hpp"
namespace {
engine::graphics::Effect_Load_Options Shared_Terrain_Quality(){return {engine::graphics::Shader_Quality(),engine::graphics::Water_Quality()};}
}
namespace engine::graphics {
bool Load_Terrain_Section_With_Shared_Quality(void* self,ChunkReaderClass& reader){return Load_Terrain_Section(*static_cast<Terrain_Source*>(self),reader,Terrain_Material_Textures(),Shared_Terrain_Quality(),Low_Memory_Mode()!=0);}
void Complete_Terrain_Load_With_Shared_Quality(void* self){if(!Complete_Terrain_Load(*static_cast<Terrain_Source*>(self),Shared_Terrain_Quality()))throw std::runtime_error("Terrain baking failed");}
void* Create_Terrain_Renderer_With_Shared_Quality(void* terrain){return Create_Terrain_Renderer(terrain,Shared_Terrain_Quality(),Is_Render_Thread());}
Terrain_Renderer* Rebuild_Terrain_Source_Renderer_With_Shared_Quality(void* terrain){return Rebuild_Terrain_Source_Renderer(terrain,Shared_Terrain_Quality(),Is_Render_Thread());}
std::uintptr_t Resize_Terrain_Source_Grid_With_Shared_Quality(void* self,std::int32_t x,std::int32_t y){const bool rebuild=GetCurrentThreadId()==*engine::threading::Main_Id_Storage();return Resize_Terrain_Source_Grid(self,x,y,rebuild?Shared_Terrain_Quality():Effect_Load_Options{},Is_Render_Thread(),rebuild);}
void* Construct_Terrain_Renderer_With_Shared_Quality(void* self,void* terrain){return Construct_Terrain_Renderer(self,terrain,Shared_Terrain_Quality(),Is_Render_Thread());}
void Submit_Terrain_With_Shared_Quality(void* self,void* input){
 const auto quality=((Terrain_Features().Shadows&&(Shadow_Source_Requires_Quality(self)||Render_Features().Stencil))||(Terrain_Features().Models&&Decal_Source_Requires_Quality(self))||(Terrain_Features().Ribbons&&Ribbon_Source_Requires_Quality(self)))?engine::graphics::Shader_Quality():1;
 Submit_Visible_Terrain(self,input,{quality,engine::graphics::Water_Quality()});
}
bool Terrain_High_Quality_Water_From_Shared_Settings(void* self){
 const auto* owner=static_cast<const Terrain_Renderer*>(self);
 return owner->Terrain->Water_Kind==1&&Terrain_High_Quality_Water(self,engine::graphics::Water_Quality());
}
}
namespace leaf {
void Refresh_Terrain_Shader_Set_VZ(void* self){engine::graphics::Refresh_Terrain_Renderer_Shaders(self,Shared_Terrain_Quality(),engine::graphics::Is_Render_Thread());}
void Refresh_Terrain_Effects_PQ(void* self){engine::graphics::Refresh_Terrain_Renderer_Effects(self,engine::graphics::Water_Quality());}
}
REIMPL_REPLACE(0x14018fe80,leaf::Refresh_Terrain_Shader_Set_VZ);
REIMPL_REPLACE(0x140190070,leaf::Refresh_Terrain_Effects_PQ);
