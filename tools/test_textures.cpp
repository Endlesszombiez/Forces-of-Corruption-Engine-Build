// Compile with texture_decode.cpp and the same Vulkan libraries as the engine.
#include "game/render/texture_decode.hpp"
#include "game/render/texture_conversion.hpp"
#include <fstream>
#include <Windows.h>
#include <wrl/client.h>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using Microsoft::WRL::ComPtr;
namespace engine::graphics {IDirect3D9* Create_Vulkan_Api() noexcept;}
namespace g=engine::graphics;
void require(bool ok,const char* what) {if(!ok){std::fprintf(stderr,"FAIL %s\n",what);std::exit(1);}}
void check(HRESULT hr){if(FAILED(hr)){std::fprintf(stderr,"HRESULT %08lx\n",hr);std::exit(1);}}
constexpr DWORD colors[]={0xffff0000,0xff00ff00,0xff0000ff,0xffffffff};
constexpr WORD rgb565[]={0xf800,0x07e0,0x001f,0xffff};
std::vector<BYTE> image(UINT width,UINT height,int format,bool chain=true) {
    std::vector<BYTE> data;
    if(!format) {
        data.resize(18+size_t(width)*height*4);data[2]=2;
        data[12]=BYTE(width);data[13]=BYTE(width>>8);data[14]=BYTE(height);data[15]=BYTE(height>>8);
        data[16]=32;data[17]=0x28;
        for(UINT y=0;y<height;++y)for(UINT x=0;x<width;++x) {
            const DWORD c=colors[(y>=height/2)*2+(x>=width/2)];
            std::memcpy(data.data()+18+(size_t(y)*width+x)*4,&c,4);
        }
        return data;
    }
    UINT levels=1;if(chain)for(UINT n=(width>height?width:height);n>1;n/=2)++levels;
    DWORD header[32]{};header[0]=0x20534444;header[1]=124;header[2]=0xa1007;
    header[3]=height;header[4]=width;header[5]=((width+3)/4)*((height+3)/4)*(format==1?8:16);
    header[7]=levels;header[19]=32;header[20]=4;header[21]=format==1?0x31545844:format==3?0x33545844:0x35545844;
    header[27]=levels>1?0x401008:0x1000;
    data.resize(128);std::memcpy(data.data(),header,128);
    for(UINT mip=0;mip<levels;++mip) {
        const UINT columns=(width+3)/4,rows=(height+3)/4;
        for(UINT y=0;y<rows;++y)for(UINT x=0;x<columns;++x) {
            BYTE block[16]{};const UINT offset=format==1?0:8;
            if(format==3)std::memset(block,255,8);
            else if(offset)block[0]=255;
            const WORD c=rgb565[(((y>=rows/2)*2+(x>=columns/2))+mip)%4];
            std::memcpy(block+offset,&c,2);
            data.insert(data.end(),block,block+(format==1?8:16));
        }
        width=width>1?width/2:1;height=height>1?height/2:1;
    }
    return data;
}
void pixels(IDirect3DDevice9* device,IDirect3DTexture9* texture,UINT rotation) {
    struct Vertex {float x,y,z,rhw,u,v;};
    const Vertex quad[]={{-.5f,-.5f,0,1,0,0},{15.5f,-.5f,0,1,1,0},{-.5f,15.5f,0,1,0,1},{15.5f,15.5f,0,1,1,1}};
    check(device->SetTexture(0,texture));
    check(device->SetFVF(D3DFVF_XYZRHW|D3DFVF_TEX1));
    check(device->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1));
    check(device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE));
    check(device->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1));
    check(device->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE));
    check(device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT));
    check(device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT));
    check(device->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_NONE));
    check(device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
    check(device->SetRenderState(D3DRS_ZENABLE,FALSE));
    check(device->Clear(0,nullptr,D3DCLEAR_TARGET,0xff000000,1,0));
    check(device->BeginScene());check(device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex)));check(device->EndScene());
    ComPtr<IDirect3DSurface9> target,readback;
    check(device->GetRenderTarget(0,&target));
    check(device->CreateOffscreenPlainSurface(16,16,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,&readback,nullptr));
    check(device->GetRenderTargetData(target.Get(),readback.Get()));
    D3DLOCKED_RECT lock{};check(readback->LockRect(&lock,nullptr,D3DLOCK_READONLY));
    for(UINT q=0;q<4;++q) {
        DWORD actual;std::memcpy(&actual,static_cast<BYTE*>(lock.pBits)+(q/2?13:2)*lock.Pitch+(q%2?13:2)*4,4);
        if(actual!=colors[(q+rotation)%4])std::fprintf(stderr,"pixel quadrant=%u actual=%08lx expected=%08lx\n",q,actual,colors[(q+rotation)%4]);
        require(actual==colors[(q+rotation)%4],"rendered texture pixels");
    }
    check(readback->UnlockRect());check(device->SetTexture(0,nullptr));
}
void same_blocks(IDirect3DTexture9* a, IDirect3DTexture9* b) {
    require(a != b && a->GetLevelCount() == b->GetLevelCount(), "independent textures with equal mip counts");
    for (UINT i = 0; i < a->GetLevelCount(); ++i) {
        D3DSURFACE_DESC x{}, y{};
        check(a->GetLevelDesc(i, &x));
        check(b->GetLevelDesc(i, &y));
        require(x.Width == y.Width && x.Height == y.Height && x.Format == y.Format &&
                x.Pool == y.Pool && x.Usage == y.Usage, "matching mip descriptions");
        D3DLOCKED_RECT lhs{}, rhs{};
        check(a->LockRect(i, &lhs, nullptr, D3DLOCK_READONLY));
        check(b->LockRect(i, &rhs, nullptr, D3DLOCK_READONLY));
        for (UINT row = 0; row < (x.Height + 3) / 4; ++row)
            require(!std::memcmp(static_cast<BYTE*>(lhs.pBits) + row * lhs.Pitch,
                                 static_cast<BYTE*>(rhs.pBits) + row * rhs.Pitch,
                                 ((x.Width + 3) / 4) * 16), "matching DXT blocks");
        check(a->UnlockRect(i));
        check(b->UnlockRect(i));
    }
}

void conversion_checks(IDirect3DDevice9* device) {
    for (int format : {3, 5}) {
        auto data = image(1200, 1024, format);
        auto decode = [&](UINT reduction = 0, bool mips = true) {
            ComPtr<IDirect3DTexture9> out;
            check(g::Decode_Asset_Texture_2D(device, data.data(), UINT(data.size()), reduction, mips, &out));
            return out;
        };
        auto original = decode();
        // The test runner supplies its own fresh working directory.
        const auto profile = std::filesystem::current_path() / ("fixture-" + std::to_string(format) + "-" + std::to_string(GetCurrentProcessId()));
        g::CommandTextureScope scope(profile);
        auto first = decode();
        auto second = decode();
        require(scope.Hits() == 1 && scope.Writes() == 1, "cold and warm conversions");
        same_blocks(original.Get(), first.Get());
        same_blocks(original.Get(), second.Get());
        pixels(device, second.Get(), 0);
        decode(1);
        decode(0, false);
        require(scope.Hits() == 1 && scope.Writes() == 1, "quality and mip isolation");
        const auto entry = std::filesystem::directory_iterator(profile / "cache" / "command-textures")->path();
        {
            std::fstream file(entry, std::ios::binary | std::ios::in | std::ios::out);
            file.seekg(80);
            const int value = file.get();
            require(value >= 0, "cache payload readable");
            file.seekp(80);
            file.put(char(value ^ 1));
        }
        same_blocks(original.Get(), decode().Get());
        std::filesystem::resize_file(entry, 4);
        same_blocks(original.Get(), decode().Get());
        require(scope.Hits() == 1 && scope.Writes() == 3, "corrupt and truncated cache recovery");
        data[136] ^= 1;
        decode();
        require(scope.Hits() == 1 && scope.Writes() == 4, "changed data invalidates cache");
        const auto blocked = profile / "blocked";
        std::ofstream(blocked).put('x');
        g::CommandTextureScope unavailable(blocked);
        decode();
        require(!unavailable.Hits() && !unavailable.Writes(), "cache I/O failure is optional");
    }
    std::puts("PASS command texture conversions, all mip bytes, content changes and cache failures");
}

int main(int argc,char** argv) {
    D3DCAPS9 limits{};limits.MaxTextureWidth=4096;limits.MaxTextureHeight=2048;
    auto fit=g::Fit_Texture_Dimensions(8192,4096,0,limits);
    require(fit.Width==4096 && fit.Height==2048 && fit.Reduction==1,"hardware fallback");
    fit=g::Fit_Texture_Dimensions(8192,4096,4,limits);
    require(fit.Width==512 && fit.Height==256 && fit.Reduction==4,"quality selection");
    limits.MaxTextureWidth=0;require(!g::Fit_Texture_Dimensions(8192,8192,0,limits).Width,"invalid caps");
    const bool vulkan=argc>1 && std::strcmp(argv[1],"vulkan")==0;
    auto window=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"STATIC",L"",WS_POPUP,0,0,16,16,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    require(window && !IsWindowVisible(window),"hidden test window");
    ComPtr<IDirect3D9> api;api.Attach(vulkan?g::Create_Vulkan_Api():Direct3DCreate9(D3D_SDK_VERSION));require(bool(api),"graphics API");
    D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window;
    pp.BackBufferWidth=pp.BackBufferHeight=16;pp.BackBufferFormat=D3DFMT_A8R8G8B8;
    ComPtr<IDirect3DDevice9> device;
    check(api->CreateDevice(0,D3DDEVTYPE_HAL,window,D3DCREATE_SOFTWARE_VERTEXPROCESSING,&pp,&device));
    D3DCAPS9 caps{};check(device->GetDeviceCaps(&caps));
    std::printf("Backend=%s limits=%lux%lu\n",vulkan?"Vulkan":"Direct3D9",caps.MaxTextureWidth,caps.MaxTextureHeight);
    require(caps.MaxTextureWidth>=8192 && caps.MaxTextureHeight>=8192,"8K hardware support required for validation");
    conversion_checks(device.Get());
    UINT cases=0;
    for(UINT extent:{4096u,8192u})for(int format:{0,1,3,5}) {
        auto bytes=image(extent,extent,format);
        for(int option:{0,1,4,-1}) {
            ComPtr<IDirect3DTexture9> texture;
            check(g::Decode_Asset_Texture_2D(device.Get(),bytes.data(),UINT(bytes.size()),option<0?4:option,option>=0,&texture));
            D3DSURFACE_DESC desc{};check(texture->GetLevelDesc(0,&desc));
            const UINT reduction=option<0?0:option;
            require(desc.Width==(extent>>reduction) && desc.Height==desc.Width,"exact resolution");
            UINT expected=1;if(option>=0)for(UINT n=desc.Width;n>1;n/=2)++expected;
            require(texture->GetLevelCount()==expected,"complete mip chain");
            pixels(device.Get(),texture.Get(),format?reduction:0);
            std::printf("PASS %u %s quality=%d actual=%lu mips=%u pixels=4\n",extent,format==0?"TGA32":format==1?"DXT1":format==3?"DXT3":"DXT5",option,desc.Width,expected);++cases;
        }
    }
    // Non-square large textures, DDS without authored mips, and legacy assets.
    for(auto dims:{std::array<UINT,2>{8192,4096},{1024,512}}) {
        auto bytes=image(dims[0],dims[1],1,false);ComPtr<IDirect3DTexture9> texture;
        check(g::Decode_Asset_Texture_2D(device.Get(),bytes.data(),UINT(bytes.size()),0,true,&texture));
        D3DSURFACE_DESC desc{};check(texture->GetLevelDesc(0,&desc));
        require(desc.Width==dims[0] && desc.Height==dims[1],"rectangular texture");pixels(device.Get(),texture.Get(),0);++cases;
    }
    for(bool truncated:{false,true}) {
        auto bytes=image(4096,4096,1);bytes.resize(truncated?128:4);
        IDirect3DTexture9* output=nullptr;
        require(FAILED(g::Decode_Asset_Texture_2D(device.Get(),bytes.data(),UINT(bytes.size()),0,true,&output)) && !output,"malformed texture rejected");++cases;
    }
    device.Reset();const auto refs=api.Detach()->Release();require(!refs,"graphics references released");
    DestroyWindow(window);std::printf("PASS %u texture cases; device_refs=0\n",cases);
}
