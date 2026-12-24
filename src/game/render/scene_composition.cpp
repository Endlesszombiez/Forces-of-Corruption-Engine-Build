#include "game/render/scene_composition.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/render/render_target.hpp"
#include "game/render/texture.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include <wrl/client.h>
#include <utility>
namespace engine::graphics {
namespace {
template<class F> F Slot(void* p,unsigned i){return reinterpret_cast<F>((*static_cast<void***>(p))[i]);}
HRESULT Float(alD3dEffect& e,const char* name,float value){return Slot<HRESULT(*)(void*,const char*,float)>(e.Effect,30)(e.Effect,name,value);}
HRESULT Texture(alD3dEffect& e,const char* name,alD3dTexture* texture){return Slot<HRESULT(*)(void*,const char*,void*)>(e.Effect,52)(e.Effect,name,texture?texture->Native_Texture():nullptr);}
struct Effect_Run {
 alD3dEffect& Effect;bool Active=false,Pass=false;
 explicit Effect_Run(alD3dEffect& effect):Effect(effect){}
 HRESULT Begin(){unsigned count=0;auto hr=Begin_Effect_Rendering(&Effect,nullptr,nullptr,&count);Active=SUCCEEDED(hr);return hr;}
 HRESULT Begin_Pass(unsigned index){auto hr=Begin_Effect_Pass(&Effect,index);Pass=SUCCEEDED(hr);return hr;}
 HRESULT End_Pass(){Pass=false;return End_Effect_Pass(&Effect);}
 HRESULT End(){Active=false;return End_Effect_Rendering(&Effect);}
 ~Effect_Run(){if(Pass)End_Pass();if(Active)End();}
};
struct Target_Run {
 alD3dRenderTarget* Target=nullptr;
 HRESULT Bind(alD3dRenderTarget* p){auto hr=p->Bind(0,0);if(SUCCEEDED(hr))Target=p;return hr;}
 HRESULT Unbind(){auto* p=std::exchange(Target,nullptr);return p->Unbind();}
 ~Target_Run(){if(Target)Target->Unbind();}
};
struct Depth_Run {
 Microsoft::WRL::ComPtr<IDirect3DSurface9> Saved;bool Detached=false;
 HRESULT Detach(){auto hr=Device()->GetDepthStencilSurface(&Saved);if(FAILED(hr)&&hr!=D3DERR_NOTFOUND)return hr;hr=Device()->SetDepthStencilSurface(nullptr);Detached=SUCCEEDED(hr);return hr;}
 HRESULT Restore(){auto hr=Device()->SetDepthStencilSurface(Saved.Get());if(SUCCEEDED(hr))Detached=false;return hr;}
 ~Depth_Run(){if(Detached)Restore();}
};
bool Ready(alD3dEffect* e){return Device()&&e&&e->Effect&&e->Technique;}
bool Ready(alD3dRenderTarget* t){return t&&t->Texture&&t->Texture->Native_Texture();}
}
HRESULT Compose_Bloom(const Bloom_Settings& settings,int iterations) noexcept {
 auto* effect=Get_Primitive_Effect(Primitive_Effect::Bloom);auto& r=Postprocess().Resources;
 if(!Ready(effect)||effect->Visible_Passes<3||!Ready(r.Targets[0])||!Ready(r.Targets[3])||!Ready(r.Targets[4])||!r.Vertices||!r.Declaration)return D3DERR_INVALIDCALL;
 Depth_Run depth;auto hr=depth.Detach();if(FAILED(hr))return hr;
 Effect_Run run(*effect);Target_Run target;
 hr=target.Bind(r.Targets[3]);if(FAILED(hr))return hr;
 hr=Texture(*effect,"SceneTexture",r.Targets[0]->Texture);if(FAILED(hr))return hr;
 hr=Float(*effect,"BloomStrength",settings.Strength);if(FAILED(hr))return hr;
 hr=Float(*effect,"BloomCutoff",settings.Cutoff);if(FAILED(hr))return hr;
 hr=Float(*effect,"BloomSize",settings.Size);if(FAILED(hr))return hr;
 hr=run.Begin();if(FAILED(hr))return hr;hr=run.Begin_Pass(0);if(FAILED(hr))return hr;
 hr=static_cast<HRESULT>(Draw_Postprocess_Quad());if(FAILED(hr))return hr;
 hr=run.End_Pass();if(FAILED(hr))return hr;hr=target.Unbind();if(FAILED(hr))return hr;
 hr=run.Begin_Pass(1);if(FAILED(hr))return hr;
 unsigned source=3,destination=4,last=3;
 for(int i=0;i<iterations;++i){
  hr=target.Bind(r.Targets[destination]);if(FAILED(hr))return hr;
  hr=Float(*effect,"BloomIteration",static_cast<float>(i));if(FAILED(hr))return hr;
  hr=Texture(*effect,"SceneTexture",r.Targets[source]->Texture);if(FAILED(hr))return hr;
  hr=Slot<HRESULT(*)(void*)>(effect->Effect,65)(effect->Effect);if(FAILED(hr))return hr;
  hr=static_cast<HRESULT>(Draw_Postprocess_Quad());if(FAILED(hr))return hr;
  hr=target.Unbind();if(FAILED(hr))return hr;last=destination;std::swap(source,destination);
 }
 hr=run.End_Pass();if(FAILED(hr))return hr;hr=depth.Restore();if(FAILED(hr))return hr;
 hr=Device()->Clear(0,nullptr,D3DCLEAR_ZBUFFER|D3DCLEAR_STENCIL,0,1.f,0);if(FAILED(hr))return hr;
 hr=run.End();if(FAILED(hr))return hr;hr=run.Begin();if(FAILED(hr))return hr;
 hr=Texture(*effect,"SceneTexture",r.Targets[last]->Texture);if(FAILED(hr))return hr;
 hr=run.Begin_Pass(2);if(FAILED(hr))return hr;hr=static_cast<HRESULT>(Draw_Postprocess_Quad());if(FAILED(hr))return hr;
 hr=run.End_Pass();if(FAILED(hr))return hr;return run.End();
}
HRESULT Compose_Distortion() noexcept {
 auto* effect=Get_Primitive_Effect(Primitive_Effect::Scene_Heat);auto& r=Postprocess().Resources;
 if(!Ready(effect)||effect->Visible_Passes<1||!Ready(r.Targets[0])||!Ready(r.Targets[1])||!r.Vertices||!r.Declaration)return D3DERR_INVALIDCALL;
 auto hr=static_cast<HRESULT>(leaf::Copy_Render_Target_To_Back_Buffer_PY(r.Targets[1],0));if(FAILED(hr))return hr;
 hr=Texture(*effect,"SceneTexture",r.Targets[0]->Texture);if(FAILED(hr))return hr;
 hr=Texture(*effect,"DistortionTexture",r.Targets[1]->Texture);if(FAILED(hr))return hr;
 Effect_Run run(*effect);hr=run.Begin();if(FAILED(hr))return hr;hr=run.Begin_Pass(0);if(FAILED(hr))return hr;
 hr=static_cast<HRESULT>(Draw_Postprocess_Quad());if(FAILED(hr))return hr;
 hr=run.End_Pass();if(FAILED(hr))return hr;return run.End();
}
}
