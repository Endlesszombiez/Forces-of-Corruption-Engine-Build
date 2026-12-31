#include "effect_bindings.hpp"
#include "rigid_parameters.hpp"
#include <atomic>
#include "skin_inputs.hpp"
#include "mesh_world.hpp"
#include "vulkan_display.hpp"
#include "primitive_effects.hpp"
#include <algorithm>
#include "effect_parameters.hpp"
#include "irradiance.hpp"
#include "render_state.hpp"
#include "render_references.hpp"
#include "device.hpp"
#include "transform_state.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_api.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T> T& Field(void* self,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);}
template<class Fn> Fn Slot(void* self,unsigned index){return reinterpret_cast<Fn>((*static_cast<void***>(self))[index]);}
std::uint8_t alternate_bindings=0;
alignas(16) std::uint8_t indexed_transforms[256*0x30]{};
template<Engine_Parameter_Kind Kind> class Binding final:public Effect_Binding {
public:
    explicit Binding(void* handle):Handle(handle){}
    HRESULT Apply(void* effect) override {return Apply_Engine_Parameter(Kind,Handle,effect);}
    void* Handle;
};
static_assert(sizeof(Binding<Engine_Parameter_Kind::World>)==0x10);
using Kind_Id=Engine_Parameter_Kind;
constexpr unsigned Kind_Count=unsigned(Kind_Id::World_View_Inverse)+1;
std::atomic<const void*> known[Kind_Count]{};
const void* Binding_Table(const void* binding) noexcept {
    const void* table;
    std::memcpy(&table,binding,sizeof table);
    return table;
}
template<Engine_Parameter_Kind Kind> Effect_Binding* Create(void* handle){
    auto* result=new Binding<Kind>(handle);
    known[unsigned(Kind)].store(Binding_Table(result),std::memory_order_relaxed);
    return result;
}
void* Delete_Base(void* self,std::uint32_t flags){static_cast<Effect_Binding*>(self)->Effect_Binding::~Effect_Binding();if(flags&1)foundation::Deallocate_Sized(self,8);return self;}
void* Delete_Binding(void* self,std::uint32_t flags){static_cast<Effect_Binding*>(self)->Effect_Binding::~Effect_Binding();if(flags&1)foundation::Deallocate_Sized(self,16);return self;}
template<Engine_Parameter_Kind Kind> HRESULT Apply_Legacy(void* self,void* owner){return Apply_Engine_Parameter(Kind,Field<void*>(self,8),owner);}
struct Semantic {const char* Name;Effect_Binding*(*Factory)(void*);};
const Semantic Semantics[]={
    {"MODEL",Create<Engine_Parameter_Kind::World>},
    {"WORLD",Create<Engine_Parameter_Kind::World>},
    {"VIEW",Create<Engine_Parameter_Kind::View>},
    {"PROJECTION",Create<Engine_Parameter_Kind::Projection>},
    {"VIEWINVERSE",Create<Engine_Parameter_Kind::View_Inverse>},
    {"VIEWPROJECTION",Create<Engine_Parameter_Kind::View_Projection>},
    {"WORLDINVERSE",Create<Engine_Parameter_Kind::World_Inverse>},
    {"MODELINVERSE",Create<Engine_Parameter_Kind::World_Inverse>},
    {"WORLDINVERSETRANSPOSE",Create<Engine_Parameter_Kind::World_Inverse_Transpose>},
    {"MODELINVERSETRANSPOSE",Create<Engine_Parameter_Kind::World_Inverse_Transpose>},
    {"WORLDVIEW",Create<Engine_Parameter_Kind::World_View>},
    {"MODELVIEW",Create<Engine_Parameter_Kind::World_View>},
    {"WORLDVIEWPROJECTION",Create<Engine_Parameter_Kind::World_View_Projection>},
    {"MODELVIEWPROJECTION",Create<Engine_Parameter_Kind::World_View_Projection>},
    {"WORLDVIEWINVERSE",Create<Engine_Parameter_Kind::World_View_Inverse>},
    {"EYE_POSITION",Create<Engine_Parameter_Kind::Eye_Position>},
    {"EYE_OBJ_POSITION",Create<Engine_Parameter_Kind::Eye_Object_Position>},
    {"CLOUD_TEXTURE",Create<Engine_Parameter_Kind::Cloud_Texture>},
    {"CLOUD_TEX_U",Create<Engine_Parameter_Kind::Cloud_U>},
    {"CLOUD_TEX_V",Create<Engine_Parameter_Kind::Cloud_V>},
    {"SPH_LIGHT_ALL",Create<Engine_Parameter_Kind::Spherical_All>},
    {"SPH_LIGHT_FILL",Create<Engine_Parameter_Kind::Spherical_Fill>},
    {"FOG_VALS",Create<Engine_Parameter_Kind::Fog>},
    {"DISTANCE_FADE_VALS",Create<Engine_Parameter_Kind::Distance_Fade>},
    {"TIME",Create<Engine_Parameter_Kind::Time>},
    {"FOW_TEXTURE",Create<Engine_Parameter_Kind::Fow_Texture>},
    {"FOW_TEX_U",Create<Engine_Parameter_Kind::Fow_U>},
    {"FOW_TEX_V",Create<Engine_Parameter_Kind::Fow_V>},
    {"RESOLUTION_CONSTANTS",Create<Engine_Parameter_Kind::Resolution>},
    {"SHADOW_EXTRUSION_DISTANCE",Create<Engine_Parameter_Kind::Shadow_Distance>},
    {"LIGHT_SCALE",Create<Engine_Parameter_Kind::Light_Scale>},
    {"WIND_BEND_VECTOR",Create<Engine_Parameter_Kind::Wind_Bend>},
    {"WIND_GRASS_PARAMS",Create<Engine_Parameter_Kind::Wind_Grass>},
    {"SKY_CUBE_TEXTURE",Create<Engine_Parameter_Kind::Sky_Texture>},
};
HRESULT Vector(void* effect,void* handle,const void* value){return Slot<HRESULT(*)(void*,void*,const void*)>(effect,34)(effect,handle,value);}
HRESULT Float(void* effect,void* handle,float value){return Slot<HRESULT(*)(void*,void*,float)>(effect,30)(effect,handle,value);}
HRESULT Texture(void* effect,void* handle,void* object){
    auto* texture=object?Slot<void*(*)(void*)>(object,7)(object):nullptr;
    return Slot<HRESULT(*)(void*,void*,void*)>(effect,52)(effect,handle,texture);
}
void Reset_Handles(void* self){std::memset(static_cast<std::byte*>(self)+0xa4,0,4);std::memset(static_cast<std::byte*>(self)+0xa8,0,8);std::memset(static_cast<std::byte*>(self)+0xb8,0,0x80);}
void Append_Binding(void* self,Effect_Binding* binding){
    auto& v=Field<game_stl::Vector<void*>>(self,0x138);
    if(v.Last==v.End){const auto size=v.First?static_cast<std::size_t>(v.Last-v.First):0;const auto capacity=std::max(size+1,size+size/2);
        auto* data=static_cast<void**>(game_stl::Allocate_Bytes(capacity*sizeof(void*)));if(size)std::memcpy(data,v.First,size*sizeof(void*));if(v.First)game_stl::Free_Storage(&v);v={data,data+size,data+capacity};}
    *v.Last++=binding;
}
// Only observe the declared float lanes. D3DX can leave an arbitrary
// fourth component in a float3 register. Never retain handles on the tape.
void Observe_Object_Vector(void* effect,void* handle,mesh_world::Capture& capture,
                           unsigned semantic,const void* input,HRESULT status) {
    auto* tape=frames::capturing;
    // A translated pass has new eye and light values. Capture them from
    // this binding, never inherit them from the compact source template.
    if (!tape || capture.serial!=tape->serial ||
        !(tape->offer || (capture.grouped && tape->endpoint_pass && tape->Endpoint_Assets()) ||
          (tape->view_open && tape->view_source &&
             ((capture.grouped && tape->view_source->result.mapped_draws) ||
              (frames::independent_registers && tape->tick_geometry))))) return;
    Effect_Parameter_Description desc{};
    if (FAILED(status) || (capture.semantics&semantic) ||
        FAILED(Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&desc)) ||
        desc.Class!=1 || desc.Type!=3 || desc.Rows!=1 || desc.Elements>1 ||
        (desc.Columns!=4 && !(semantic==mesh_world::Light && desc.Columns==3))) {
        capture.semantics|=mesh_world::Fixed_Pose;
        return;
    }
    capture.semantics|=semantic;
    if (semantic==mesh_world::Eye) std::memcpy(capture.inputs.eye,input,16);
    else {
        std::memcpy(capture.inputs.light,input,16);
        capture.inputs.light_lanes=desc.Columns;
    }
}
}
void* Effect_Binding::operator new(std::size_t size){return foundation::Allocate(size);}
void Effect_Binding::operator delete(void* block) noexcept{foundation::Deallocate(block);}
Effect_Binding::~Effect_Binding()=default;
std::uint8_t* Alternate_Effect_Bindings_Storage() noexcept{return &alternate_bindings;}
Effect_Binding* Create_Engine_Parameter(const char* semantic,void* handle){
    if(!semantic)return nullptr;for(const auto& e:Semantics)if(_stricmp(e.Name,semantic)==0)return e.Factory(handle);return nullptr;
}
static bool Bound(materials::Numeric_Run* run,void* effect,void* handle,const void* value,unsigned available) {
    return run && run->Keep(value,available,[&](void* out,unsigned size){
        return Slot<HRESULT(*)(void*,void*,void*,unsigned)>(effect,21)(effect,handle,out,size);
    });
}
static HRESULT Set_Vector(void* effect,void* handle,const void* value,materials::Numeric_Run* run) {
    return Bound(run,effect,handle,value,16) ? S_OK : Vector(effect,handle,value);
}
template<bool Compiled>
static HRESULT Apply_Parameter(Engine_Parameter_Kind kind,void* handle,void* owner,materials::Numeric_Run* run){
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);if(!effect||!handle)return E_POINTER;
    using K=Engine_Parameter_Kind;const void* matrix=nullptr;
    auto vector=[&](const void* data) { return Set_Vector(effect,handle,data,Compiled ? run : nullptr); };
    auto scalar=[&](float data) {
        return Compiled && Bound(run,effect,handle,&data,4) ? S_OK : Float(effect,handle,data);
    };
    auto* capture=mesh_world::active;
    if (capture && Field<void*>(owner,0x1e0)!=capture->task) capture=nullptr;
    // These material inputs depend on the original world. They can still
    // use verified reference replay but cannot be partially resampled.
    if (capture && (kind==K::World_Inverse || kind==K::World_Inverse_Transpose ||
                    kind==K::World_View_Inverse))
        capture->semantics|=mesh_world::Fixed_Pose;
    switch(kind){
    case K::World:matrix=Transforms().World_Upload;break;
    case K::View:matrix=Transforms().View;break;
    case K::Projection:matrix=Transforms().Projection;break;
    case K::View_Inverse:matrix=leaf::Cached_Inverse_Of_EEE4();break;
    case K::View_Projection:matrix=leaf::Cached_Product_EEE4_EF24();break;
    case K::World_Inverse:matrix=leaf::Get_Lazy_Inverse_Matrix();break;
    case K::World_Inverse_Transpose:matrix=leaf::Cached_Transposed_Inverse_EEA4();break;
    case K::World_View:matrix=leaf::Cached_Product_EEA4_EEE4();break;
    case K::World_View_Projection:matrix=leaf::Cached_Product_Of_D_And_EF24();break;
    case K::World_View_Inverse:matrix=leaf::Cached_Inverse_Of_D();break;
    default:break;
    }
    if(matrix) {
        const bool rigid=capture && Field<int>(owner,0x90) && !Field<int>(owner,0x88) &&
            !Field<int>(owner,0x8c) && !Field<void*>(owner,0xa8);
        const auto hr=Compiled && Bound(run,effect,handle,matrix,64) ? S_OK :
            Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(effect,20)(effect,handle,matrix,64);
        if (capture && (!rigid || FAILED(hr))) capture->semantics|=mesh_world::Fixed_Pose;
        if (rigid && SUCCEEDED(hr)) {
            const auto channel=kind==K::World_View_Projection ? mesh_world::Clip :
                kind==K::World_View ? mesh_world::World_View : kind==K::World ? mesh_world::World : 0u;
            if (capture->semantics&channel) capture->semantics|=mesh_world::Fixed_Pose;
            capture->semantics|=channel;
        }
        return hr;
    }
    switch(kind){
    case K::Eye_Position:return vector(Transform_Field<void,0x97c>());
    case K::Eye_Object_Position:{
        const auto hr=vector(leaf::Cached_Product_4DC_35C());
        if (capture) Observe_Object_Vector(effect,handle,*capture,mesh_world::Eye,Transform_Field<void,0x97c>(),hr);
        return hr;
    }
    case K::Cloud_Texture:return Texture(effect,handle,Cloud_Texture());
    case K::Fow_Texture:return Texture(effect,handle,Fog_Of_War_Texture());
    case K::Sky_Texture:return Texture(effect,handle,Sky_Cube_Texture());
    case K::Cloud_U:return vector(Lighting_Field<void,0x140a70370>());
    case K::Cloud_V:return vector(Lighting_Field<void,0x140a70118>());
    case K::Fow_U:return vector(Lighting_Field<void,0x140a701e0>());
    case K::Fow_V:return vector(Lighting_Field<void,0x140a700a8>());
    case K::Spherical_All:return Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(effect,40)(effect,handle,Combined_Irradiance(),3);
    case K::Spherical_Fill:return Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(effect,40)(effect,handle,Fill_Irradiance(),3);
    case K::Time:return scalar(*Lighting_Field<float,0x140a704d8>());
    case K::Fog:return vector(Lighting_Field<void,0x140a70128>());
    case K::Distance_Fade:return vector(Lighting_Field<void,0x140a70138>());
    case K::Shadow_Distance:return scalar(Shadow_Distance());
    case K::Resolution:{std::uint32_t width,height;leaf::Query_Render_Dimensions_CT(&width,&height);const auto w=static_cast<float>(static_cast<std::int32_t>(width)),h=static_cast<float>(static_cast<std::int32_t>(height));// Scale only the stencil blur kernel. Preserve the texel centers of other passes.
        const float radius=Enhanced_Lighting() && owner==Get_Primitive_Effect(Primitive_Effect::Stencil_Darken_Blur)
            ? .5f*std::clamp(h/1080.f,1.f,2.f) : .5f;
        const float value[]={w,h,radius/w,radius/h};return vector(value);}
    case K::Light_Scale:{constexpr float defaults[]={1,1,1,1};auto* context=Field<std::byte*>(owner,0x1e0);return vector(context?reinterpret_cast<const float*>(context+0x2c):defaults);}
    case K::Wind_Bend:case K::Wind_Grass:{
        auto* context=Field<void*>(owner,0x1d8);if(!context)return E_POINTER;auto* wind=Field<std::byte*>(context,8);if(!wind)return E_POINTER;
        if(kind==K::Wind_Grass){const auto* d=reinterpret_cast<float*>(wind+0x1ac);const float length=std::sqrt((d[0]*d[0]+d[1]*d[1])+d[2]*d[2]);const float scale=length>0?1.f/length:0.f;const float value[]={scale*d[0],scale*d[1],scale*d[2],length};return vector(value);}
        auto* bend=Field<std::byte*>(owner,0x1e0);if(!bend)return E_POINTER;float input[4];std::memcpy(input,bend+0x3c,16);float value[4];Evaluate_Wind_Vector(wind,input,value);value[3]=1.f/(input[3]*input[3]);return vector(value);}
    default:return E_INVALIDARG;
    }
}
HRESULT Apply_Engine_Parameter(Engine_Parameter_Kind kind,void* handle,void* owner){
    return Apply_Parameter<false>(kind,handle,owner,nullptr);
}
HRESULT Discover_Effect_Bindings(void* owner) noexcept{
    if(!owner)return E_POINTER;Clear_Effect_Engine_Parameters(owner);Reset_Handles(owner);
    auto run=[&]()->HRESULT{
        auto* effect=Field<void*>(owner,0x68);auto* technique=Field<void*>(owner,0x70);if(!effect||!technique)return E_POINTER;
        struct Desc{const char* Creator;unsigned Parameters,Techniques,Functions;};Desc desc{};auto hr=Slot<HRESULT(*)(void*,Desc*)>(effect,3)(effect,&desc);if(FAILED(hr))return hr;
        for(unsigned i=0;i<desc.Parameters;++i){auto* handle=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,i);if(!handle)return D3DERR_INVALIDCALL;
            if(!Slot<BOOL(*)(void*,void*,void*)>(effect,62)(effect,handle,technique))continue;
            Effect_Parameter_Description p{};hr=Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&p);if(FAILED(hr))return hr;if(!p.Semantic)continue;
            if(auto* binding=Create_Engine_Parameter(p.Semantic,handle)){try{Append_Binding(owner,binding);}catch(...){delete binding;throw;}continue;}
            if(p.Class==2&&_stricmp(p.Semantic,"SKINMATRIXARRAY")==0){Field<unsigned>(owner,0xa4)=p.Elements;Field<void*>(owner,0xa8)=handle;}
            else if(p.Class==1){
                if(_stricmp(p.Semantic,"GLOBAL_AMBIENT")==0)Field<void*>(owner,0xb8)=handle;
                else {const char* formats[]={"DIR_LIGHT_DIFFUSE_%d","DIR_LIGHT_SPECULAR_%d","DIR_LIGHT_VEC_%d","DIR_LIGHT_VIEW_VEC_%d","DIR_LIGHT_OBJ_VEC_%d"};bool found=false;
                    for(int light=0;light<3&&!found;++light)for(unsigned k=0;k<5;++k){char name[64];std::snprintf(name,sizeof(name),formats[k],light);if(_stricmp(name,p.Semantic)==0){Field<void*>(owner,0xc0+k*24+light*8)=handle;found=true;break;}}}
            }
        }return S_OK;
    };
    HRESULT hr;try{hr=run();}catch(const std::bad_alloc&){hr=E_OUTOFMEMORY;}catch(...){hr=E_FAIL;}
    if(FAILED(hr)){Clear_Effect_Engine_Parameters(owner);Reset_Handles(owner);}return hr;
}
void* Transform_Pointers(void* self){
    return skin_inputs::Pointers(*static_cast<Transform_State*>(self),
                                 skin_inputs::Binding::active && self==&Transforms());
}
std::uint8_t* Copy_Indexed_Transforms(void* self,std::int32_t* count){
    return skin_inputs::Copy(*static_cast<Transform_State*>(self),count,indexed_transforms,
                             skin_inputs::Binding::active && self==&Transforms());
}
namespace {
constexpr unsigned Light_Offsets[]={0xb8,0xc0,0xd8,0xf0,0x108,0x120};
unsigned Numeric_Width(void* effect,void* handle,Kind_Id kind) {
    Effect_Parameter_Description d{};
    if (!handle || Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&d)!=S_OK ||
        d.Flags || d.Type!=3 || d.StructMembers || d.Elements || d.Rows*d.Columns*4!=d.Bytes) return 0;
    // The physical world, clip, eye and light lanes are inputs for
    // independent poses even when this particular sample did not change.
    // Never narrow their native dirty ranges based on a parameter getter.
    if (kind==Kind_Id::Eye_Object_Position) return 0;
    if (kind>=Kind_Id::World) {
        if (kind!=Kind_Id::View && kind!=Kind_Id::Projection &&
            kind!=Kind_Id::View_Inverse && kind!=Kind_Id::View_Projection) return 0;
        return (d.Class==2 || d.Class==3) && d.Rows==4 && d.Columns==4 ? 64 : 0;
    }
    if (kind==Kind_Id::Time || kind==Kind_Id::Shadow_Distance)
        return d.Class==0 && d.Bytes==4 ? 4 : 0;
    return d.Class==1 && d.Rows==1 && (d.Columns==3 || d.Columns==4) ? d.Bytes : 0;
}
}
// Only compiler-created numeric bindings may avoid virtual dispatch. Check
// the actual list, handles and installed technique before every interior.
// A rejected layout stays on native dispatch for the rest of this run.
bool materials::Numeric_Run::Prepare(void* owner) {
    using K=Kind_Id;
    auto* raw=Field<void*>(owner,0x68);
    auto* selected=Field<void*>(owner,0x70);
    const auto revision=Field<unsigned>(owner,0x1b0);
    const auto flags=_mm_getcsr()&~63u;
    const auto& list=Field<game_stl::Vector<Effect_Binding*>>(owner,0x138);
    const auto size=list.First ? list.Last-list.First : 0;
    auto reject=[&](const char* why) { rejected=true;reason=why;return false; };
    if (rejected) return false;
    if (!raw || !selected || !Field<int>(owner,0x90) || Field<void*>(owner,0xa8) ||
        Slot<void*(*)(void*)>(raw,59)(raw)!=selected) return reject("stale");
    if (size<1 || size>32) return reject("layout");
    if (effect && (effect!=raw || technique!=selected || generation!=revision || controls!=flags || size!=count))
        return reject("stale");
    for (unsigned i=0;i<size;++i) {
        auto* binding=list.First[i];
        if (!binding) return reject("layout");
        const auto* table=Binding_Table(binding);
        auto& item=bindings[i];
        if (!effect) {
            unsigned k=0;
            while (k<Kind_Count && known[k].load(std::memory_order_relaxed)!=table) ++k;
            if (!table || k==Kind_Count) return reject("layout");
            const auto kind=K(k);
            if (kind==K::Cloud_Texture || kind==K::Sky_Texture || kind==K::Fow_Texture ||
                kind==K::Resolution || kind==K::Wind_Bend || kind==K::Wind_Grass) return reject("external");
            auto* handle=Field<void*>(binding,8);
            if (!handle) return reject("layout");
            item={table,handle,kind,Numeric_Width(raw,handle,kind)};
        } else if (item.table!=table || item.handle!=Field<void*>(binding,8)) return reject("stale");
    }
    for (unsigned i=0;i<6;++i) {
        auto* handle=Field<void*>(owner,Light_Offsets[i]);
        if (effect && handle!=lights[i]) return reject("stale");
        if (!effect) {
            lights[i]=handle;
            widths[i]=i==5 ? 0 : Numeric_Width(raw,handle,K::Eye_Position);
        }
    }
    count=unsigned(size);
    effect=raw;
    technique=selected;
    generation=revision;
    controls=flags;
    return true;
}
template<bool Compiled>
static HRESULT Apply_Bindings(void* owner,void* context_a,void* context_b,materials::Numeric_Run* run){
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);if(!effect)return E_POINTER;
    Field<void*>(owner,0x1d8)=context_a;Field<void*>(owner,0x1e0)=context_b;
    // DIR_LIGHT_OBJ_VEC is applied outside the generic binding list.
    if (auto* capture=mesh_world::active; capture && capture->task==context_b &&
        (Field<void*>(owner,0x128) || Field<void*>(owner,0x130)))
        capture->semantics|=mesh_world::Fixed_Pose;
    struct Reset{void* Owner;~Reset(){Field<void*>(Owner,0x1d8)=nullptr;Field<void*>(Owner,0x1e0)=nullptr;}}reset{owner};
    const auto technique=Field<int>(owner,0x90);
    if (auto* capture=mesh_world::active; capture && capture->task==context_b &&
        ((capture->endpoints.id>>60)==9 || (capture->grouped && frames::capturing && frames::capturing->endpoint_pass))) {
        ++capture->applications;
        capture->technique=technique;
        capture->world_flushes+=!technique && Transforms().Dirty[1];
    }
    if (!technique) {
        if (!Device()) return D3DERR_INVALIDCALL;
        auto* c=mesh_world::active;
        if (c && (c->task!=context_b || (c->endpoints.id>>60)!=9)) c=nullptr;
        sky_world::Flush flush(c ? &c->endpoints : nullptr,c ? c->sampled : nullptr,c ? c->alpha : 0.f,
                               c ? &c->fixed : nullptr,c ? c->serial : 0);
        leaf::Flush_Dirty_Transforms(0);
    }
    if constexpr (Compiled) {
        for (unsigned i=0;i<run->count;++i) {
            const auto& item=run->bindings[i];
            run->width=item.bytes;
            if (item.kind==Kind_Id::Spherical_All || item.kind==Kind_Id::Spherical_Fill) {
                // D3DX SetMatrixArray has its own layout conversion.
                ++run->stats->issued;
                run->changed=true;
            }
            const auto hr=Apply_Parameter<true>(item.kind,item.handle,owner,run);
            if (FAILED(hr)) return hr;
        }
    } else {
        auto& bindings=Field<game_stl::Vector<Effect_Binding*>>(owner,0x138);
        for(std::size_t i=0;bindings.First!=bindings.Last&&i<static_cast<std::size_t>(bindings.Last-bindings.First);++i){const auto hr=bindings.First[i]->Apply(owner);if(FAILED(hr))return hr;}
        if(auto* handle=Field<void*>(owner,0xa8)){
            const auto count=Field<unsigned>(owner,0xa4);
            if(alternate_bindings){std::int32_t copied=0;auto* data=Copy_Indexed_Transforms(&Transforms(),&copied);if(!data||copied<0||copied>85)return D3DERR_INVALIDCALL;leaf::Cache_Vertex_Shader_Constants(0,data,static_cast<unsigned>(copied*3));
                skin_inputs::Binding::Wrote(Transforms(),copied);}
            else {auto* pointers=Transform_Pointers(&Transforms());if(!pointers||count>256)return D3DERR_INVALIDCALL;const auto hr=Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(effect,42)(effect,handle,pointers,count);if(FAILED(hr))return hr;}
        }
    }
    auto bind=[&](unsigned i,const void* value)->HRESULT{
        auto* handle=Compiled ? run->lights[i] : Field<void*>(owner,Light_Offsets[i]);
        if (!handle) return S_OK;
        if constexpr (Compiled) run->width=run->widths[i];
        return Set_Vector(effect,handle,value,Compiled ? run : nullptr);
    };
    auto hr=bind(0,Lighting_Field<void,0x140a70080>());if(FAILED(hr))return hr;
    hr=bind(1,Lighting_Field<void,0x140a700b8>());if(FAILED(hr))return hr;
    hr=bind(2,Lighting_Field<void,0x140a703b8>());if(FAILED(hr))return hr;
    hr=bind(3,Lighting_Field<void,0x140a700e8>());if(FAILED(hr))return hr;
    if(Field<void*>(owner,0x108)){hr=bind(4,Transformed_Light_Basis(false,0));if(FAILED(hr))return hr;}
    if(auto* handle=Field<void*>(owner,0x120)){
        hr=bind(5,Transformed_Light_Basis(true,0));
        if (auto* capture=mesh_world::active; capture && capture->task==context_b)
            Observe_Object_Vector(effect,handle,*capture,mesh_world::Light,Lighting_Field<void,0x140a700e8>(),hr);
        if(FAILED(hr))return hr;
    }
    return S_OK;
}
HRESULT materials::Numeric_Run::Apply(void* owner,void* context,void* task) {
    ++stats->draws;
    changed=false;
    return Apply_Bindings<true>(owner,context,task,this);
}
HRESULT Apply_Effect_Bindings(void* owner,void* context_a,void* context_b){
    return Apply_Bindings<false>(owner,context_a,context_b,nullptr);
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401acfe0,engine::graphics::Delete_Base);
REIMPL_REPLACE(0x1401ad090,engine::graphics::Delete_Binding);
REIMPL_REPLACE(0x1401af110,engine::graphics::Discover_Effect_Bindings);
REIMPL_REPLACE(0x1401af410,engine::graphics::Apply_Effect_Bindings);
REIMPL_REPLACE(0x1401ad050,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Eye_Position>));
REIMPL_REPLACE(0x1401ad010,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Eye_Position>));
REIMPL_REPLACE(0x1401ad100,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Eye_Object_Position>));
REIMPL_REPLACE(0x1401ad0c0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Eye_Object_Position>));
REIMPL_REPLACE(0x1401ad1c0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Cloud_Texture>));
REIMPL_REPLACE(0x1401ad140,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Cloud_Texture>));
REIMPL_REPLACE(0x1401ad220,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Cloud_U>));
REIMPL_REPLACE(0x1401ad200,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Cloud_U>));
REIMPL_REPLACE(0x1401ad280,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Cloud_V>));
REIMPL_REPLACE(0x1401ad260,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Cloud_V>));
REIMPL_REPLACE(0x1401ad310,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Spherical_All>));
REIMPL_REPLACE(0x1401ad2c0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Spherical_All>));
REIMPL_REPLACE(0x1401ad3a0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Spherical_Fill>));
REIMPL_REPLACE(0x1401ad350,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Spherical_Fill>));
REIMPL_REPLACE(0x1401ad430,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Time>));
REIMPL_REPLACE(0x1401ad3e0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Time>));
REIMPL_REPLACE(0x1401ad4c0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Fog>));
REIMPL_REPLACE(0x1401ad470,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Fog>));
REIMPL_REPLACE(0x1401ad550,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Distance_Fade>));
REIMPL_REPLACE(0x1401ad500,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Distance_Fade>));
REIMPL_REPLACE(0x1401ad610,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Fow_Texture>));
REIMPL_REPLACE(0x1401ad590,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Fow_Texture>));
REIMPL_REPLACE(0x1401ad670,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Fow_U>));
REIMPL_REPLACE(0x1401ad650,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Fow_U>));
REIMPL_REPLACE(0x1401ad6d0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Fow_V>));
REIMPL_REPLACE(0x1401ad6b0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Fow_V>));
REIMPL_REPLACE(0x1401ad790,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Resolution>));
REIMPL_REPLACE(0x1401ad710,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Resolution>));
REIMPL_REPLACE(0x1401ad810,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Shadow_Distance>));
REIMPL_REPLACE(0x1401ad7d0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Shadow_Distance>));
REIMPL_REPLACE(0x1401ad900,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Light_Scale>));
REIMPL_REPLACE(0x1401ad850,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Light_Scale>));
REIMPL_REPLACE(0x1401ada00,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Wind_Bend>));
REIMPL_REPLACE(0x1401ad940,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Wind_Bend>));
REIMPL_REPLACE(0x1401adaf0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Wind_Grass>));
REIMPL_REPLACE(0x1401ada40,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Wind_Grass>));
REIMPL_REPLACE(0x1401adbb0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Sky_Texture>));
REIMPL_REPLACE(0x1401adb30,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Sky_Texture>));
REIMPL_REPLACE(0x1401adbf0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World>));
REIMPL_REPLACE(0x1401adc30,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World>));
REIMPL_REPLACE(0x1401adc70,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::View>));
REIMPL_REPLACE(0x1401adcb0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::View>));
REIMPL_REPLACE(0x1401adcf0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::Projection>));
REIMPL_REPLACE(0x1401add30,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::Projection>));
REIMPL_REPLACE(0x1401add70,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::View_Inverse>));
REIMPL_REPLACE(0x1401addb0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::View_Inverse>));
REIMPL_REPLACE(0x1401addf0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::View_Projection>));
REIMPL_REPLACE(0x1401ade30,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::View_Projection>));
REIMPL_REPLACE(0x1401ade70,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World_Inverse>));
REIMPL_REPLACE(0x1401adeb0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World_Inverse>));
REIMPL_REPLACE(0x1401adef0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World_Inverse_Transpose>));
REIMPL_REPLACE(0x1401adf30,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World_Inverse_Transpose>));
REIMPL_REPLACE(0x1401adf70,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World_View>));
REIMPL_REPLACE(0x1401adfb0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World_View>));
REIMPL_REPLACE(0x1401adff0,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World_View_Projection>));
REIMPL_REPLACE(0x1401ae030,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World_View_Projection>));
REIMPL_REPLACE(0x1401ae070,(engine::graphics::Create<engine::graphics::Engine_Parameter_Kind::World_View_Inverse>));
REIMPL_REPLACE(0x1401ae0b0,(engine::graphics::Apply_Legacy<engine::graphics::Engine_Parameter_Kind::World_View_Inverse>));
