#include <d3d9.h>
#include "primitive_program_session.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/render_features.hpp"
#include "game/render/render_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/effect_parameters.hpp"
#include <cstring>
#include <iterator>
#include <new>
#include <utility>
namespace engine::graphics {
namespace {
constexpr const char* names[]={
 "Engine\\PrimOpaque",
 "Engine\\PrimAdditive",
 "Engine\\PrimAlpha",
 "Engine\\PrimModulate",
 "Engine\\PrimDepthSpriteAdditive",
 "Engine\\PrimDepthSpriteAlpha",
 "Engine\\PrimDepthSpriteModulate",
 "Engine\\StencilDarken",
 "Engine\\StencilDarkenToAlpha",
 "Engine\\StencilDarkenFinalBlur",
 "Engine\\PrimDiffuseAlpha",
 "Engine\\PrimHeat",
 "Engine\\PrimParticleBumpAlpha",
 "Engine\\PrimDecalBumpAlpha",
 "Engine\\PrimAlphaScanlines",
 "Engine\\Global",
 "Engine\\SceneBloom",
 "Engine\\SceneHeat",
 "Engine\\FrameEffectFakeMotionBlur"};
constexpr const char* phases[]={
 "Engine\\PhaseTerrain",
 nullptr,
 "Engine\\PhaseFissure",
 "Engine\\PhaseOpaque",
 "Engine\\PhaseOccluded",
 "Engine\\PhaseOpaque",
 "Engine\\PhaseShadow",
 "Engine\\PhaseWater",
 "Engine\\PhaseTransparent",
 nullptr,
 "Engine\\PhaseBloom",
 "Engine\\PhaseHeat"};
struct Effect_Set {
 alD3dEffect* Named[static_cast<unsigned>(Primitive_Effect::Count)]{};
 alD3dEffect* Phase[12]{};
 ~Effect_Set(){Clear();}
 void Clear() noexcept {for(auto*& p:Named)if(auto* old=std::exchange(p,nullptr))old->Release();for(auto*& p:Phase)if(auto* old=std::exchange(p,nullptr))old->Release();}
};
struct State {
 Effect_Set Effects;game_stl::Vector<void*> Queue{};
 ~State(){if(Queue.First)game_stl::Free_Storage(&Queue);}
};
State& Owned(){static State value;return value;}
void Reserve_Queue(){auto& v=Owned().Queue;const auto capacity=v.First?v.End-v.First:0;if(capacity>=1000)return;
 auto** data=static_cast<void**>(game_stl::Allocate_Bytes(1000*sizeof(void*)));const auto size=v.First?v.Last-v.First:0;
 if(size)std::memcpy(data,v.First,size*sizeof(void*));if(v.First)game_stl::Free_Storage(&v);v={data,data+size,data+1000};}
struct Options {const Effect_Load_Options& Load;bool May_Load;};
HRESULT Find(const char* name,void* context,alD3dEffect** out){auto& o=*static_cast<Options*>(context);*out=Find_Engine_Effect(name,o.Load,o.May_Load);return *out?S_OK:HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);}
}
const char* Primitive_Effect_Name(Primitive_Effect kind) noexcept {const auto i=static_cast<unsigned>(kind);return i<std::size(names)?names[i]:nullptr;}
const char* Phase_Effect_Name(unsigned i) noexcept {return i<12?phases[i]:nullptr;}
alD3dEffect* Get_Primitive_Effect(Primitive_Effect kind) noexcept {return *static_cast<alD3dEffect**>(Primitive_Effect_Storage(kind));}
void* Primitive_Effect_Storage(Primitive_Effect kind) noexcept {return &Owned().Effects.Named[static_cast<unsigned>(kind)];}
void* Phase_Effect_Storage() noexcept {return Owned().Effects.Phase;}
game_stl::Vector<void*>& Primitive_Render_Queue() noexcept {return Owned().Queue;}
HRESULT Initialize_Primitive_Effects(Primitive_Effect_Factory find,void* context,Texture_Cache* textures) noexcept {
 if(!find)return E_POINTER;
 try {
  Effect_Set staged;
  for(unsigned i=0;i<std::size(names);++i){
   // The phase table was initialized between Global and SceneBloom.
   if(i==static_cast<unsigned>(Primitive_Effect::Bloom))for(unsigned p=0;p<12;++p)if(phases[p]){alD3dEffect* effect=nullptr;auto hr=find(phases[p],context,&effect);if(FAILED(hr))return hr;if(!effect)return E_FAIL;effect->AddRef();staged.Phase[p]=effect;}
   alD3dEffect* effect=nullptr;auto hr=find(names[i],context,&effect);if(FAILED(hr))return hr;if(!effect)return E_FAIL;effect->AddRef();staged.Named[i]=effect;
   if(i==static_cast<unsigned>(Primitive_Effect::Alpha_Scanlines)){hr=Bind_Effect_Texture_Annotations(*effect,textures);if(FAILED(hr))return hr;}
  }
  Reserve_Queue();auto& old=Owned().Effects;for(unsigned i=0;i<std::size(names);++i)std::swap(old.Named[i],staged.Named[i]);for(unsigned i=0;i<12;++i)std::swap(old.Phase[i],staged.Phase[i]);return S_OK;
 }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Initialize_Primitive_Effects(const Effect_Load_Options& options,bool may_load,Texture_Cache* textures) noexcept {Options o{options,may_load};return Initialize_Primitive_Effects(Find,&o,textures);}
void Release_Primitive_Effect(Primitive_Effect kind) noexcept {auto** slot=static_cast<alD3dEffect**>(Primitive_Effect_Storage(kind));if(auto* p=std::exchange(*slot,nullptr))p->Release();}
void Release_Phase_Effects() noexcept {auto& phase=Owned().Effects.Phase;for(unsigned i=12;i;){if(auto* p=std::exchange(phase[--i],nullptr))p->Release();}}
void Release_Primitive_Effects() noexcept {Owned().Effects.Clear();}
void Clear_Primitive_Render_Queue() noexcept {auto& q=Owned().Queue;if(q.First)game_stl::Free_Storage(&q);q={};}
std::uintptr_t Update_Primitive_Postprocess(float delta){auto& s=Postprocess();return Update_Postprocess(delta,s.Mode==3&&s.Capture_Ready?Get_Primitive_Effect(Primitive_Effect::Motion_Blur):nullptr);}
std::uintptr_t Set_Primitive_Motion_Blur(float blend,float radial){auto* effect=Get_Primitive_Effect(Primitive_Effect::Motion_Blur);if(!effect)return 0;using Set=HRESULT(*)(void*,const char*,float);auto set=reinterpret_cast<Set>((*reinterpret_cast<void***>(effect->Effect))[30]);set(effect->Effect,"BlendFactor",blend);return static_cast<std::uint32_t>(set(effect->Effect,"RadialBlur",radial));}
}

namespace engine::graphics {
namespace {
bool primitive_shaders_enabled=true;
constexpr Primitive_Effect mode_effects[]={engine::graphics::Primitive_Effect::Opaque,engine::graphics::Primitive_Effect::Additive,engine::graphics::Primitive_Effect::Alpha,engine::graphics::Primitive_Effect::Modulate,
        engine::graphics::Primitive_Effect::Depth_Sprite_Additive,engine::graphics::Primitive_Effect::Depth_Sprite_Alpha,engine::graphics::Primitive_Effect::Depth_Sprite_Modulate,engine::graphics::Primitive_Effect::Diffuse_Alpha,engine::graphics::Primitive_Effect::Stencil_Darken,
        engine::graphics::Primitive_Effect::Stencil_Darken_Blur,engine::graphics::Primitive_Effect::Heat,engine::graphics::Primitive_Effect::Particle_Bump_Alpha,engine::graphics::Primitive_Effect::Decal_Bump_Alpha,engine::graphics::Primitive_Effect::Alpha_Scanlines};
Primitive_Effect Mode_Effect(unsigned kind,int quality) {return kind==8&&Render_Features().Stencil&&quality>0?Primitive_Effect::Stencil_Darken_To_Alpha:mode_effects[kind];}
}
bool& Primitive_Shaders_Enabled() noexcept {return primitive_shaders_enabled;}
bool Primitive_Mode_Available(std::uint32_t kind,int quality) {
    if(kind>=std::size(mode_effects))return false;
    if(kind<4&&!Primitive_Shaders_Enabled())return true;
    auto* effect=Get_Primitive_Effect(Mode_Effect(kind,quality));
    return effect&&effect->Technique;
}
std::uintptr_t Begin_Primitive_Mode(std::uint32_t kind,std::int32_t alternate,std::int32_t cull,int quality,programs::Draw* program) {
    std::uintptr_t result=0;
    if(static_cast<std::uint32_t>(cull)<3) result=Set_Render_State(0x16,static_cast<std::uint32_t>(cull)+1);
    result=Set_Render_State(0x17,alternate?8u:4u);
    if(kind>13) return result;

    if(kind<4 && !Primitive_Shaders_Enabled()) {
        if(*engine::graphics::Transform_Field<std::uint8_t,0x0>()) {
            leaf::Forward_Two_Args_To_Global_Slot44(3,reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x3c4>()));
            leaf::Forward_Two_Args_To_Global_Slot44(2,reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x384>()));
            *engine::graphics::Transform_Field<std::uint8_t,0x0>()=0;
        }
        if(*engine::graphics::Transform_Field<std::uint8_t,0x1>()) {
            leaf::Forward_Two_Args_To_Global_Slot44(0x100,reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x344>()));
            *engine::graphics::Transform_Field<std::uint8_t,0x1>()=0;
        }
        leaf::Set_Current_And_Notify(nullptr);
        leaf::Set_Cached_Pixel_Shader_LZ(nullptr);
        leaf::Count_And_Forward_Three_To_Global_Slot67(0,2,0);
        leaf::Count_And_Forward_Three_To_Global_Slot67(0,3,2);
        leaf::Count_And_Forward_Three_To_Global_Slot67(0,1,kind==3?7u:4u);
        if(kind==2) {
            leaf::Count_And_Forward_Three_To_Global_Slot67(0,5,0);
            leaf::Count_And_Forward_Three_To_Global_Slot67(0,6,2);
        } else if(kind==3) leaf::Count_And_Forward_Three_To_Global_Slot67(0,5,2);
        leaf::Count_And_Forward_Three_To_Global_Slot67(0,4,kind==2?4u:(kind==3?2u:1u));
        leaf::Count_And_Forward_Three_To_Global_Slot67(1,1,1);
        leaf::Count_And_Forward_Three_To_Global_Slot67(1,4,1);
        Set_Render_State(0x1b,kind?1u:0u);
        Set_Render_State(0x14,kind==2?6u:(kind==3?3u:(kind==1?2u:1u)));
        result=Set_Render_State(0x13,kind==2?5u:(kind==3?1u:2u));
        if(kind==0) return result;
        Set_Render_State(0xe,0);
        return Set_Render_State(0xf,0);
    }
    auto effect=Mode_Effect(kind,quality);
    auto* selected=Get_Primitive_Effect(effect);
    if(!selected)return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);
    auto* original=selected;
    const auto count=selected->Begin(nullptr,nullptr);
    selected=Get_Primitive_Effect(effect);
    result=program && count==1 && original==selected ?
        program->Begin(kind,selected) : selected->Begin_Pass(0);
    if(kind>=4 && kind<=7) result=Set_Render_State(0xe,0);
    return result;
}
std::uintptr_t End_Primitive_Mode(std::uint32_t index,int quality,programs::Draw* program) {
    // Globals are alD3dEffect from 14017e1a0 -> 14018a220 -> 1401ae0f0.
    // alD3dEffect slots 10/11: 1401ae540/1401ae560; instance forwarders
    // 14018b650/14018b670 have the same this-only parameters.

    if(index<14 && (index>=4 || Primitive_Shaders_Enabled())) {
        auto global=Mode_Effect(index,quality);
        auto* effect=engine::graphics::Get_Primitive_Effect(global); if(!effect)return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);
        if (program) program->End(effect);
        else effect->End_Pass();
        effect=engine::graphics::Get_Primitive_Effect(global);
        const auto status=effect->End();
        if (program) program->Finish(effect,static_cast<HRESULT>(status));
        if(index==7 || index==11 || index==12) { Set_Render_State(0x8d,0); Set_Render_State(0x91,0); }
        if(index==9) Set_Render_State(0xa8,7);
        if(index==13) { leaf::Count_And_Forward_Three_To_Global_Slot67(1,11,1); leaf::Count_And_Forward_Three_To_Global_Slot67(1,24,0); }
    }
    Set_Render_State(14,1);
    Set_Render_State(52,0);
    Set_Render_State(23,4);
    return leaf::Set_Mode_And_Notify_Global();
}
}
