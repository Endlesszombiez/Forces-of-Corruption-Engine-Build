// Load misses on the render thread retain the shared quality boundary.
#include "game/render/effect_instance_creation.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "core/hook.hpp"
#include <new>
#include <system_error>
namespace leaf {
bool Bind_Effect_By_Name_VX(void* self,const char* name){
 if(!self||!name)return false;
 // A cached effect needs no policy reads or original-image access. A render-thread
 // miss continues through the existing shared-quality loader; workers use fallback.
 auto* effect=engine::graphics::Find_Cached_Effect(engine::graphics::Effect_Cache_Key(name).c_str());
 if(!effect)effect=engine::graphics::Is_Render_Thread()?static_cast<alD3dEffect*>(Find_Shader_By_Name_VV(name)):engine::graphics::Default_Effect();
 auto status=engine::graphics::Bind_Instance_Effect(*static_cast<alD3dEffectInstance*>(self),effect);
 if(status==HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND))return false;
 if(status==E_OUTOFMEMORY)throw std::bad_alloc();
 if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Bind effect instance");
 return true;
}
}
REIMPL_REPLACE(0x14018b4d0,leaf::Bind_Effect_By_Name_VX);
