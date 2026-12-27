#pragma once
#include "shader_source.hpp"
#include <d3d11.h>
#include <algorithm>
#include <bit>
#include <vector>

namespace engine::graphics::dds {
using Microsoft::WRL::ComPtr;
// Windows WARP decodes BC7 in small tiles. The game device remains D3D9 or
// DXVK. No D3D11 object or untrusted shader is accepted from an asset.
class BC7 {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<ID3D11ComputeShader> shader;
    ComPtr<ID3D11Texture2D> source,destination,readback;
    ComPtr<ID3D11ShaderResourceView> srv;
    ComPtr<ID3D11UnorderedAccessView> uav;
    static constexpr UINT edge=512;
public:
    bool Initialize() {
        static const auto library=LoadLibraryExW(L"d3d11.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        static const auto create=library?reinterpret_cast<decltype(&D3D11CreateDevice)>(
            GetProcAddress(library,"D3D11CreateDevice")):nullptr;
        constexpr D3D_FEATURE_LEVEL level=D3D_FEATURE_LEVEL_11_0;
        if (!create || FAILED(create(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,&level,1,
                D3D11_SDK_VERSION,&device,nullptr,&context))) return false;
        static auto code=Compile_Builtin(R"(
            Texture2D<float4> src:register(t0);
            RWTexture2D<uint> dst:register(u0);
            [numthreads(8,8,1)]
            void main(uint3 id:SV_DispatchThreadID) {
                uint4 v=uint4(round(saturate(src.Load(int3(id.xy,0)))*255));
                dst[id.xy]=v.b|(v.g<<8)|(v.r<<16)|(v.a<<24);
            })","cs_5_0");
        if (!code || FAILED(device->CreateComputeShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&shader))) return false;
        D3D11_TEXTURE2D_DESC desc{edge,edge,1,1,DXGI_FORMAT_BC7_UNORM,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE};
        if (FAILED(device->CreateTexture2D(&desc,nullptr,&source)) ||
            FAILED(device->CreateShaderResourceView(source.Get(),nullptr,&srv))) return false;
        desc.Format=DXGI_FORMAT_R32_UINT;
        desc.BindFlags=D3D11_BIND_UNORDERED_ACCESS;
        if (FAILED(device->CreateTexture2D(&desc,nullptr,&destination)) ||
            FAILED(device->CreateUnorderedAccessView(destination.Get(),nullptr,&uav))) return false;
        desc.BindFlags=0;
        desc.Usage=D3D11_USAGE_STAGING;
        desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
        if (FAILED(device->CreateTexture2D(&desc,nullptr,&readback))) return false;
        context->CSSetShader(shader.Get(),nullptr,0);
        context->CSSetShaderResources(0,1,srv.GetAddressOf());
        context->CSSetUnorderedAccessViews(0,1,uav.GetAddressOf(),nullptr);
        return true;
    }
    bool Decode(const BYTE* blocks,UINT width,UINT height,BYTE* output) {
        const UINT pitch=((width+3)/4)*16;
        for (UINT y=0;y<height;y+=edge) for (UINT x=0;x<width;x+=edge) {
            const UINT w=std::min(edge,width-x),h=std::min(edge,height-y);
            D3D11_BOX box{0,0,0,(w+3)&~3u,(h+3)&~3u,1};
            context->UpdateSubresource(source.Get(),0,&box,blocks+(y/4)*pitch+(x/4)*16,pitch,0);
            context->Dispatch((w+7)/8,(h+7)/8,1);
            box.right=w; box.bottom=h;
            context->CopySubresourceRegion(readback.Get(),0,0,0,0,destination.Get(),0,&box);
            D3D11_MAPPED_SUBRESOURCE mapped{};
            if (FAILED(context->Map(readback.Get(),0,D3D11_MAP_READ,0,&mapped))) return false;
            for (UINT j=0;j<h;++j)
                std::memcpy(output+((y+j)*width+x)*4,static_cast<BYTE*>(mapped.pData)+j*mapped.RowPitch,w*4);
            context->Unmap(readback.Get(),0);
        }
        return true;
    }
};

// Validate every authored level before allocating the output. Preserve encoded
// channel values for sRGB assets, leaving color-space selection to the material.
inline bool Convert(const BYTE* src,UINT size,std::vector<BYTE>& out) {
    if (size<148) return false;
    auto word=[&](int i){UINT value;std::memcpy(&value,src+i,4);return value;};
    const UINT w=word(16),h=word(12),levels=std::max(word(28),1u),format=word(128);
    if (word(4)!=124 || word(76)!=32 || word(132)!=3 || word(140)!=1 || (word(136)&4) ||
        !w || !h || w>8192 || h>8192 || levels>std::bit_width(std::max(w,h))) return false;
    const bool bc7=format==98 || format==99;
    const bool rgba=format==28 || format==29;
    const bool bgra=format==87 || format==91;
    const UINT fourcc=(format==71 || format==72)?D3DFMT_DXT1:(format==74 || format==75)?D3DFMT_DXT3:
        (format==77 || format==78)?D3DFMT_DXT5:0;
    if (!bc7 && !rgba && !bgra && !fourcc) return false;
    const UINT block=fourcc==D3DFMT_DXT1?8:16;
    auto bytes=[&](UINT x,UINT y){return rgba||bgra?x*y*4:((x+3)/4)*((y+3)/4)*block;};
    UINT encoded=0,decoded=0;
    for (UINT mip=0;mip<levels;++mip) {
        const UINT x=std::max(w>>mip,1u),y=std::max(h>>mip,1u);
        encoded+=bytes(x,y);
        decoded+=fourcc?bytes(x,y):x*y*4;
    }
    if (encoded>size-148) return false;
    BC7 converter;
    if (bc7 && !converter.Initialize()) return false;
    out.resize(128+decoded);
    std::memcpy(out.data(),src,128);
    auto set=[&](int i,UINT v){std::memcpy(out.data()+i,&v,4);};
    set(84,fourcc);
    if (fourcc) {
        std::memcpy(out.data()+128,src+148,encoded);
        return true;
    }
    set(8,(word(8)&~0x80000u)|8u); set(20,w*4); set(80,0x41); set(88,32);
    set(92,rgba?0xff:0xff0000); set(96,0xff00); set(100,rgba?0xff0000:0xff); set(104,0xff000000);
    if (!bc7) {std::memcpy(out.data()+128,src+148,decoded);return true;}
    UINT in=148,at=128;
    for (UINT mip=0;mip<levels;++mip) {
        const UINT x=std::max(w>>mip,1u),y=std::max(h>>mip,1u);
        if (!converter.Decode(src+in,x,y,out.data()+at)) return false;
        in+=bytes(x,y); at+=x*y*4;
    }
    return true;
}
}
