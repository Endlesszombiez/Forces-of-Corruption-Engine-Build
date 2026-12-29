#include "game/render/texture_decode.hpp"
#include "game/render/texture_conversion.hpp"
#include "game/application/development_session.hpp"
#include <algorithm>
#include "modern_dds.hpp"
#include "authored_mips.hpp"
#include <cstdio>

namespace engine::graphics {
namespace {
constexpr DWORD Default=0xffffffffu;
struct Image_Info { UINT Width,Height,Depth,MipLevels;D3DFORMAT Format;D3DRESOURCETYPE ResourceType;UINT FileFormat; };
static_assert(sizeof(Image_Info)==28);
using Create2D=HRESULT(WINAPI*)(IDirect3DDevice9*,const void*,UINT,UINT,UINT,UINT,DWORD,D3DFORMAT,D3DPOOL,DWORD,DWORD,D3DCOLOR,Image_Info*,PALETTEENTRY*,IDirect3DTexture9**);
using CreateCube=HRESULT(WINAPI*)(IDirect3DDevice9*,const void*,UINT,IDirect3DCubeTexture9**);
using GetInfo=HRESULT(WINAPI*)(const void*,UINT,Image_Info*);
struct Decoder {
    HMODULE Module=nullptr;
    Create2D Texture2D=nullptr;
    CreateCube Cube=nullptr;
    GetInfo Info=nullptr;
    HRESULT Status=E_FAIL;
    Decoder() noexcept {
        // Load the Windows DirectX runtime explicitly. Never search game paths
        // or use the original executable's IAT/thunks.
        Module=LoadLibraryExW(L"d3dx9_43.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!Module){Status=HRESULT_FROM_WIN32(GetLastError());return;}
        Texture2D=reinterpret_cast<Create2D>(GetProcAddress(Module,"D3DXCreateTextureFromFileInMemoryEx"));
        Cube=reinterpret_cast<CreateCube>(GetProcAddress(Module,"D3DXCreateCubeTextureFromFileInMemory"));
        Info=reinterpret_cast<GetInfo>(GetProcAddress(Module,"D3DXGetImageInfoFromFileInMemory"));
        Status=Texture2D && Cube && Info ? S_OK : HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    ~Decoder(){if(Module)FreeLibrary(Module);}
};
Decoder& Image_Decoder() noexcept { static Decoder decoder;return decoder; }
}
dds::Chain::Surface_Load dds::Chain::Surface_Decoder() noexcept {
    static const auto load=[] {
        const auto module=Image_Decoder().Module;
        return module ? reinterpret_cast<Surface_Load>(GetProcAddress(module,"D3DXLoadSurfaceFromMemory")) : nullptr;
    }();
    return load;
}
HRESULT Decode_Texture_2D(IDirect3DDevice9* device,const void* data,UINT bytes,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,DWORD filter,DWORD mip_filter,D3DCOLOR color_key,void* image_info,PALETTEENTRY* palette,IDirect3DTexture9** output) noexcept {
    if(!device || !data || !bytes || !output)return D3DERR_INVALIDCALL;
    auto& decoder=Image_Decoder();if(FAILED(decoder.Status))return decoder.Status;
    return decoder.Texture2D(device,data,bytes,width,height,levels,usage,format,pool,filter,mip_filter,color_key,static_cast<Image_Info*>(image_info),palette,output);
}

HRESULT Decode_Texture_Cube(IDirect3DDevice9* device,const void* data,UINT bytes,IDirect3DCubeTexture9** output) noexcept {
    if(!device || !data || !bytes || !output)return D3DERR_INVALIDCALL;
    auto& decoder=Image_Decoder();if(FAILED(decoder.Status))return decoder.Status;
    return decoder.Cube(device,data,bytes,output);
}
Texture_Dimensions Fit_Texture_Dimensions(UINT width,UINT height,UINT reduction,const D3DCAPS9& caps) noexcept {
    // Halve both axes together to preserve the authored aspect ratio. Quality
    // reduction and hardware fallback select the same mip for DDS and TGA.
    Texture_Dimensions size{width,height,(std::min)(reduction,31u)};
    size.Width=(std::max)(1u,width>>size.Reduction);
    size.Height=(std::max)(1u,height>>size.Reduction);
    if(!width || !height || !caps.MaxTextureWidth || !caps.MaxTextureHeight)return {};
    while(size.Width>caps.MaxTextureWidth || size.Height>caps.MaxTextureHeight) {
        size.Width=(std::max)(1u,size.Width/2);
        size.Height=(std::max)(1u,size.Height/2);
        ++size.Reduction;
    }
    return size;
}
HRESULT Decode_Asset_Texture_2D(IDirect3DDevice9* device,const void* data,UINT bytes,UINT reduction,bool mipmaps,IDirect3DTexture9** output) noexcept {
    if(!output)return D3DERR_INVALIDCALL;
    *output=nullptr;
    if(!device || !data || !bytes)return D3DERR_INVALIDCALL;
    auto& decoder=Image_Decoder();if(FAILED(decoder.Status))return decoder.Status;
    std::vector<BYTE> converted;
    const auto* source=static_cast<const BYTE*>(data);
    if (bytes>=88 && !std::memcmp(source,"DDS ",4) && !std::memcmp(source+84,"DX10",4)) {
        try {
            if (!dds::Convert(source,bytes,converted)) return D3DERR_INVALIDCALL;
            data=converted.data(); bytes=UINT(converted.size());
        } catch (...) {return E_OUTOFMEMORY;}
    }
    Image_Info info{};
    auto status=decoder.Info(data,bytes,&info);
    if(FAILED(status))return status;
    // Only the default full-quality 2D DDS path produces this cache format.
    // Other quality levels, cube maps and non-DDS inputs always use D3DX.
    TextureConversion conversion;
    constexpr UINT dds = 4; // D3DXIFF_DDS
    if (mipmaps && !reduction && info.FileFormat == dds && info.ResourceType == D3DRTYPE_TEXTURE) {
        // Cache the decoder's exact generated levels only for single-level
        // DXT inputs. Resolution and mod precedence have already been applied.
        const auto* root = info.MipLevels <= 1 ? &development::Current().Root : nullptr;
        if (auto* restored = conversion.Try_Load(device, data, bytes, info.Width, info.Height, info.Format, root)) {
            *output = restored;
            return S_OK;
        }
    }
    // Only a matching authored chain can bypass D3DX filtering. The upload
    // happens on the original device owner, with one COM reference staged.
    static const int direct=[]() noexcept {
        try {
            const auto option=development::Background() ? development::Environment("EAW_FORK_AUTHORED_MIPS") : "";
            return option=="verify" ? 2 : option=="1" ? 1 : 0;
        } catch (...) { return 0; }
    }();
    engine::graphics::dds::Chain chain;
    Microsoft::WRL::ComPtr<IDirect3DTexture9> staged;
    if (direct && mipmaps && !reduction && info.FileFormat==dds && info.ResourceType==D3DRTYPE_TEXTURE &&
        chain.Parse(data,bytes,info.Width,info.Height,info.MipLevels,info.Format)) {
        staged.Attach(chain.Upload(device,data));
        if (!staged) std::fprintf(stderr,"Fork authored fallback bytes=%u\n",bytes);
        else if (direct==1) {
            std::fprintf(stderr,"Fork authored upload bytes=%u levels=%u\n",bytes,chain.count);
            *output=staged.Detach();
            return S_OK;
        }
    }
    // Retain legacy decoder behavior for existing, smaller assets.
    const bool hd=info.Width>=4096 || info.Height>=4096;
    Texture_Dimensions size{Default,Default,reduction&31u};
    if(hd) {
        D3DCAPS9 caps{};
        status=device->GetDeviceCaps(&caps);if(FAILED(status))return status;
        size=Fit_Texture_Dimensions(info.Width,info.Height,mipmaps?reduction:0,caps);
        if(!size.Width || !size.Height)return D3DERR_INVALIDCALL;
    }
    // Explicit dimensions prevent implicit decoder scaling. DDS mip skipping
    // selects the source mip; the requested size also reduces non-DDS images.
    const DWORD filter=((size.Reduction&31u)<<26)|5u;
    IDirect3DTexture9* created=nullptr;
    status=Decode_Texture_2D(device,data,bytes,size.Width,size.Height,mipmaps?Default:1u,
        0,D3DFMT_UNKNOWN,D3DPOOL_MANAGED,Default,filter,0,nullptr,nullptr,&created);
    if(FAILED(status)){if(created)created->Release();return status;}
    if(!created)return E_FAIL;
    if(hd) {
        D3DSURFACE_DESC desc{};
        status=created->GetLevelDesc(0,&desc);
        if(FAILED(status) || desc.Width!=size.Width || desc.Height!=size.Height) {
            std::fprintf(stderr,"HD texture size rejected: source=%ux%u requested=%ux%u actual=%ux%u\n",
                info.Width,info.Height,size.Width,size.Height,desc.Width,desc.Height);
            created->Release();return FAILED(status)?status:D3DERR_INVALIDCALL;
        }
        std::fprintf(stderr,"HD texture uploaded: source=%ux%u actual=%ux%u mips=%lu reduction=%u\n",
            info.Width,info.Height,desc.Width,desc.Height,created->GetLevelCount(),size.Reduction);
    }
    if (staged) {
        const bool match=chain.Transfer(staged.Get(),data,created);
        std::fprintf(stderr,"Fork authored compare bytes=%u levels=%u match=%u\n",bytes,chain.count,unsigned(match));
    }
    if (status == S_OK) conversion.Store(created);
    *output=created;
    return S_OK;
}
}
