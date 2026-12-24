#include "game/render/effect_globals.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/effect_state_manager.hpp"
#include "core/hook.hpp"
#include <memory>
#include <new>
namespace engine::graphics {
namespace {
struct Globals {
 alD3dEffect* Default=nullptr;alD3dEffect* Engine=nullptr;alD3dEffect* Alamo=nullptr;bool Ready=false;
 ~Globals(){Release_Alamo_Engine_Effect();Release_Global_Engine_Effect();Release_Default_Effect();}
};
Globals& State(){static Globals state;return state;}
void Assign(alD3dEffect*& slot,alD3dEffect* next) noexcept {if(slot==next)return;if(next)next->AddRef();auto* old=slot;slot=next;if(old)old->Release();}
HRESULT Attach(alD3dEffect* effect){using F=HRESULT(*)(void*,void*);return reinterpret_cast<F>((*reinterpret_cast<void***>(effect->Effect))[71])(effect->Effect,Effect_Manager());}
}
alD3dEffect* Default_Effect() noexcept{return State().Default;}
alD3dEffect* Global_Engine_Effect() noexcept{return State().Engine;}
alD3dEffect* Alamo_Engine_Effect() noexcept{return State().Alamo;}
bool Effects_Initialized() noexcept{return State().Ready;}
void Release_Default_Effect() noexcept{Assign(State().Default,nullptr);}
void Release_Global_Engine_Effect() noexcept{Assign(State().Engine,nullptr);}
void Release_Alamo_Engine_Effect() noexcept{Assign(State().Alamo,nullptr);}
alD3dEffect* Find_Engine_Effect(const char* name,const Effect_Load_Options& options,bool may_load){const auto key=Effect_Cache_Key(name);if(auto* found=Find_Cached_Effect(key.c_str()))return found;if(may_load){alD3dEffect* found=nullptr;Load_Cached_Effect_File(key.c_str(),".fx",options,&found);if(found)return found;Load_Cached_Effect_File(key.c_str(),".fxo",options,&found);if(found)return found;}return Default_Effect();}
HRESULT Initialize_Engine_Effects(const Effect_Load_Options& options) noexcept {
 if(State().Ready)return S_FALSE;
 auto status=Initialize_Effect_State_Manager();if(FAILED(status)){Shutdown_Engine_Effects();return status;}
 status=Initialize_Effect_Pool();if(FAILED(status)){Shutdown_Engine_Effects();return status;}
 try {
  std::unique_ptr<alD3dEffect> fallback(new alD3dEffect);
  status=Create_Solid_Color_Effect(fallback.get());if(FAILED(status)){Shutdown_Engine_Effects();return status;}
  status=Attach(fallback.get());if(FAILED(status)){Shutdown_Engine_Effects();return status;}
  Cache_Effect(fallback.get());auto* object=fallback.release();Assign(State().Default,object);
  Assign(State().Engine,Find_Engine_Effect("Engine\\Global",options,true));
  Assign(State().Alamo,Find_Engine_Effect("AlamoEngine",options,true));
  State().Ready=true;return S_OK;
 }catch(const std::bad_alloc&){Shutdown_Engine_Effects();return E_OUTOFMEMORY;}catch(...){Shutdown_Engine_Effects();return E_FAIL;}
}
std::uint32_t Shutdown_Engine_Effects() noexcept {
 Release_Default_Effect();Release_Global_Engine_Effect();Release_Alamo_Engine_Effect();
 Clear_Effect_Cache();Release_Effect_State_Manager();const auto result=Release_Effect_Pool();State().Ready=false;return result;
}
}
REIMPL_REPLACE(0x1407ebab0,engine::graphics::Release_Alamo_Engine_Effect);
REIMPL_REPLACE(0x1407ebad0,engine::graphics::Release_Global_Engine_Effect);
REIMPL_REPLACE(0x1407ebb70,engine::graphics::Release_Default_Effect);
namespace leaf {std::uint32_t Shutdown_D3d_Effects_PS(){return engine::graphics::Shutdown_Engine_Effects();}}
REIMPL_REPLACE(0x14018a110,leaf::Shutdown_D3d_Effects_PS);
