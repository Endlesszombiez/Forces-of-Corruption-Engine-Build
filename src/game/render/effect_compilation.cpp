#include "effect_compilation.hpp"
#include "material_frame.hpp"
#include "device.hpp"
#include "game/io/file_class.hpp"
#include "core/hook.hpp"
#include <mutex>
#include <new>
namespace engine::graphics {
namespace {
struct Runtime {
    std::mutex Lock;HMODULE Module=nullptr;IUnknown* Pool=nullptr;
    ~Runtime(){if(Pool)Pool->Release();}
    // Retain the system module for process lifetime: callers may retain COM
    // effects or compilers beyond explicit pool shutdown.
    FARPROC Find(const char* name) {
        if(!Module)Module=LoadLibraryExW(L"d3dx9_43.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        return Module?GetProcAddress(Module,name):nullptr;
    }
};
Runtime& State(){static Runtime runtime;return runtime;}
FARPROC Find(const char* name){auto& s=State();std::lock_guard guard(s.Lock);return s.Find(name);}
struct Interface {
    IUnknown* Value=nullptr;
    ~Interface(){if(Value)Value->Release();}
    Interface()=default;Interface(const Interface&)=delete;Interface& operator=(const Interface&)=delete;
};
template<class Fn> Fn Slot(void* object,unsigned slot){return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);}
// Recovered built-in effect source. Exact original bytes are checked offline.
constexpr char Solid_Source[]="float4 m_solidColor  = {0.0f, 1.0f, 0.0f, 1.0f};technique TNoShader<  string LOD=\"FIXEDFUNCTION\";>{\tpass P0\t{\t\tMaterialAmbient  = (m_solidColor); \t\tMaterialDiffuse  = (m_solidColor); \t\tMaterialSpecular = (m_solidColor);\t\tMaterialEmissive = (m_solidColor); \t\tColorOp[0]   = SELECTARG1;\t\tColorArg1[0] = DIFFUSE;\t\tColorArg2[0] = DIFFUSE;\t\tAlphaOp[0]   = SELECTARG1;\t\tAlphaArg1[0] = DIFFUSE;\t\tAlphaArg2[0] = DIFFUSE;\t\tColorOp[1]   = DISABLE;\t\tAlphaOp[1]   = DISABLE;\t\tAlphaBlendEnable = FALSE;\t\tDestBlend = ZERO;\t\tSrcBlend = ONE;\t\tVertexShader = NULL;\t\tPixelShader  = NULL;\t}}";
}
HRESULT Create_D3DX_Effect(void* device,const void* source,std::uint32_t size,const void* defines,void* includes,std::uint32_t flags,void* pool,IUnknown** effect,IUnknown** diagnostics) noexcept {
    if(diagnostics)*diagnostics=nullptr;if(!effect)return E_POINTER;*effect=nullptr;
    try {
        using Create=HRESULT(WINAPI*)(void*,const void*,UINT,const void*,void*,DWORD,void*,IUnknown**,IUnknown**);
        auto create=reinterpret_cast<Create>(Find("D3DXCreateEffect"));
        const auto hr=create?create(device,source,size,defines,includes,flags,pool,effect,diagnostics):HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
        if (SUCCEEDED(hr) && *effect) materials::d3dx.Register(*effect);
        return hr;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Initialize_Effect_Pool() noexcept {
    try {
        auto& s=State();std::lock_guard guard(s.Lock);if(s.Pool)return S_OK;
        using Create=HRESULT(WINAPI*)(IUnknown**);auto create=reinterpret_cast<Create>(s.Find("D3DXCreateEffectPool"));
        if(!create)return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
        IUnknown* pool=nullptr;const auto result=create(&pool);
        if(SUCCEEDED(result))s.Pool=pool;else if(pool)pool->Release();return result;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
IUnknown* Effect_Pool() noexcept {return State().Pool;}
std::uint32_t Release_Effect_Pool() noexcept {
    auto& s=State();std::lock_guard guard(s.Lock);auto* pool=s.Pool;s.Pool=nullptr;return pool?pool->Release():0;
}
std::string_view Solid_Color_Effect_Source() noexcept {return {Solid_Source,sizeof(Solid_Source)-1};}
HRESULT Create_Solid_Color_Effect(void* storage) noexcept {
    if(!storage)return E_POINTER;auto source=Solid_Color_Effect_Source();
    auto** output=reinterpret_cast<IUnknown**>(static_cast<unsigned char*>(storage)+0x68);
    return Create_D3DX_Effect(Device(),source.data(),static_cast<std::uint32_t>(source.size()),nullptr,nullptr,0,nullptr,output,nullptr);
}
std::uintptr_t Compile_Effect_File(const char* source,const char* destination) noexcept {
    if(!source || !destination)return static_cast<std::uint32_t>(E_INVALIDARG);
    try {
        using Create=HRESULT(WINAPI*)(const char*,const void*,void*,DWORD,IUnknown**,IUnknown**);
        auto create=reinterpret_cast<Create>(Find("D3DXCreateEffectCompilerFromFileA"));
        if(!create)return static_cast<std::uint32_t>(HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND));
        Interface compiler,diagnostics,binary,compile_diagnostics;
        auto status=create(source,nullptr,nullptr,0x100,&compiler.Value,&diagnostics.Value);
        if(FAILED(status))return static_cast<std::uint32_t>(status);
        using Compile=HRESULT(*)(void*,DWORD,IUnknown**,IUnknown**);
        status=Slot<Compile>(compiler.Value,59)(compiler.Value,0x100,&binary.Value,&compile_diagnostics.Value);
        if(FAILED(status))return static_cast<std::uint32_t>(status);
        const auto bytes=Slot<UINT(*)(void*)>(binary.Value,4)(binary.Value);
        const auto data=Slot<void*(*)(void*)>(binary.Value,3)(binary.Value);
        FileClass output(destination);if(!output.Open(FILE_ACCESS_WRITE,false))return static_cast<std::uint32_t>(HRESULT_FROM_WIN32(ERROR_OPEN_FAILED));
        if(output.Write(data,bytes)!=static_cast<int>(bytes) || !output.Close())return static_cast<std::uint32_t>(E_FAIL);
        return S_OK;
    }catch(const std::bad_alloc&){return static_cast<std::uint32_t>(E_OUTOFMEMORY);}catch(...){return static_cast<std::uint32_t>(E_FAIL);}
}
REIMPL_REPLACE(0x14018aca0,engine::graphics::Effect_Pool);
REIMPL_REPLACE(0x1401ae9c0,engine::graphics::Create_Solid_Color_Effect);
REIMPL_REPLACE(0x14018ab60,engine::graphics::Compile_Effect_File);
}
