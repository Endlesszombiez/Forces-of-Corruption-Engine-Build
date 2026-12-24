#include "game/render/texture.hpp"
#include "game/render/device.hpp"
namespace engine::graphics {
namespace {
using Create=HRESULT(WINAPI*)(IDirect3DDevice9*,UINT,UINT,UINT,DWORD,D3DFORMAT,D3DPOOL,IDirect3DTexture9**);
using Copy=HRESULT(WINAPI*)(IDirect3DSurface9*,const PALETTEENTRY*,const RECT*,IDirect3DSurface9*,const PALETTEENTRY*,const RECT*,DWORD,D3DCOLOR);
using Filter=HRESULT(WINAPI*)(IDirect3DBaseTexture9*,const PALETTEENTRY*,UINT,DWORD);
using Save=HRESULT(WINAPI*)(const char*,UINT,IDirect3DBaseTexture9*,const PALETTEENTRY*);
struct Operations {
    HMODULE Module=LoadLibraryExW(L"d3dx9_43.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    Create New=Module?reinterpret_cast<Create>(GetProcAddress(Module,"D3DXCreateTexture")):nullptr;
    Copy Copy_Surface=Module?reinterpret_cast<Copy>(GetProcAddress(Module,"D3DXLoadSurfaceFromSurface")):nullptr;
    Filter Filter_Mips=Module?reinterpret_cast<Filter>(GetProcAddress(Module,"D3DXFilterTexture")):nullptr;
    Save Save_DDS=Module?reinterpret_cast<Save>(GetProcAddress(Module,"D3DXSaveTextureToFileA")):nullptr;
    ~Operations(){if(Module)FreeLibrary(Module);}
};
Operations& API(){static Operations api;return api;}
constexpr HRESULT Missing=HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}
HRESULT Create_Empty_Texture(UINT width,UINT height,UINT levels,D3DFORMAT format,IDirect3DTexture9** output) noexcept {
    if(!output || !Device())return D3DERR_INVALIDCALL;
    *output=nullptr;auto fn=API().New;
    return fn?fn(Device(),width,height,levels,0,format,D3DPOOL_MANAGED,output):Missing;
}
HRESULT Copy_Texture_Surface(IDirect3DSurface9* destination,IDirect3DSurface9* source) noexcept {
    if(!destination || !source)return D3DERR_INVALIDCALL;
    auto fn=API().Copy_Surface;return fn?fn(destination,nullptr,nullptr,source,nullptr,nullptr,0xffffffffu,0):Missing;
}
HRESULT Filter_Texture(IDirect3DTexture9* texture) noexcept {
    if(!texture)return D3DERR_INVALIDCALL;
    auto fn=API().Filter_Mips;return fn?fn(texture,nullptr,0xffffffffu,0xffffffffu):Missing;
}
bool Save_Texture_DDS(IDirect3DBaseTexture9* texture,const char* filename) noexcept {
    if(!texture || !filename)return false;
    auto fn=API().Save_DDS;return fn && SUCCEEDED(fn(filename,4,texture,nullptr));
}
}
