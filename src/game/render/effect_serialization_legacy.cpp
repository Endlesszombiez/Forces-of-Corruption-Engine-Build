#include "game/render/shader_quality.hpp"
// Shared quality remains image-backed; LOWRAM and flat-bump data are native.
#include "game/render/effect_serialization.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "core/hook.hpp"
#include <system_error>
namespace {
engine::graphics::Effect_Instance_Load_Options Options(){engine::graphics::Effect_Instance_Load_Options o;o.Shader={engine::graphics::Shader_Quality(),engine::graphics::Water_Quality()};o.May_Load=engine::graphics::Is_Render_Thread();engine::graphics::Apply_Instance_Texture_Policy(o);auto* manager=*engine::graphics::Asset_Manager_Storage();if(manager)o.Textures=&engine::graphics::Driver_Texture_Cache(manager);return o;}
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Effect instance load");}
}
namespace leaf {
void Load_Effect_Parameters_YY(void* p,void* r){Check(engine::graphics::Load_Effect_Instance(*static_cast<alD3dEffectInstance*>(p),*static_cast<ChunkReaderClass*>(r),Options()));}
void Read_Effect_Texture_YS(void* p,void* r){engine::graphics::Load_Serialized_Texture(*static_cast<alD3dEffectInstance*>(p),*static_cast<ChunkReaderClass*>(r),Options());}
}
namespace leaf_fs {void* Create_Object_60_With_Arg(std::uintptr_t input){alD3dEffectInstance* result=nullptr;Check(engine::graphics::Create_Loaded_Effect_Instance(*reinterpret_cast<ChunkReaderClass*>(input),Options(),&result));return result;}}
REIMPL_REPLACE(0x14018b310,leaf::Load_Effect_Parameters_YY);
REIMPL_REPLACE(0x14018be00,leaf::Read_Effect_Texture_YS);
REIMPL_REPLACE(0x14013e010,leaf_fs::Create_Object_60_With_Arg);
