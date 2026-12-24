#include "game/render/shader_quality.hpp"
// Shader and water quality use owned renderer configuration.
#include "model_loading.hpp"
#include "render_thread.hpp"
#include "texture_policy.hpp"
#include "asset_manager_state.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "core/hook.hpp"
namespace leaf {
bool Load_Renderable_Mesh_Worker_WK(void*,void*);
bool Load_Renderable_Mesh_WK(void* target,void* reader){
 // Existing asset/hierarchy callers construct unretained targets and consume
 // model names before renderer completion. Preserve their worker path until
 // that complete caller chain owns queued publication.
 if(!engine::graphics::Is_Render_Thread())return Load_Renderable_Mesh_Worker_WK(target,reader);
 engine::graphics::Model_Load_Options options;options.Material.Shader={engine::graphics::Shader_Quality(),engine::graphics::Water_Quality()};
 options.Material.May_Load=true;engine::graphics::Apply_Instance_Texture_Policy(options.Material);options.Low_Memory=engine::graphics::Low_Memory_Mode()!=0;
 if(auto* manager=*engine::graphics::Asset_Manager_Storage())options.Material.Textures=&engine::graphics::Driver_Texture_Cache(manager);
 return SUCCEEDED(engine::graphics::Load_Renderable_Mesh(target,*static_cast<ChunkReaderClass*>(reader),options));
}
}
REIMPL_REPLACE(0x14014c970,leaf::Load_Renderable_Mesh_WK);
