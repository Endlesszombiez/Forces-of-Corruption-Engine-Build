#include "game/render/postprocess_resources.hpp"
#include "game/render/transition_effects.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/render_target.hpp"
#include "game/render/texture.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <utility>
namespace engine::graphics {
namespace {
template<class T> void Release(T*& p) noexcept {if(auto* old=std::exchange(p,nullptr))old->Release();}
template<class F> F Slot(void* p,unsigned i){return reinterpret_cast<F>((*static_cast<void***>(p))[i]);}
constexpr D3DVERTEXELEMENT9 quad_layout[]={{0,0,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},D3DDECL_END()};
constexpr float quad_vertices[]={-1.005f,-1.005f,1.005f,-1.005f,-1.005f,1.005f,1.005f,1.005f};
void Reserve_Pending(){
    auto& v=Postprocess().Pending;const auto capacity=v.First?v.End-v.First:0;if(capacity>=0x1000)return;
    auto** data=static_cast<void**>(game_stl::Allocate_Bytes(0x1000*sizeof(void*)));
    const auto count=v.First?v.Last-v.First:0;if(count)std::memcpy(data,v.First,count*sizeof(void*));
    if(v.First)game_stl::Free_Storage(&v);v={data,data+count,data+0x1000};
}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
int fail_create=-1;
bool Fail_Create(){if(fail_create<0)return false;if(fail_create==0)return true;--fail_create;return false;}
#else
bool Fail_Create(){return false;}
#endif
}
Postprocess_Resources::~Postprocess_Resources(){Clear();}
void Postprocess_Resources::Clear() noexcept {
    Release(Vertices);Release(Declaration);Release(Indices);
    for(auto*& p:Targets)Release(p);Release(Wipe);Release(Fade);
}
void Postprocess_Resources::Swap(Postprocess_Resources& other) noexcept {
    for(unsigned i=0;i<5;++i)std::swap(Targets[i],other.Targets[i]);
    std::swap(Wipe,other.Wipe);std::swap(Fade,other.Fade);std::swap(Vertices,other.Vertices);std::swap(Declaration,other.Declaration);std::swap(Indices,other.Indices);
}
Postprocess_State::~Postprocess_State(){if(Pending.First)game_stl::Free_Storage(&Pending);}
Postprocess_State& Postprocess() noexcept {static Postprocess_State state;return state;}
void* Postprocess_Storage(Postprocess_Slot slot) noexcept {
    auto& s=Postprocess();auto& r=s.Resources;
    switch(slot){
    case Postprocess_Slot::Scene:return &r.Targets[0];case Postprocess_Slot::Distortion:return &r.Targets[1];
    case Postprocess_Slot::Previous:return &r.Targets[2];case Postprocess_Slot::Bloom:return &r.Targets[3];case Postprocess_Slot::Bloom_Second:return &r.Targets[4];
    case Postprocess_Slot::Wipe:return &r.Wipe;case Postprocess_Slot::Fade:return &r.Fade;
    case Postprocess_Slot::Vertices:return &r.Vertices;case Postprocess_Slot::Declaration:return &r.Declaration;case Postprocess_Slot::Indices:return &r.Indices;
    case Postprocess_Slot::Mode:return &s.Mode;case Postprocess_Slot::Capture_Ready:return &s.Capture_Ready;
    }return nullptr;
}
long Initialize_Postprocess_Resources(Postprocess_Transition_Factory create,void* context) noexcept {
    if(!create)return E_POINTER;
    if(!Device())return D3DERR_INVALIDCALL;
    try {
        Reserve_Pending();Postprocess_Resources staged;
        for(unsigned i=0;i<5;++i){
            auto p=std::make_unique<alD3dRenderTarget>();p->Mode=0;p->ScaleX=p->ScaleY=i<3?1.f:.25f;
            const auto status=p->Recreate();if(FAILED(status))return status;
            p->AddRef();staged.Targets[i]=p.release();
        }
        alD3dTransitionEffect* transition=nullptr;auto status=create(Transition_Kind::Linear_Wipe,context,&transition);if(FAILED(status))return status;
        staged.Wipe=static_cast<alD3dTransitionEffectLinearWipe*>(transition);staged.Wipe->AddRef();staged.Wipe->Set_Target(staged.Targets[2]);
        status=create(Transition_Kind::Alpha_Fade,context,&transition);if(FAILED(status))return status;
        staged.Fade=static_cast<alD3dTransitionEffectAlphaFade*>(transition);staged.Fade->AddRef();staged.Fade->Set_Target(staged.Targets[2]);
        if(Fail_Create())return E_OUTOFMEMORY;
        status=Device()->CreateVertexBuffer(sizeof quad_vertices,D3DUSAGE_WRITEONLY,0,D3DPOOL_MANAGED,&staged.Vertices,nullptr);if(FAILED(status))return status;
        void* data=nullptr;status=staged.Vertices->Lock(0,sizeof quad_vertices,&data,0);if(FAILED(status))return status;
        std::memcpy(data,quad_vertices,sizeof quad_vertices);status=staged.Vertices->Unlock();if(FAILED(status))return status;
        if(Fail_Create())return E_OUTOFMEMORY;
        status=Device()->CreateVertexDeclaration(quad_layout,&staged.Declaration);if(FAILED(status))return status;
        if(Fail_Create())return E_OUTOFMEMORY;
        status=Device()->CreateIndexBuffer(0x30000,D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_MANAGED,&staged.Indices,nullptr);if(FAILED(status))return status;
        status=staged.Indices->Lock(0,0,&data,0);if(FAILED(status))return status;
        auto* indices=static_cast<std::uint16_t*>(data);
        for(unsigned i=0;i<0x4000;++i){const auto base=static_cast<std::uint16_t>(i*4);const std::uint16_t quad[]={base,static_cast<std::uint16_t>(base+1),static_cast<std::uint16_t>(base+2),static_cast<std::uint16_t>(base+2),static_cast<std::uint16_t>(base+3),base};std::memcpy(indices+i*6,quad,sizeof quad);}
        status=staged.Indices->Unlock();if(FAILED(status))return status;
        Postprocess().Resources.Swap(staged);Postprocess().Capture_Ready=0;return S_OK;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
long Initialize_Postprocess_Resources(const Effect_Load_Options& options,bool may_load) noexcept {
    struct Context {const Effect_Load_Options& Options;bool May_Load;} context{options,may_load};
    return Initialize_Postprocess_Resources([](Transition_Kind kind,void* p,alD3dTransitionEffect** out)->long {auto& c=*static_cast<Context*>(p);return Create_Transition(kind,c.Options,c.May_Load,out);},&context);
}
void Release_Postprocess_Resources() noexcept {Postprocess().Resources.Clear();}
void Clear_Postprocess_Pending() noexcept {auto& v=Postprocess().Pending;if(v.First)game_stl::Free_Storage(&v);v={};}
void Reset_Postprocess_History() noexcept {auto& s=Postprocess();s.Capture_Ready=0;if(static_cast<std::uint32_t>(s.Mode)-1u<2)s.Mode=0;}
void Reset_Postprocess_Mode(std::int32_t mode) noexcept {
    auto& s=Postprocess();auto* fade=s.Resources.Fade;s.Mode=mode;if(fade)fade->Elapsed=0;
    if(auto* wipe=s.Resources.Wipe)wipe->Elapsed=0;
}
std::uint32_t Draw_Postprocess_Quad(){
    auto& r=Postprocess().Resources;auto status=Device()->SetVertexDeclaration(r.Declaration);if(FAILED(status))return status;
    leaf::Set_Stream_Source_MS(0,r.Vertices,0,8);return leaf::Draw_Primitive_MF(D3DPT_TRIANGLESTRIP,0,2);
}
std::uintptr_t Update_Postprocess(float delta,alD3dEffect* accumulation,void(*before_draw)()){
    auto& s=Postprocess();if(!s.Mode)return 0;if(before_draw)before_draw();
    if(s.Mode==1||s.Mode==2){
        auto* object=s.Mode==1?static_cast<alD3dTransitionEffect*>(s.Resources.Wipe):static_cast<alD3dTransitionEffect*>(s.Resources.Fade);
        object->Update(delta);object=s.Mode==1?static_cast<alD3dTransitionEffect*>(s.Resources.Wipe):static_cast<alD3dTransitionEffect*>(s.Resources.Fade);
        if(object->Is_Done()){s.Mode=0;return 0;}object=s.Mode==1?static_cast<alD3dTransitionEffect*>(s.Resources.Wipe):static_cast<alD3dTransitionEffect*>(s.Resources.Fade);return object->Draw();
    }
    if(s.Mode!=3)return 0;
    if(s.Capture_Ready){
        // D3DX accepts a parameter name as its handle. This does not create an
        // instance parameter or introduce a reference retained by the engine.
        auto* texture=s.Resources.Targets[2]->Texture;
        auto set=Slot<HRESULT(*)(void*,const char*,void*)>(accumulation->Effect,52);
        auto* native=texture?texture->Native_Texture():nullptr;set(accumulation->Effect,"PrevFrameTexture",native);
        accumulation->Begin(nullptr,nullptr);accumulation->Begin_Pass(0);Draw_Postprocess_Quad();accumulation->End_Pass();accumulation->End();
    }
    auto result=leaf::Copy_Render_Target_To_Back_Buffer_PY(s.Resources.Targets[2],0);s.Capture_Ready=1;return result;
}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Postprocess_Create_After(int n) noexcept {fail_create=n;}}
#endif
}
namespace leaf {
std::uint32_t Release_Render_Globals_PT(){engine::graphics::Release_Postprocess_Resources();return 0;}
std::uint32_t Draw_Global_Quad_SX(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t){return engine::graphics::Draw_Postprocess_Quad();}
}
namespace {
template<unsigned I> void Release_Target(){auto*& p=engine::graphics::Postprocess().Resources.Targets[I];if(auto* old=std::exchange(p,nullptr))old->Release();}
void Release_Bloom(){Release_Target<4>();Release_Target<3>();}
void Release_Wipe(){auto*& p=engine::graphics::Postprocess().Resources.Wipe;if(auto* old=std::exchange(p,nullptr))old->Release();}
void Release_Fade(){auto*& p=engine::graphics::Postprocess().Resources.Fade;if(auto* old=std::exchange(p,nullptr))old->Release();}
}
REIMPL_REPLACE(0x14017ee50,leaf::Release_Render_Globals_PT);
REIMPL_REPLACE(0x140185cf0,leaf::Draw_Global_Quad_SX);
REIMPL_REPLACE(0x1407eb620,Release_Fade);
REIMPL_REPLACE(0x1407eb660,Release_Bloom);
REIMPL_REPLACE(0x1407eb710,Release_Target<1>);
REIMPL_REPLACE(0x1407eb730,Release_Target<0>);
REIMPL_REPLACE(0x1407eb790,Release_Wipe);
REIMPL_REPLACE(0x1407eb7d0,Release_Target<2>);
REIMPL_REPLACE(0x1407eb960,engine::graphics::Clear_Postprocess_Pending);

namespace {
void* Set_Postprocess_Mode(std::int32_t mode){engine::graphics::Reset_Postprocess_Mode(mode);return engine::graphics::Postprocess().Resources.Wipe;}
void Set_Postprocess_Fade_Duration(float value){if(auto* p=engine::graphics::Postprocess().Resources.Fade)p->Set_Duration(value);}
}
REIMPL_REPLACE(0x140181af0,Set_Postprocess_Mode);
REIMPL_REPLACE(0x140181bb0,Set_Postprocess_Fade_Duration);

namespace engine::graphics {void* Apply_Postprocess_Mode(std::int32_t mode){return ::Set_Postprocess_Mode(mode);}}
