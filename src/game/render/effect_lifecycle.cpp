#include "effect_lifecycle.hpp"
#include "effect_object.hpp"
#include "game/profile/enhancements.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "effect_bindings.hpp"
#include "effect_state_manager.hpp"
#include "effect_parameters.hpp"
#include "effect_techniques.hpp"
#include "effect_records.hpp"
#include "render_state.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "display_enumeration.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include <utility>
#include <new>
#include "transform_state.hpp"
namespace engine::graphics {
namespace {
std::uint8_t fog_enable=0;
// Only override trilinear world passes. Restore both states before D3DX
// releases a pass so the shared sampler cache and the device stay in sync.
struct FilterScope {
    void* Owner=nullptr;
    DWORD Max[4]{};
    unsigned Mask=0;
};
thread_local FilterScope filters;
void Restore_Filter(void* owner) noexcept {
    if (filters.Owner!=owner) return;
    for (unsigned i=0;i<4;++i) if (filters.Mask&(1u<<i)) {
        leaf::Cache_Sampler_State_MF(i,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
        leaf::Cache_Sampler_State_MF(i,D3DSAMP_MAXANISOTROPY,filters.Max[i]);
    }
    filters={};
}
void Filter_World(void* owner) noexcept {
    if (filters.Owner || !enhancements::Enabled(enhancements::Feature::Filtering)) return;
    const char* base=static_cast<alD3dEffect*>(owner)->Name.c_str();
    for (const char* p=base;*p;++p) if (*p=='/' || *p=='\\') base=p+1;
    const auto length=std::strcspn(base,".");
    unsigned material=0;
    bool world=false;
    for (const auto* n:{"MeshBumpColorize","MeshGlossColorize","MeshGloss","RSkinGlossColorize",
                         "RSkinGloss","RSkinBumpColorize","TerrainRenderBump","TerrainRenderBumpDual",
                         "TerrainMeshBump","TerrainMeshGloss","Planet"}) {
        if (std::strlen(n)==length && !_strnicmp(n,base,length)) {world=true;break;}
        ++material;
    }
    if (!world) return;
    auto* d=Device();
    static thread_local IDirect3DDevice9* last=nullptr;
    static thread_local DWORD limit=0;
    if (last!=d) {
        D3DCAPS9 caps{};
        if (!d || FAILED(d->GetDeviceCaps(&caps))) return;
        limit=(caps.TextureFilterCaps&D3DPTFILTERCAPS_MINFANISOTROPIC)?caps.MaxAnisotropy:0;
        last=d;
    }
    const auto value=std::min(limit,DWORD(enhancements::Applied().Filtering));
    if (value<2) return;
    for (unsigned i=0;i<4;++i) {
        auto* states=Device_Cache_Field<DWORD,0x4e0>()+16*i;
        if (states[D3DSAMP_MINFILTER]!=D3DTEXF_LINEAR || states[D3DSAMP_MIPFILTER]!=D3DTEXF_LINEAR ||
            states[D3DSAMP_ADDRESSU]!=D3DTADDRESS_WRAP || states[D3DSAMP_ADDRESSV]!=D3DTADDRESS_WRAP) continue;
        DWORD old=states[D3DSAMP_MAXANISOTROPY];
        if ((!old || old>limit) && FAILED(d->GetSamplerState(i,D3DSAMP_MAXANISOTROPY,&old))) continue;
        filters.Owner=owner;
        filters.Max[i]=old;
        filters.Mask|=1u<<i;
        leaf::Cache_Sampler_State_MF(i,D3DSAMP_MAXANISOTROPY,value);
        leaf::Cache_Sampler_State_MF(i,D3DSAMP_MINFILTER,D3DTEXF_ANISOTROPIC);
        static thread_local DWORD reported[16]{};
        if (reported[material]!=value) {
            std::fprintf(stderr,"World filtering: %lux effect=%s stage=%u\n",value,base,i);
            reported[material]=value;
        }
    }
}
template<class T> T& Field(void* owner,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(owner)+offset);}
template<class Fn> Fn Slot(void* object,unsigned index){return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);}
void Keep_Failure(HRESULT& result,HRESULT next) noexcept {if(SUCCEEDED(result)&&FAILED(next))result=next;}
bool Software_Override(void* owner) noexcept {return Field<int>(owner,0x88)!=0&&*Device_Info_Field<std::uint16_t,0xc4>()<0x101;}
void Clear_Preparation(void* owner) noexcept {Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);}
}
std::uint8_t Fog_Enable() noexcept {return fog_enable;}
std::uintptr_t Set_Fog_Enable(std::uint8_t enabled) noexcept {
    fog_enable=enabled;
    if(!Device())return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);
    return Set_Render_State(D3DRS_FOGENABLE,enabled);
}
HRESULT Begin_Effect_Rendering(void* owner,void* context_a,void* context_b,unsigned* passes) noexcept {
    if(!passes)return E_POINTER;*passes=0;if(!owner)return E_POINTER;
    Field<std::uint8_t>(owner,0xb0)=Fog_Enable();if(!Field<void*>(owner,0x70))return S_OK;
    auto* effect=Field<void*>(owner,0x68);auto* device=Device();if(!effect||!device)return D3DERR_INVALIDCALL;
    // D3DX pass state changes must pass through the engine caches; otherwise
    // restoring fog/software bindings can be skipped against stale cache data.
    // Cleanup must not be the first user of allocation-backed transform state.
    // Initialize it before changing software processing or beginning D3DX.
    HRESULT setup;
    try {(void)Transforms();setup=Initialize_Effect_State_Manager();}
    catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
    catch(...){return E_FAIL;}
    if(FAILED(setup))return setup;
    setup=Slot<HRESULT(*)(void*,void*)>(effect,71)(effect,Effect_Manager());if(FAILED(setup))return setup;
    const auto override=Software_Override(owner);
    const BOOL previous=override ? device->GetSoftwareVertexProcessing() : FALSE;
    if(override){const auto hr=device->SetSoftwareVertexProcessing(TRUE);if(FAILED(hr))return hr;}
    const auto rollback=[&](){if(override)device->SetSoftwareVertexProcessing(previous);};
    if(!*Alternate_Effect_Bindings_Storage()){
        HRESULT hr;
        try {hr=Apply_Effect_Bindings(owner,context_a,context_b);}
        catch(const std::bad_alloc&){rollback();return E_OUTOFMEMORY;}
        catch(...){rollback();return E_FAIL;}
        if(FAILED(hr)){rollback();return hr;}
    }
    unsigned actual=0;const auto status=Slot<HRESULT(*)(void*,unsigned*,DWORD)>(effect,63)(effect,&actual,1);
    if(FAILED(status)){rollback();return status;}
    const auto visible=Field<unsigned>(owner,0x9c);
    if(visible>actual){Slot<HRESULT(*)(void*)>(effect,67)(effect);rollback();return E_FAIL;}
    *passes=visible;return S_OK;
}
HRESULT Begin_Effect_Pass(void* owner,unsigned pass) noexcept {
    if(!owner)return E_POINTER;if(!Field<void*>(owner,0x70))return S_OK;
    auto* effect=Field<void*>(owner,0x68);
    const auto hr=effect?Slot<HRESULT(*)(void*,unsigned)>(effect,64)(effect,pass):D3DERR_INVALIDCALL;
    if (SUCCEEDED(hr)) Filter_World(owner);
    return hr;
}
HRESULT End_Effect_Pass(void* owner) noexcept {
    Restore_Filter(owner);
    if(!owner)return E_POINTER;if(!Field<void*>(owner,0x70))return S_OK;
    auto* effect=Field<void*>(owner,0x68);return effect?Slot<HRESULT(*)(void*)>(effect,66)(effect):D3DERR_INVALIDCALL;
}
HRESULT End_Effect_Rendering(void* owner) noexcept {
    Restore_Filter(owner);
    if(!owner)return E_POINTER;if(!Field<void*>(owner,0x70))return S_OK;
    auto* effect=Field<void*>(owner,0x68);auto* device=Device();if(!effect||!device)return D3DERR_INVALIDCALL;
    HRESULT status=S_OK;const auto cleanup=Field<int>(owner,0xa0);
    if(cleanup!=-1){const auto hr=Slot<HRESULT(*)(void*,unsigned)>(effect,64)(effect,static_cast<unsigned>(cleanup));Keep_Failure(status,hr);if(SUCCEEDED(hr))Keep_Failure(status,Slot<HRESULT(*)(void*)>(effect,66)(effect));}
    Keep_Failure(status,Slot<HRESULT(*)(void*)>(effect,67)(effect));
    if(Software_Override(owner)){Keep_Failure(status,static_cast<HRESULT>(leaf::Set_Current_And_Notify(nullptr)));Keep_Failure(status,device->SetSoftwareVertexProcessing(FALSE));}
    Keep_Failure(status,static_cast<HRESULT>(Set_Fog_Enable(Field<std::uint8_t>(owner,0xb0))));
    try {Keep_Failure(status,static_cast<HRESULT>(leaf::Set_Mode_And_Notify_Global()));}
    catch(const std::bad_alloc&){Keep_Failure(status,E_OUTOFMEMORY);}
    catch(...){Keep_Failure(status,E_FAIL);}
    return status;
}
HRESULT Lose_Effect_Device(void* owner) noexcept {
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);auto& textures=Field<Effect_Texture_Vector>(owner,0x150);HRESULT status=S_OK;
    for(int index=0;index<textures.Count;++index){auto& item=textures.Data[index];
        if(auto* reference=std::exchange(item.Reference,nullptr))Slot<std::uint32_t(*)(void*)>(reference,1)(reference);
        if(effect)Keep_Failure(status,Slot<HRESULT(*)(void*,void*,void*)>(effect,52)(effect,reinterpret_cast<void*>(item.Value),nullptr));
    }
    if(effect)Keep_Failure(status,Slot<HRESULT(*)(void*)>(effect,69)(effect));return status;
}
HRESULT Restore_Effect_Device(void* owner,int maximum,int water_level) noexcept {
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);if(!effect)return S_OK;
    auto status=Slot<HRESULT(*)(void*)>(effect,70)(effect);
    if(SUCCEEDED(status))status=Cache_Effect_Parameters(owner);
    if(SUCCEEDED(status))status=Select_Effect_Technique(owner,maximum,water_level);
    if(FAILED(status))Clear_Preparation(owner);return status;
}
REIMPL_REPLACE(0x140196a60,engine::graphics::Fog_Enable);
}
namespace leaf {
std::uint32_t Begin_D3d_Effect_TE(void* self,void* a,void* b){unsigned passes=0;return SUCCEEDED(engine::graphics::Begin_Effect_Rendering(self,a,b,&passes))?passes:0;}
REIMPL_REPLACE(0x1401ae470,leaf::Begin_D3d_Effect_TE);
std::int32_t alD3dEffect_Begin_Pass_LW(void* self,std::uint32_t pass){return engine::graphics::Begin_Effect_Pass(self,pass);}
REIMPL_REPLACE(0x1401ae520,leaf::alD3dEffect_Begin_Pass_LW);
std::int32_t alD3dEffect_End_Pass_LW(void* self){return engine::graphics::End_Effect_Pass(self);}
REIMPL_REPLACE(0x1401ae540,leaf::alD3dEffect_End_Pass_LW);
std::uintptr_t Restore_Render_State_TD(void* self){return static_cast<std::uint32_t>(engine::graphics::End_Effect_Rendering(self));}
REIMPL_REPLACE(0x1401ae560,leaf::Restore_Render_State_TD);
bool alD3dEffect_On_Lost_Device_MQ(void* resource){return engine::graphics::Lose_Effect_Device(static_cast<std::byte*>(resource)-0x30)==S_OK;}
REIMPL_REPLACE(0x1401ae640,leaf::alD3dEffect_On_Lost_Device_MQ);
std::uintptr_t Set_Render_State_28_SE(std::uint8_t enabled){return engine::graphics::Set_Fog_Enable(enabled);}
REIMPL_REPLACE(0x140196a40,leaf::Set_Render_State_28_SE);
}
