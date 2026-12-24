#include "game/render/primitive_effects.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/primitive_drawing.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/texture_cache.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "core/hook.hpp"
#include <system_error>
namespace {
engine::graphics::Texture_Cache* Textures(){auto* manager=*engine::graphics::Asset_Manager_Storage();return manager?&engine::graphics::Driver_Texture_Cache(manager):nullptr;}
HRESULT Find(const char* name,void*,alD3dEffect** out){auto key=engine::graphics::Effect_Cache_Key(name);*out=engine::graphics::Find_Cached_Effect(key.c_str());if(!*out)*out=engine::graphics::Is_Render_Thread()?static_cast<alD3dEffect*>(leaf::Find_Shader_By_Name_VV(name)):engine::graphics::Default_Effect();return *out?S_OK:HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);}
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Primitive renderer effects");}
}
namespace leaf {
std::uint32_t Initialize_Primitive_Rendering_YV(){engine::graphics::Initialize_Primitive_Buffers();Check(engine::graphics::Initialize_Primitive_Effects(Find,nullptr,Textures()));return 0;}
std::uint64_t Destroy_Primitive_Renderer_Resources_OX(){engine::graphics::Release_Primitive_Buffers();engine::graphics::Release_Shared_Vertex_32();engine::graphics::Release_Primitive_Effects();engine::graphics::Reset_Postprocess_History();return 0;}
void Bind_Effect_Textures_YS(void* self){Check(engine::graphics::Bind_Effect_Texture_Annotations(*static_cast<alD3dEffect*>(self),Textures()));}
std::uintptr_t Set_Radial_Blur_TB(float blend,float radial){return engine::graphics::Set_Primitive_Motion_Blur(blend,radial);}
}
REIMPL_REPLACE(0x14017e1a0,leaf::Initialize_Primitive_Rendering_YV);
REIMPL_REPLACE(0x14017e8a0,leaf::Destroy_Primitive_Renderer_Resources_OX);
REIMPL_REPLACE(0x1401afd40,leaf::Bind_Effect_Textures_YS);
REIMPL_REPLACE(0x140181bd0,leaf::Set_Radial_Blur_TB);
namespace {void Exit_0(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Bloom);}}
REIMPL_REPLACE(0x1407eb640,Exit_0);
namespace {void Exit_1(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Depth_Sprite_Additive);}}
REIMPL_REPLACE(0x1407eb6b0,Exit_1);
namespace {void Exit_2(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Depth_Sprite_Alpha);}}
REIMPL_REPLACE(0x1407eb6d0,Exit_2);
namespace {void Exit_3(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Depth_Sprite_Modulate);}}
REIMPL_REPLACE(0x1407eb6f0,Exit_3);
namespace {void Exit_4(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Global);}}
REIMPL_REPLACE(0x1407eb750,Exit_4);
namespace {void Exit_5(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Scene_Heat);}}
REIMPL_REPLACE(0x1407eb770,Exit_5);
namespace {void Exit_6(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Motion_Blur);}}
REIMPL_REPLACE(0x1407eb7b0,Exit_6);
namespace {void Exit_7(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Additive);}}
REIMPL_REPLACE(0x1407eb7f0,Exit_7);
namespace {void Exit_8(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Alpha);}}
REIMPL_REPLACE(0x1407eb810,Exit_8);
namespace {void Exit_9(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Alpha_Scanlines);}}
REIMPL_REPLACE(0x1407eb830,Exit_9);
namespace {void Exit_10(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Decal_Bump_Alpha);}}
REIMPL_REPLACE(0x1407eb850,Exit_10);
namespace {void Exit_11(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Diffuse_Alpha);}}
REIMPL_REPLACE(0x1407eb870,Exit_11);
namespace {void Exit_12(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Heat);}}
REIMPL_REPLACE(0x1407eb890,Exit_12);
namespace {void Exit_13(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Modulate);}}
REIMPL_REPLACE(0x1407eb8b0,Exit_13);
namespace {void Exit_14(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Opaque);}}
REIMPL_REPLACE(0x1407eb8d0,Exit_14);
namespace {void Exit_15(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Particle_Bump_Alpha);}}
REIMPL_REPLACE(0x1407eb8f0,Exit_15);
namespace {void Exit_16(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Stencil_Darken_To_Alpha);}}
REIMPL_REPLACE(0x1407eb9d0,Exit_16);
namespace {void Exit_17(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Stencil_Darken_Blur);}}
REIMPL_REPLACE(0x1407eb9f0,Exit_17);
namespace {void Exit_18(){engine::graphics::Release_Primitive_Effect(engine::graphics::Primitive_Effect::Stencil_Darken);}}
REIMPL_REPLACE(0x1407eba10,Exit_18);
REIMPL_REPLACE(0x1407eb910,engine::graphics::Release_Phase_Effects);
REIMPL_REPLACE(0x1407eb5b0,engine::graphics::Clear_Primitive_Render_Queue);
