#include "game/render/display_enumeration.hpp"
#include "game/render/window_state.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
#include <wrl/client.h>
namespace g=engine::graphics;
namespace {
using U32=std::uint32_t;using Array=g::Display_Array;
struct Failure {U32 Status;};
void Append(Array* a,const void* value){auto status=foundation::Append_Mode_Array(a,reinterpret_cast<std::uintptr_t>(value));if(status)throw Failure{status};}
template<class T> T* At(Array* a,U32 i){return static_cast<T*>(foundation::Mode_Array_Element(a,i));}
void Clean(Array* p){foundation::Destroy_Mode_Array(p);}
void Clean(g::Display_Combination* p){g::Destroy_Display_Combination(*p);}
void Clean(g::Display_Device* p){g::Destroy_Display_Device(*p);}
void Clean(g::Display_Adapter* p){g::Destroy_Display_Adapter(*p);}
template<class T> struct Delete {void operator()(T* p)const noexcept{if(p){Clean(p);foundation::Deallocate(p);}}};
template<class T> using Owned=std::unique_ptr<T,Delete<T>>;
template<class T> Owned<T> New(){return Owned<T>(new(foundation::Allocate(sizeof(T))) T{});}
Array* New_Array(int kind,int stride){auto p=New<Array>();foundation::Initialize_Mode_Array(p.get(),kind,stride);return p.release();}
void Free_Array(Array*& p){Delete<Array>{}(p);p=nullptr;}
U32 Component_Bits(U32 f){switch(f){case 20:case 21:case 22:return 8;case 23:case 24:case 25:return 5;case 26:case 30:return 4;case 27:case 29:return 2;case 31:case 35:return 10;default:return 0;}}
U32 Alpha_Bits(U32 f){switch(f){case 21:case 29:return 8;case 25:return 1;case 26:return 4;case 31:case 35:return 2;default:return 0;}}
U32 Depth_Bits(U32 f){switch(f){case 71:return 32;case 73:return 15;case 75:case 77:case 79:return 24;case 80:return 16;default:return 0;}}
U32 Stencil_Bits(U32 f){switch(f){case 73:return 1;case 75:return 8;case 79:return 4;default:return 0;}}
void Build_Depth(g::Display_Enumeration& e,g::Display_Combination& c){
    for(U32 depth:{80u,73u,77u,75u,79u,71u}){
        const auto format=static_cast<D3DFORMAT>(depth);
        if(Depth_Bits(depth)<e.Minimum_Depth_Bits || Stencil_Bits(depth)<e.Minimum_Stencil_Bits)continue;
        if(SUCCEEDED(e.D3D->CheckDeviceFormat(c.Adapter,c.Type,c.Adapter_Format,D3DUSAGE_DEPTHSTENCIL,D3DRTYPE_SURFACE,format)) && SUCCEEDED(e.D3D->CheckDepthStencilMatch(c.Adapter,c.Type,c.Adapter_Format,c.Back_Buffer_Format,format)))Append(c.Depth,&depth);
    }
}
void Build_Combinations(g::Display_Enumeration& e,g::Display_Device& d,Array* formats){
    for(U32 i=0;i<formats->Count;++i)for(U32 back:{21u,22u,35u,23u,25u,24u}){
        if(Alpha_Bits(back)<e.Minimum_Alpha_Bits)continue;
        for(U32 windowed=0;windowed<2;++windowed){
            if(windowed?e.Skip_Windowed:e.Skip_Fullscreen)continue;
            const auto adapter_format=static_cast<D3DFORMAT>(*At<U32>(formats,i));const auto buffer_format=static_cast<D3DFORMAT>(back);
            if(FAILED(e.D3D->CheckDeviceType(d.Adapter,d.Type,adapter_format,buffer_format,windowed)))continue;
            auto c=New<g::Display_Combination>();c->Adapter=d.Adapter;c->Type=d.Type;c->Adapter_Format=adapter_format;c->Back_Buffer_Format=buffer_format;c->Windowed=static_cast<std::uint8_t>(windowed);
            c->Depth=New_Array(0,4);c->Samples=New_Array(0,4);c->Qualities=New_Array(0,4);c->Conflicts=New_Array(0,8);c->Processing=New_Array(0,4);c->Intervals=New_Array(0,4);
            if(e.Use_Depth){Build_Depth(e,*c);if(!c->Depth->Count)continue;}
            for(U32 sample=0;sample<=16;++sample){DWORD quality=0;if(SUCCEEDED(e.D3D->CheckDeviceMultiSampleType(c->Adapter,c->Type,c->Back_Buffer_Format,windowed,static_cast<D3DMULTISAMPLE_TYPE>(sample),&quality))){Append(c->Samples,&sample);Append(c->Qualities,&quality);}}
            if(!c->Samples->Count)continue;
            for(U32 j=0;j<c->Depth->Count;++j)for(U32 k=0;k<c->Samples->Count;++k){U32 depth=*At<U32>(c->Depth,j),sample=*At<U32>(c->Samples,k);if(FAILED(e.D3D->CheckDeviceMultiSampleType(c->Adapter,c->Type,static_cast<D3DFORMAT>(depth),windowed,static_cast<D3DMULTISAMPLE_TYPE>(sample),nullptr))){U32 pair[]={depth,sample};Append(c->Conflicts,pair);}}
            auto accept=[&](U32 processing){return !e.Accept || e.Accept(&d.Caps,processing,c->Back_Buffer_Format);};
            if(d.Caps.DevCaps&D3DDEVCAPS_HWTRANSFORMANDLIGHT){if((d.Caps.DevCaps&D3DDEVCAPS_PUREDEVICE) && accept(3)){U32 x=3;Append(c->Processing,&x);}if(accept(2)){U32 x=2;Append(c->Processing,&x);}if(e.Allow_Mixed && accept(1)){U32 x=1;Append(c->Processing,&x);}}
            if(accept(0)){U32 x=0;Append(c->Processing,&x);}if(!c->Processing->Count)continue;
            for(U32 interval:{0x80000000u,0u,1u,2u,4u,8u}){if(windowed && (((interval-2u)&0xfffffff9u)==0) && interval!=6)continue;if(!interval || (d.Caps.PresentationIntervals&interval))Append(c->Intervals,&interval);}
            Append(d.Combinations,c.get());c.release();
        }
    }
}
void Build_Devices(g::Display_Enumeration& e,g::Display_Adapter& a,Array* formats){
    for(auto type:{D3DDEVTYPE_HAL,D3DDEVTYPE_SW,D3DDEVTYPE_REF}){
        auto d=New<g::Display_Device>();d->Adapter=a.Index;d->Type=type;d->Combinations=New_Array(1,0);
        if(FAILED(e.D3D->GetDeviceCaps(a.Index,type,&d->Caps)))continue;
        Build_Combinations(e,*d,formats);if(d->Combinations->Count){Append(a.Devices,d.get());d.release();}
    }
}
template<class F> U32 Status(F&& f)noexcept{try{f();return 0;}catch(const Failure& e){return e.Status;}catch(const std::bad_alloc&){return 0x8007000eu;}catch(...){return 0x80004005u;}}
struct Enumeration_Owner {g::Display_Enumeration& Value;Enumeration_Owner():Value(*new(static_cast<void*>(g::Windows().Enumeration)) g::Display_Enumeration){g::Initialize_Display_Enumeration(&Value);}~Enumeration_Owner(){g::Clear_Display_Enumeration(Value);}};
}
namespace engine::graphics {
Display_Enumeration& Display_Enumeration_State() noexcept {static Enumeration_Owner owner;return owner.Value;}
Requested_Display_Mode& Requested_Mode() noexcept {static Requested_Display_Mode value{};return value;}
unsigned char* Device_Info_Storage() noexcept {alignas(8) static unsigned char bytes[0x5a0]{};return bytes;}
HRESULT Refresh_Device_Information(IDirect3DDevice9* device) noexcept {
    if(!device)return D3DERR_INVALIDCALL;
    Microsoft::WRL::ComPtr<IDirect3D9> api;Microsoft::WRL::ComPtr<IDirect3DSurface9> surface;
    D3DDEVICE_CREATION_PARAMETERS creation{};D3DCAPS9 caps{};D3DADAPTER_IDENTIFIER9 identifier{};D3DSURFACE_DESC description{};
    auto status=device->GetCreationParameters(&creation);if(FAILED(status))return status;
    status=device->GetDeviceCaps(&caps);if(FAILED(status))return status;
    status=device->GetDirect3D(&api);if(FAILED(status))return status;
    status=api->GetAdapterIdentifier(creation.AdapterOrdinal,0,&identifier);if(FAILED(status))return status;
    status=device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&surface);if(FAILED(status))return status;
    status=surface->GetDesc(&description);if(FAILED(status))return status;
    std::memcpy(Device_Info_Field<void>(),&caps,sizeof caps);std::memcpy(Device_Info_Field<void,0x130>(),&identifier,sizeof identifier);std::memcpy(Device_Info_Field<void,0x580>(),&description,sizeof description);return S_OK;
}
void* Initialize_Display_Enumeration(void* self) noexcept {
    auto& e=*static_cast<Display_Enumeration*>(self);e.Adapters=nullptr;e.Minimum_Width=640;e.Minimum_Height=480;e.Minimum_Component_Bits=5;e.Minimum_Alpha_Bits=0;e.Minimum_Depth_Bits=24;e.Minimum_Stencil_Bits=1;e.Use_Depth=1;e.Allow_Mixed=0;e.Skip_Fullscreen=0;e.Skip_Windowed=0;e.Formats=nullptr;return self;
}
void Destroy_Display_Combination(Display_Combination& c) noexcept {for(auto** p:{&c.Depth,&c.Samples,&c.Qualities,&c.Conflicts,&c.Processing,&c.Intervals})Free_Array(*p);}
void Destroy_Display_Device(Display_Device& d) noexcept {if(d.Combinations){for(U32 i=0;i<d.Combinations->Count;++i)Delete<Display_Combination>{}(At<Display_Combination>(d.Combinations,i));Free_Array(d.Combinations);}}
void Destroy_Display_Adapter(Display_Adapter& a) noexcept {Free_Array(a.Modes);if(a.Devices){for(U32 i=0;i<a.Devices->Count;++i)Delete<Display_Device>{}(At<Display_Device>(a.Devices,i));Free_Array(a.Devices);}}
void Clear_Display_Enumeration(Display_Enumeration& e) noexcept {
    if(e.Adapters){
        if(reinterpret_cast<void*>(&e)==static_cast<void*>(Windows().Enumeration))for(auto offset:{0x8u,0x10u,0x18u,0x50u,0x58u,0x60u})*reinterpret_cast<void**>(Windows().Display+offset)=nullptr;
        for(U32 i=0;i<e.Adapters->Count;++i)Delete<Display_Adapter>{}(At<Display_Adapter>(e.Adapters,i));Free_Array(e.Adapters);
    }
    Free_Array(e.Formats);
}
std::int32_t Compare_Display_Modes(const void* a,const void* b) noexcept {
    U32 x[4],y[4];std::memcpy(x,a,sizeof x);std::memcpy(y,b,sizeof y);
    for(unsigned i:{0u,1u,3u,2u})if(x[i]!=y[i])return i==3?(static_cast<std::int32_t>(x[i])>static_cast<std::int32_t>(y[i])?1:-1):(x[i]>y[i]?1:-1);return 0;
}
std::uint32_t Enumerate_Displays(Display_Enumeration& e) noexcept {
    if(!e.D3D)return 0x80004005u;
    Display_Enumeration next=e;next.Adapters=nullptr;next.Formats=nullptr;
    struct Cleanup{Display_Enumeration& Value;~Cleanup(){Clear_Display_Enumeration(Value);}} cleanup{next};
    const auto status=Status([&]{
        next.Adapters=New_Array(1,0);next.Formats=New_Array(0,4);for(U32 f:{22u,24u,23u,35u})Append(next.Formats,&f);
        auto formats=New<Array>();foundation::Initialize_Mode_Array(formats.get(),0,4);
        for(U32 index=0;index<next.D3D->GetAdapterCount();++index){
            auto a=New<Display_Adapter>();a->Index=index;a->Modes=New_Array(0,sizeof(D3DDISPLAYMODE));a->Devices=New_Array(1,0);
            if(FAILED(next.D3D->GetAdapterIdentifier(index,0,&a->Identifier)))continue;
            formats->Count=0;
            for(U32 i=0;i<next.Formats->Count;++i){auto format=static_cast<D3DFORMAT>(*At<U32>(next.Formats,i));const auto count=next.D3D->GetAdapterModeCount(index,format);
                for(U32 j=0;j<count;++j){D3DDISPLAYMODE mode{};if(FAILED(next.D3D->EnumAdapterModes(index,format,j,&mode)))continue;if(mode.Width<next.Minimum_Width || mode.Height<next.Minimum_Height || Component_Bits(mode.Format)<next.Minimum_Component_Bits)continue;Append(a->Modes,&mode);if(!foundation::Mode_Array_Contains(formats.get(),&mode.Format))Append(formats.get(),&mode.Format);}
            }
            if(a->Modes->Count>1){auto* first=At<D3DDISPLAYMODE>(a->Modes,0);std::sort(first,first+a->Modes->Count,[](const auto& x,const auto& y){return Compare_Display_Modes(&x,&y)<0;});}
            Build_Devices(next,*a,formats.get());if(a->Devices->Count){Append(next.Adapters,a.get());a.release();}
        }
    });
    if(status)return status;
    Clear_Display_Enumeration(e);e.Adapters=next.Adapters;e.Formats=next.Formats;next.Adapters=nullptr;next.Formats=nullptr;return 0;
}
REIMPL_REPLACE(0x1401a97f0,engine::graphics::Initialize_Display_Enumeration);
REIMPL_REPLACE(0x1401a9df0,engine::graphics::Compare_Display_Modes);
}
namespace leaf {
std::uint32_t Enumerate_Adapters_RR(void* self){return g::Enumerate_Displays(*static_cast<g::Display_Enumeration*>(self));}
std::uint32_t Enumerate_Adapter_Devices_RR(void* self,void* adapter,void* formats){return Status([&]{Build_Devices(*static_cast<g::Display_Enumeration*>(self),*static_cast<g::Display_Adapter*>(adapter),static_cast<Array*>(formats));});}
std::uint32_t Enumerate_Device_Combinations_RP(void* self,void* device,void* formats){return Status([&]{Build_Combinations(*static_cast<g::Display_Enumeration*>(self),*static_cast<g::Display_Device*>(device),static_cast<Array*>(formats));});}
void Enumerate_Depth_Formats_NO(void* self,void* combination){Build_Depth(*static_cast<g::Display_Enumeration*>(self),*static_cast<g::Display_Combination*>(combination));}
void Destroy_Tables_RG(void* self){g::Clear_Display_Enumeration(*static_cast<g::Display_Enumeration*>(self));}
void Destroy_Nested_Tables_KW(void* self){g::Destroy_Display_Adapter(*static_cast<g::Display_Adapter*>(self));}
void* Delete_Table_Children_KW(void* self,std::uint32_t flags){g::Destroy_Display_Device(*static_cast<g::Display_Device*>(self));if(flags&1)foundation::Deallocate(self);return self;}
void* Delete_Display_Combination(void* self,std::uint32_t flags){g::Destroy_Display_Combination(*static_cast<g::Display_Combination*>(self));if(flags&1)foundation::Deallocate(self);return self;}
void Initialize_Global_Display_Enumeration(){(void)g::Display_Enumeration_State();}
void Destroy_Global_Display_Enumeration(){g::Clear_Display_Enumeration(g::Display_Enumeration_State());}
void* Native_Device_Caps(){return g::Device_Info_Field<void>();}
void* Native_Adapter_Identifier(){return g::Device_Info_Field<void,0x130>();}
REIMPL_REPLACE(0x1401a98e0,leaf::Enumerate_Adapters_RR);
REIMPL_REPLACE(0x1401a89a0,leaf::Enumerate_Adapter_Devices_RR);
REIMPL_REPLACE(0x1401a8af0,leaf::Enumerate_Device_Combinations_RP);
REIMPL_REPLACE(0x1401a92a0,leaf::Enumerate_Depth_Formats_NO);
REIMPL_REPLACE(0x1401a9830,leaf::Destroy_Tables_RG);
REIMPL_REPLACE(0x1401a8570,leaf::Destroy_Nested_Tables_KW);
REIMPL_REPLACE(0x1401a9f20,leaf::Delete_Table_Children_KW);
REIMPL_REPLACE(0x1401a9e30,leaf::Delete_Display_Combination);
REIMPL_REPLACE(0x140013980,leaf::Initialize_Global_Display_Enumeration);
REIMPL_REPLACE(0x1407eb4a0,leaf::Destroy_Global_Display_Enumeration);
REIMPL_REPLACE(0x1401771b0,leaf::Native_Device_Caps);
REIMPL_REPLACE(0x1401771c0,leaf::Native_Adapter_Identifier);
}
