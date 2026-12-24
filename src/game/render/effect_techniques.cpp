#include "game/application/development_session.hpp"
#include "effect_techniques.hpp"
#include "effect_bindings.hpp"
#include "effect_parameters.hpp"
#include "effect_records.hpp"
#include "shader_levels.hpp"
#include "device.hpp"
#include "display_enumeration.hpp"
#include <cstdio>
#include <cstring>
#include <limits>
#include <new>
namespace engine::graphics {
namespace {
template<class T> T& Field(void* self,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);}
template<class Fn> Fn Slot(void* self,unsigned i){return reinterpret_cast<Fn>((*static_cast<void***>(self))[i]);}
struct Effect_Description{const char* Creator;unsigned Parameters,Techniques,Functions;};
struct Technique_Description{const char* Name;unsigned Passes,Annotations;};
static_assert(sizeof(Effect_Description)==0x18&&sizeof(Technique_Description)==0x10);
void Clear_Selection(void* owner){
    Clear_Effect_Engine_Parameters(owner);Clear_Effect_Bindings(owner);
    std::memset(static_cast<std::byte*>(owner)+0x78,0,0x10);
    for(auto offset:{0x88,0x8c,0x98,0x9c})Field<int>(owner,offset)=0;
    Field<int>(owner,0xa0)=-1;Field<int>(owner,0x168)=Field<int>(owner,0x16c)=-1;
}
HRESULT Describe(void* effect,void* parameter,Effect_Parameter_Description& desc){return Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,parameter,&desc);}
void* Annotation(void* effect,void* object,const char* name){return Slot<void*(*)(void*,void*,const char*)>(effect,19)(effect,object,name);}
HRESULT Boolean_Annotation(void* effect,void* object,const char* name,BOOL& value){
    value=FALSE;auto* a=Annotation(effect,object,name);return a?Slot<HRESULT(*)(void*,void*,BOOL*)>(effect,23)(effect,a,&value):S_OK;
}
void Assign_Name(game_stl::String& out,const char* name){
    const auto size=std::strlen(name);game_stl::Tidy(&out);
    if(size<16)std::memcpy(out.Buffer,name,size+1);
    else {out.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(size+1));out.Capacity=size;std::memcpy(out.Pointer,name,size+1);}
    out.Size=size;
}
struct Texture_Stage {Effect_Texture_Vector Value{Effect_Texture_Vector_Vtable(),nullptr,0,0};~Texture_Stage(){Destroy_Effect_Texture_Vector(&Value);}};
}
void Clear_Effect_Selection(void* owner) noexcept { if(owner)Clear_Selection(owner); }
HRESULT Collect_Effect_Textures(void* owner) noexcept {
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);if(!effect)return E_POINTER;
    auto run=[&]()->HRESULT {
        Effect_Description info{};auto hr=Slot<HRESULT(*)(void*,Effect_Description*)>(effect,3)(effect,&info);if(FAILED(hr))return hr;
        unsigned count=0;
        for(unsigned i=0;i<info.Parameters;++i){auto* handle=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,i);if(!handle)return D3DERR_INVALIDCALL;Effect_Parameter_Description desc{};hr=Describe(effect,handle,desc);if(FAILED(hr))return hr;if(desc.Type==5)++count;}
        Texture_Stage stage;Resize_Effect_Texture_Vector(&stage.Value,count,1,0);int reflection=-1,refraction=-1;unsigned at=0;
        for(unsigned i=0;i<info.Parameters;++i){auto* handle=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,i);if(!handle)return D3DERR_INVALIDCALL;Effect_Parameter_Description desc{};hr=Describe(effect,handle,desc);if(FAILED(hr))return hr;if(desc.Type!=5)continue;
            auto& item=stage.Value.Data[at];if(!desc.Name)return E_FAIL;Assign_Name(item.Name,desc.Name);item.Value=reinterpret_cast<std::uintptr_t>(handle);item.Index=0;
            const auto& previous=Field<Effect_Texture_Vector>(owner,0x150);const auto retained_flags=previous.Data&&at<(previous.Capacity&0x7fffffffu)?previous.Data[at].Flags&0xfcu:0u;
            const auto used=Slot<BOOL(*)(void*,void*,void*)>(effect,62)(effect,handle,Field<void*>(owner,0x70))==TRUE;item.Flags=static_cast<std::uint8_t>(retained_flags|(used?1:0));
            if(used&&desc.Semantic){if(_stricmp(desc.Semantic,"REFLECTION")==0)reflection=static_cast<int>(at);else if(_stricmp(desc.Semantic,"REFRACTION")==0)refraction=static_cast<int>(at);}
            if(auto* a=Annotation(effect,handle,"Type")){const char* text=nullptr;hr=Slot<HRESULT(*)(void*,void*,const char**)>(effect,51)(effect,a,&text);if(FAILED(hr))return hr;if(text&&_stricmp(text,"CUBE")==0)item.Index=1;else if(text&&_stricmp(text,"VOLUME")==0)item.Index=2;}
            BOOL discard=FALSE;hr=Boolean_Annotation(effect,handle,"DiscardableBump",discard);if(FAILED(hr))return hr;if(discard==TRUE)item.Flags|=2;++at;
        }
        auto& current=Field<Effect_Texture_Vector>(owner,0x150);Destroy_Effect_Texture_Vector(&current);current=stage.Value;stage.Value.Data=nullptr;stage.Value.Count=0;stage.Value.Capacity=0;
        Field<int>(owner,0x168)=reflection;Field<int>(owner,0x16c)=refraction;return S_OK;
    };
    try{return run();}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
std::uintptr_t Set_Effect_Texture(void* owner,std::int32_t index,void* texture) {
    auto& records=Field<Effect_Texture_Vector>(owner,0x150);if(index<0||index>=records.Count)return 0;
    auto& item=records.Data[index];
    if(item.Reference!=texture){if(item.Reference)Slot<std::uint32_t(*)(void*)>(item.Reference,1)(item.Reference);item.Reference=texture;if(texture)Slot<std::uint32_t(*)(void*)>(texture,0)(texture);}
    auto* effect=Field<void*>(owner,0x68);auto* native=texture?Slot<void*(*)(void*)>(texture,7)(texture):nullptr;
    return static_cast<std::uint32_t>(Slot<HRESULT(*)(void*,void*,void*)>(effect,52)(effect,reinterpret_cast<void*>(item.Value),native));
}
HRESULT Select_Effect_Technique(void* owner,std::int32_t maximum,std::int32_t water_level) noexcept {
    if(!owner)return E_POINTER;Clear_Selection(owner);auto* effect=Field<void*>(owner,0x68);if(!effect)return E_POINTER;
    static const bool trace_enabled=engine::development::Background()&&!engine::development::Environment("EAW_FORK_CAPTURE_FRAME").empty();
    static unsigned traced=0;const bool trace=trace_enabled&&traced<4&&_stricmp(Field<game_stl::String>(owner,0x48).c_str(),"PLANET")==0;
    if(trace){++traced;D3DCAPS9 caps{};const auto hr=Device()?Device()->GetDeviceCaps(&caps):E_POINTER;std::fprintf(stderr,"Fork planet technique policy: maximum=%d water=%d stored_ps=%x stored_vs=%x actual_ps=%lx actual_vs=%lx caps_hr=%lx\n",maximum,water_level,*Device_Info_Field<std::uint16_t,0xcc>(),*Device_Info_Field<std::uint16_t,0xc4>(),caps.PixelShaderVersion,caps.VertexShaderVersion,static_cast<unsigned long>(hr));std::fflush(stderr);}
    auto run=[&]()->HRESULT {
        Effect_Description info{};auto hr=Slot<HRESULT(*)(void*,Effect_Description*)>(effect,3)(effect,&info);if(FAILED(hr))return hr;
        void* selected=nullptr;int selected_lod=0;BOOL selected_sw=FALSE,selected_cpu=FALSE;
        for(unsigned i=0;i<info.Techniques;++i){auto* technique=Slot<void*(*)(void*,unsigned)>(effect,12)(effect,i);if(!technique)return E_FAIL;Technique_Description desc{};hr=Slot<HRESULT(*)(void*,void*,Technique_Description*)>(effect,5)(effect,technique,&desc);if(FAILED(hr))return hr;
            if(desc.Name&&_stricmp(desc.Name,"max_viewport")==0)continue;
            const char* name=nullptr;if(auto* a=Annotation(effect,technique,"LOD")){hr=Slot<HRESULT(*)(void*,void*,const char**)>(effect,51)(effect,a,&name);if(FAILED(hr))return hr;}
            const auto lod=Renderer_Name_Level(name);if(trace){std::fprintf(stderr,"Fork planet technique candidate: name=%s lod_name=%s lod=%d maximum=%d\n",desc.Name?desc.Name:"<missing>",name?name:"<none>",lod,maximum);std::fflush(stderr);}if(lod>maximum)continue;
            if(auto* a=Annotation(effect,technique,"WaterLOD")){int water=0;hr=Slot<HRESULT(*)(void*,void*,int*)>(effect,27)(effect,a,&water);if(FAILED(hr))return hr;if(water>water_level)continue;}
            bool filtered=false;
            for(unsigned filter=0;filter<10;++filter){char name_buffer[32];std::snprintf(name_buffer,sizeof name_buffer,"VENDOR_FILTER_%u",filter);auto* a=Annotation(effect,technique,name_buffer);if(!a)break;int vendor=0;hr=Slot<HRESULT(*)(void*,void*,int*)>(effect,27)(effect,a,&vendor);if(FAILED(hr))return hr;if(static_cast<unsigned>(vendor)==Device_Info_Field<D3DADAPTER_IDENTIFIER9,0x130>()->VendorId){filtered=true;break;}}
            if(filtered)continue;BOOL sw=FALSE,cpu=FALSE;hr=Boolean_Annotation(effect,technique,"SWVP",sw);if(FAILED(hr))return hr;hr=Boolean_Annotation(effect,technique,"CPUSKIN",cpu);if(FAILED(hr))return hr;
            auto* device=Device();if(sw&&!device)return E_POINTER;BOOL previous=FALSE;
            if(sw){previous=device->GetSoftwareVertexProcessing();hr=device->SetSoftwareVertexProcessing(TRUE);if(FAILED(hr))return hr;}
            const auto valid=Slot<HRESULT(*)(void*,void*)>(effect,60)(effect,technique);
            if(trace){std::fprintf(stderr,"Fork planet technique validation: name=%s status=%lx sw=%d cpu=%d\n",desc.Name?desc.Name:"<missing>",static_cast<unsigned long>(valid),int(sw),int(cpu));std::fflush(stderr);}
            if(sw){hr=device->SetSoftwareVertexProcessing(previous);if(FAILED(hr))return hr;}
            if(valid!=S_OK)continue;
            selected=technique;selected_lod=lod;selected_sw=sw;selected_cpu=cpu;break;
        }
        // Native 1401aead0 returns positive1 when no technique validates.
        // Keep the file-backed effect available for later quality reloads.
        if(!selected)return S_FALSE;
        hr=Slot<HRESULT(*)(void*,void*)>(effect,58)(effect,selected);if(FAILED(hr))return hr;
        Technique_Description desc{};hr=Slot<HRESULT(*)(void*,void*,Technique_Description*)>(effect,5)(effect,selected,&desc);if(FAILED(hr))return hr;
        Field<void*>(owner,0x70)=selected;Field<Technique_Description>(owner,0x78)=desc;Field<BOOL>(owner,0x88)=selected_sw;Field<BOOL>(owner,0x8c)=selected_cpu;Field<int>(owner,0x90)=selected_lod;
        if(desc.Passes>static_cast<unsigned>(std::numeric_limits<int>::max()))return E_FAIL;Field<unsigned>(owner,0x98)=Field<unsigned>(owner,0x9c)=desc.Passes;Field<int>(owner,0xa0)=-1;
        if(desc.Passes>1){auto* pass=Slot<void*(*)(void*,void*,unsigned)>(effect,14)(effect,selected,desc.Passes-1);if(!pass)return E_FAIL;BOOL cleanup=FALSE;hr=Boolean_Annotation(effect,pass,"AlamoCleanup",cleanup);if(FAILED(hr))return hr;if(cleanup){Field<unsigned>(owner,0x9c)=desc.Passes-1;Field<unsigned>(owner,0xa0)=desc.Passes-1;}}
        hr=Discover_Effect_Bindings(owner);if(FAILED(hr))return hr;return Collect_Effect_Textures(owner);
    };
    HRESULT status;try{status=run();}catch(const std::bad_alloc&){status=E_OUTOFMEMORY;}catch(...){status=E_FAIL;}
    if(FAILED(status))Clear_Selection(owner);return status;
}
}
#include "core/hook.hpp"
// Legacy two-argument entry remains registered by leaf_uu and supplies WaterLOD.
REIMPL_REPLACE(0x1401af630,engine::graphics::Collect_Effect_Textures);
REIMPL_REPLACE(0x1401afc70,engine::graphics::Set_Effect_Texture);
