#include "game/render/effect_loading.hpp"
#include "game/render/effect_annotations.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/effect_include.hpp"
#include "game/io/file_class.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/effect_techniques.hpp"
#include "game/render/device_state.hpp"
#include <unknwn.h>
#include <d3d9.h>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <new>
#include <utility>
namespace engine::graphics {
namespace {
template<class T> T& Field(void* owner,std::size_t offset) { return *reinterpret_cast<T*>(static_cast<std::byte*>(owner)+offset); }
template<class T> const T& Field(const void* owner,std::size_t offset) { return *reinterpret_cast<const T*>(static_cast<const std::byte*>(owner)+offset); }
template<class Fn> Fn Slot(void* object,unsigned index) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]); }
struct Pending_Effect { IUnknown* Value=nullptr;~Pending_Effect(){if(Value)Value->Release();} };
struct Pending_Name {
    game_stl::String Value;
    Pending_Name(){game_stl::Construct_Empty(&Value);}
    ~Pending_Name(){game_stl::Tidy(&Value);}
    void Copy(const char* text,std::size_t size) {
        if(size==std::numeric_limits<std::size_t>::max())throw std::bad_alloc();
        if(size<16)std::memcpy(Value.Buffer,text,size+1);
        else { Value.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(size+1));Value.Capacity=size;std::memcpy(Value.Pointer,text,size+1); }
        Value.Size=size;
    }
    void Copy(const game_stl::String& text) { Copy(text.c_str(),text.Size); }
};
HRESULT Cache_And_Select(void* owner,int maximum,int water) {
    const auto status=Cache_Effect_Parameters(owner);if(FAILED(status))return status;
    return Select_Effect_Technique(owner,maximum,water);
}
}
HRESULT Prepare_Loaded_Effect(void* owner,int maximum,int water_level) noexcept {
    if(!owner)return E_POINTER;Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);
    const auto status=Read_Effect_Annotations(owner);if(FAILED(status))return status;
    return Cache_And_Select(owner,maximum,water_level);
}
HRESULT Clone_Effect_Resource(void* owner,const void* source,int maximum,int water_level) noexcept {
    if(!owner||!source)return E_POINTER;if(owner==source)return E_INVALIDARG;
    auto* input=Field<IUnknown*>(source,0x68);auto* device=Device();if(!input||!device)return E_POINTER;
    try {
        Pending_Effect pending;
        auto status=Slot<HRESULT(*)(void*,void*,IUnknown**)>(input,77)(input,device,&pending.Value);if(FAILED(status))return status;
        if(!pending.Value)return E_FAIL;Pending_Name name;name.Copy(Field<game_stl::String>(source,0x48));
        Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);
        auto*& resource=Field<IUnknown*>(owner,0x68);if(resource)resource->Release();resource=std::exchange(pending.Value,nullptr);
        std::swap(Field<game_stl::String>(owner,0x48),name.Value);
        // Phase and metadata may have runtime overrides. Clone their current
        // values together rather than retaining metadata from the destination.
        for(auto offset:{0x20,0x24,0x94})Field<int>(owner,offset)=Field<int>(source,offset);
        status=Cache_And_Select(owner,maximum,water_level);
        if(FAILED(status)){Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);}return status;
    } catch(const std::bad_alloc&) { return E_OUTOFMEMORY; } catch(...) { return E_FAIL; }
}
namespace {
// D3DX may translate include callback failures into a generic compile error.
// Keep allocation failure distinct so reload cannot silently replace a working
// material with the fallback when an include allocation runs out of memory.
struct Loading_Include {
    const Effect_Include_Vtable* Vtable;
    Effect_Include_Handler Handler{};
    HRESULT Failure=S_OK;
    static std::uint32_t Open(void* self,std::uintptr_t kind,const char* name,const void* parent,void** data,std::uint32_t* bytes) noexcept {
        auto& include=*static_cast<Loading_Include*>(self);
        const auto result=Open_Effect_Include(&include.Handler,kind,name,parent,data,bytes);
        if(FAILED(static_cast<HRESULT>(result))&&include.Failure!=E_OUTOFMEMORY)include.Failure=static_cast<HRESULT>(result);
        return result;
    }
    static std::int32_t Close(void* self,void* data) noexcept {
        return Close_Effect_Include(&static_cast<Loading_Include*>(self)->Handler,data);
    }
    explicit Loading_Include(const char* path) {
        static const Effect_Include_Vtable callbacks{Open,Close};Vtable=&callbacks;
        Construct_Effect_Include(&Handler,path);
    }
};
void Report(const Effect_Load_Options& options,const char* text) noexcept {
    if(options.Diagnostic)options.Diagnostic(options.Diagnostic_Context,text);
    else OutputDebugStringA(text);
}
void Report_Compile(const Effect_Load_Options& options,IUnknown* diagnostics) noexcept {
    if(!diagnostics)return;
    auto* text=Slot<const char*(*)(void*)>(diagnostics,3)(diagnostics);
    if(text)Report(options,text);
}
}
HRESULT Load_Effect_File(void* owner,const char* name,const char* path,void* context,
    const Effect_Load_Options& options) noexcept {
    if(!owner||!name||!path)return E_POINTER;
    auto* device=Device();if(!device)return E_POINTER;
    try {
        Pending_Name pending_name,pending_path;
        pending_name.Copy(name,std::strlen(name));pending_path.Copy(path,std::strlen(path));
        Loading_Include includes(pending_path.Value.c_str());
        Pending_Effect pending,diagnostics;
        HRESULT status=HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
        {
            FileClass file(pending_path.Value.c_str());
            if(file.Open(FILE_ACCESS_READ,false)) {
                const auto bytes=file.Size();
                if(bytes>static_cast<unsigned>(INT_MAX))status=HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
                else {
                    std::unique_ptr<void,void(*)(void*)> source(foundation::Allocate(bytes?bytes:1),foundation::Deallocate);
                    unsigned read=0;status=S_OK;
                    while(read<bytes) {
                        const auto count=file.Read(static_cast<std::byte*>(source.get())+read,bytes-read);
                        if(count<=0){status=HRESULT_FROM_WIN32(ERROR_READ_FAULT);break;}
                        read+=static_cast<unsigned>(count);
                    }
                    if(!file.Close())status=HRESULT_FROM_WIN32(ERROR_READ_FAULT);
                    if(SUCCEEDED(status)) {
                        Report(options,"alD3dEffect::Load -- Loading Effect: ");Report(options,pending_path.Value.c_str());Report(options,"\r\n");
                        // Keep the recovered0x100 compiler option; cloned effects
                        // require NOT_CLONEABLE0x800 to remain unset.
                        status=Create_D3DX_Effect(device,source.get(),bytes,nullptr,&includes,0x100,Effect_Pool(),&pending.Value,&diagnostics.Value);
                        Report_Compile(options,diagnostics.Value);
                    }
                }
            }
        }
        if(status==E_OUTOFMEMORY||status==D3DERR_OUTOFVIDEOMEMORY||includes.Failure==E_OUTOFMEMORY)
            return includes.Failure==E_OUTOFMEMORY?E_OUTOFMEMORY:status;
        if(FAILED(status)) {
            Report(options,"*** WARNING *** alD3dEffect::Load - Failed to load effect ");Report(options,pending_name.Value.c_str());
            Report(options," [");Report(options,pending_path.Value.c_str());Report(options,"]\r\n");
            if(pending.Value){pending.Value->Release();pending.Value=nullptr;}
            const auto fallback=Solid_Color_Effect_Source();
            status=Create_D3DX_Effect(device,fallback.data(),static_cast<unsigned>(fallback.size()),nullptr,nullptr,0,nullptr,&pending.Value,nullptr);
            if(FAILED(status))return status;
        }
        if(!pending.Value)return E_FAIL;
        Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);
        auto*& old=Field<IUnknown*>(owner,0x68);if(old)old->Release();old=std::exchange(pending.Value,nullptr);
        std::swap(Field<game_stl::String>(owner,0x48),pending_name.Value);
        std::swap(Field<game_stl::String>(owner,0x188),pending_path.Value);
        Field<void*>(owner,0x1a8)=context;++Field<unsigned>(owner,0x1b0);
        auto*& old_source=Field<void*>(owner,0x1b8);foundation::Deallocate(old_source);old_source=nullptr;
        status=Prepare_Loaded_Effect(owner,options.Maximum,options.Water_Level);
        if(FAILED(status)){Clear_Effect_Selection(owner);Clear_Effect_Parameter_Values(owner);}
        else status=S_OK; // Native Load canonicalizes nonnegative selection results to0.
        return status;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
    catch(const std::length_error&){return HRESULT_FROM_WIN32(ERROR_FILENAME_EXCED_RANGE);}
    catch(...){return E_FAIL;}
}

}
