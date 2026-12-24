#include "game/render/shader_quality.hpp"
// Shader quality and effect lifetime storage are owned; water quality remains image-backed.
#include "game/render/effect_globals.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "core/hook.hpp"
#include <system_error>
namespace {
engine::graphics::Effect_Load_Options Quality(){return {engine::graphics::Shader_Quality(),engine::graphics::Water_Quality()};}
alD3dEffect* Default(){return engine::graphics::Default_Effect();}
}
namespace leaf {
void* Load_Shader_File_VD(const char* name,const char* extension){alD3dEffect* result=nullptr;engine::graphics::Load_Cached_Effect_File(name,extension,Quality(),&result);return result;}
void* Find_Shader_By_Name_VV(const char* name){return engine::graphics::Find_Engine_Effect(name,Quality(),engine::graphics::Is_Render_Thread());}
void Initialize_Global_Effects_WA(){const auto status=engine::graphics::Initialize_Engine_Effects(Quality());if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Engine effect initialization");}
void Reload_Shaders_VD(std::uint8_t force){engine::graphics::Reload_Cached_Effect_Files(force!=0,Default(),Quality());}
void Reload_Active_Effects_WK(){if(!engine::graphics::Effects_Initialized())return;engine::graphics::Reload_All_Cached_Effects(Default(),engine::graphics::Global_Engine_Effect(),Quality());}
}
REIMPL_REPLACE(0x14018ada0,leaf::Load_Shader_File_VD);
REIMPL_REPLACE(0x14018a220,leaf::Find_Shader_By_Name_VV);
REIMPL_REPLACE(0x14018a530,leaf::Reload_Shaders_VD);
REIMPL_REPLACE(0x14018a730,leaf::Reload_Active_Effects_WK);
REIMPL_REPLACE(0x140189fa0,leaf::Initialize_Global_Effects_WA);
