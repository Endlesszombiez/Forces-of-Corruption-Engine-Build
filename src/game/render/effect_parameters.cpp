#include "effect_parameters.hpp"
#include "effect_records.hpp"
#include "game/foundation/memory.hpp"
#include <d3d9.h>
#include <unknwn.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
namespace engine::graphics {
namespace {
template<class T> T& Field(void* self,std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);
}
template<class Fn> Fn Slot(void* self,unsigned slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}
struct Effect_Description {const char* Creator;std::uint32_t Parameters,Techniques,Functions;};
static_assert(sizeof(Effect_Description)==0x18);
void Append(Effect_Parameter_Vector& v,const Effect_Parameter& record) {
    if(v.Last==v.End) {
        const auto count=v.First?static_cast<std::size_t>(v.Last-v.First):0;
        const auto capacity=v.First?static_cast<std::size_t>(v.End-v.First):0;
        constexpr auto maximum=std::numeric_limits<std::size_t>::max()/sizeof(record);
        if(count==maximum)throw std::bad_array_new_length();
        const auto grown=capacity>maximum-capacity/2?maximum:capacity+capacity/2;
        const auto next=std::max(count+1,grown);
        auto* data=static_cast<Effect_Parameter*>(game_stl::Allocate_Bytes(next*sizeof(record)));
        if(count)std::memcpy(data,v.First,count*sizeof(record));
        if(v.First)game_stl::Free_Storage(&v);
        v={data,data+count,data+next};
    }
    *v.Last++=record;
}
struct Pending_Value {
    Effect_Parameter Record{};
    ~Pending_Value(){foundation::Deallocate(Record.Data);}
};
std::uint32_t instance_count=0;
}
std::uint32_t* Effect_Instance_Count_Field() noexcept {return &instance_count;}
Effect_Parameter_Vector& Effect_Parameters(void* effect) noexcept {
    return Field<Effect_Parameter_Vector>(effect,0x170);
}
void Clear_Effect_Parameter_Values(void* effect) noexcept {
    auto& v=Effect_Parameters(effect);
    for(auto* p=v.First;p!=v.Last;++p) {foundation::Deallocate(p->Data);p->Data=nullptr;}
    v.Last=v.First;
}
void Destroy_Effect_Parameters(void* effect) noexcept {
    Clear_Effect_Parameter_Values(effect);auto& v=Effect_Parameters(effect);
    if(v.First)game_stl::Free_Storage(&v);
}
HRESULT Cache_Effect_Parameters(void* self) noexcept {
    Clear_Effect_Parameter_Values(self);
    auto* effect=Field<void*>(self,0x68);if(!effect)return E_POINTER;
    auto run=[&]()->HRESULT {
        Effect_Description description{};
        auto hr=Slot<HRESULT(*)(void*,Effect_Description*)>(effect,3)(effect,&description);
        if(FAILED(hr))return hr;
        for(std::uint32_t i=0;i<description.Parameters;++i) {
            auto* handle=Slot<void*(*)(void*,void*,std::uint32_t)>(effect,8)(effect,nullptr,i);
            if(!handle)return D3DERR_INVALIDCALL;
            if(!Slot<void*(*)(void*,void*,const char*)>(effect,19)(effect,handle,"UIName"))continue;
            Pending_Value pending;auto& record=pending.Record;record.Handle=handle;
            hr=Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&record.Description);
            if(FAILED(hr))return hr;
            if(record.Description.Class<=3) {
                record.Data=foundation::Allocate(record.Description.Bytes);
                hr=Slot<HRESULT(*)(void*,void*,void*,std::uint32_t)>(effect,21)(effect,handle,record.Data,0xffffffffu);
                if(FAILED(hr))return hr;
            }
            Append(Effect_Parameters(self),record);record.Data=nullptr;
        }
        return S_OK;
    };
    HRESULT result;
    try {result=run();}catch(const std::bad_alloc&) {result=E_OUTOFMEMORY;}catch(...) {result=E_FAIL;}
    if(FAILED(result))Clear_Effect_Parameter_Values(self);
    return result;
}
void* Clear_Effect_Engine_Parameters(void* effect) {
    auto& v=Field<game_stl::Vector<void*>>(effect,0x138);
    std::size_t i=0;
    while(v.First!=v.Last && i<static_cast<std::size_t>(v.Last-v.First)) {
        if(auto* parameter=v.First[i])Slot<void*(*)(void*,std::uint32_t)>(parameter,0)(parameter,1);
        v.First[i++]=nullptr;
    }
    v.Last=v.First;return v.First;
}
void Destroy_Effect_Engine_Parameters(void* effect) {
    Clear_Effect_Engine_Parameters(effect);
    auto& v=Field<game_stl::Vector<void*>>(effect,0x138);
    if(v.First)game_stl::Free_Storage(&v);
}
void Destroy_Effect_Contents(void* self) {
    Clear_Effect_Engine_Parameters(self);Clear_Effect_Parameter_Values(self);
    auto*& effect=Field<IUnknown*>(self,0x68);if(effect){effect->Release();effect=nullptr;}
    auto*& source=Field<void*>(self,0x1b8);foundation::Deallocate(source);source=nullptr;
    --instance_count;
    auto& cached=Field<game_stl::Vector<void*>>(self,0x1c0);if(cached.First)game_stl::Free_Storage(&cached);
    game_stl::Tidy(&Field<game_stl::String>(self,0x188));
    Destroy_Effect_Parameters(self);
    Destroy_Effect_Texture_Vector(static_cast<std::byte*>(self)+0x150);
    Destroy_Effect_Engine_Parameters(self);
    game_stl::Tidy(&Field<game_stl::String>(self,0x48));
}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401aff70,engine::graphics::Cache_Effect_Parameters);
REIMPL_REPLACE(0x1401b00c0,engine::graphics::Clear_Effect_Parameter_Values);
REIMPL_REPLACE(0x1401af060,engine::graphics::Clear_Effect_Engine_Parameters);
