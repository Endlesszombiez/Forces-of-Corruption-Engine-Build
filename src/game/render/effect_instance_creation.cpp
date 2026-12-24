#include "game/render/effect_instance_creation.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "core/hook.hpp"
#include <memory>
#include <new>
#include <utility>
namespace engine::graphics {
HRESULT Bind_Instance_Effect(alD3dEffectInstance& target,alD3dEffect* effect) noexcept {
 if(!effect){const auto generation=target.Cached_Generation;target.Clear_Parameters();target.Set_Effect(nullptr);target.Cached_Generation=generation;return HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);}
 try {
  alD3dEffectInstance staged;staged.Set_Effect(effect);
  staged.Cached_Generation=effect->Generation();staged.Phase=effect->Phase;staged.Processing=effect->Processing;
  Create_Instance_Parameters(&staged,0);
  std::swap(target.Effect,staged.Effect);std::swap(target.Parameters,staged.Parameters);
  target.Cached_Generation=staged.Cached_Generation;target.Phase=staged.Phase;target.Processing=staged.Processing;
  return S_OK;
 }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Bind_Named_Effect_Instance(alD3dEffectInstance& target,const char* name,const Effect_Load_Options& options,bool may_load) noexcept {
 if(!name)return E_INVALIDARG;
 try{return Bind_Instance_Effect(target,Find_Engine_Effect(name,options,may_load));}
 catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Create_Named_Effect_Instance(const char* name,const Effect_Load_Options& options,bool may_load,alD3dEffectInstance** output) noexcept {
 if(!output)return E_POINTER;*output=nullptr;if(!name)return E_INVALIDARG;
 try {auto value=std::make_unique<alD3dEffectInstance>();auto status=Bind_Named_Effect_Instance(*value,name,options,may_load);if(FAILED(status))return status;*output=value.release();return S_OK;}
 catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
}
namespace leaf {
void* Create_Named_Effect_Instance(const char* name){
 auto value=std::make_unique<alD3dEffectInstance>();
 if(!Bind_Effect_By_Name_VX(value.get(),name))return nullptr;
 return value.release();
}
}
REIMPL_REPLACE(0x14013e0f0,leaf::Create_Named_Effect_Instance);
