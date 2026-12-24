#include "game/render/primitive_effects.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/effect_techniques.hpp"
#include "game/render/texture_cache.hpp"
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {template<class F> F Slot(void* p,unsigned i){return reinterpret_cast<F>((*static_cast<void***>(p))[i]);}}
HRESULT Bind_Effect_Texture_Annotations(alD3dEffect& effect,Texture_Cache* textures) noexcept {
 try {
  if(!effect.Effect)return E_POINTER;
  for(int i=0;i<effect.Textures.Count;++i){
   auto* handle=reinterpret_cast<void*>(effect.Textures.Data[i].Value);Effect_Parameter_Description desc{};
   auto status=Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect.Effect,4)(effect.Effect,handle,&desc);if(FAILED(status))return status;
   const char* filename=nullptr;
   for(unsigned j=0;j<desc.Annotations;++j){
    auto* annotation=Slot<void*(*)(void*,void*,unsigned)>(effect.Effect,18)(effect.Effect,handle,j);Effect_Parameter_Description info{};
    status=Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect.Effect,4)(effect.Effect,annotation,&info);if(FAILED(status))return status;
    if(info.Name&&(_stricmp(info.Name,"texture_filename")==0||_stricmp(info.Name,"name")==0)){status=Slot<HRESULT(*)(void*,void*,const char**)>(effect.Effect,51)(effect.Effect,annotation,&filename);if(FAILED(status))return status;}
   }
   if(desc.Type!=5||!filename)continue;
   if(!textures)return E_POINTER;
   auto* texture=textures->Find_Load(filename,true,true,0);if(!texture||i>=effect.Textures.Count)continue;
   status=static_cast<HRESULT>(Set_Effect_Texture(&effect,i,texture));if(FAILED(status))return status;
  }return S_OK;
 }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
}
