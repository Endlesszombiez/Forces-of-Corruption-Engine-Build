// Compile with texture_decode.cpp and the same Vulkan libraries as the engine.
#include "game/render/texture_decode.hpp"
#include "game/render/authored_mips.hpp"
#include "game/render/texture_budget.hpp"
#include "game/render/texture_conversion.hpp"
#include "game/application/development_session.hpp"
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
void pixels(IDirect3DDevice9* device,IDirect3DTexture9* texture,UINT rotation,int tolerance=0) {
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
        bool match=true;
        for(int shift:{0,8,16,24})match&=std::abs(int((actual>>shift)&255)-int((colors[(q+rotation)%4]>>shift)&255))<=tolerance;
        if(!match)std::fprintf(stderr,"pixel quadrant=%u actual=%08lx expected=%08lx\n",q,actual,colors[(q+rotation)%4]);
        require(match,"rendered texture pixels");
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

void generated_mip_checks(IDirect3DDevice9* device) {
    for (int format : {3, 5}) {
        auto data = image(1024, 1024, format, false);
        auto decode = [&]() {
            ComPtr<IDirect3DTexture9> out;
            check(g::Decode_Asset_Texture_2D(device, data.data(), UINT(data.size()), 0, true, &out));
            return out;
        };
        auto reference = decode();
        auto& root = engine::development::Current().Root;
        root = std::filesystem::current_path() / ("generated-" + std::to_string(format) + "-" + std::to_string(GetCurrentProcessId()));
        same_blocks(reference.Get(), decode().Get());
        g::Finish_Texture_Cache_Writes();
        auto restore = [&]() {
            g::TextureConversion probe;
            ComPtr<IDirect3DTexture9> out;
            out.Attach(probe.Try_Load(device, data.data(), UINT(data.size()), 1024, 1024,
                                     format==3 ? D3DFMT_DXT3 : D3DFMT_DXT5, &root));
            return out;
        };
        auto warm = restore();
        require(warm.Get()!=nullptr, "generated mip chain restored");
        same_blocks(reference.Get(), warm.Get());
        same_blocks(reference.Get(), decode().Get());
        pixels(device, warm.Get(), 0);
        data[137] ^= 1;
        require(!restore(), "changed mod source missed cache");
        data[137] ^= 1;
        const auto entry = std::filesystem::directory_iterator(root / "cache" / "generated-mips")->path();
        std::filesystem::resize_file(entry, 4);
        require(!restore(), "short generated chain rejected");
        same_blocks(reference.Get(), decode().Get());
        g::Finish_Texture_Cache_Writes();
        require(restore().Get()!=nullptr, "short generated chain repaired");
        // Simulate a queued miss. A different source occupies its first slot
        // between lookup and the asynchronous write.
        auto backup = entry;
        backup += ".saved";
        std::filesystem::rename(entry, backup);
        g::TextureConversion pending;
        require(!pending.Try_Load(device, data.data(), UINT(data.size()), 1024, 1024,
                                  format==3 ? D3DFMT_DXT3 : D3DFMT_DXT5, &root), "original slot empty");
        std::filesystem::rename(backup, entry);
        {
            std::fstream file(entry, std::ios::binary | std::ios::in | std::ios::out);
            file.seekg(2);
            const int value = file.get();
            require(value >= 0, "generated cache key readable");
            file.seekp(2);
            file.put(char(value ^ 1));
        }
        require(!restore(), "colliding source rejected");
        pending.Store(reference.Get());
        g::Finish_Texture_Cache_Writes();
        auto alternate = restore();
        require(alternate.Get()!=nullptr, "alternate slot found");
        same_blocks(reference.Get(), alternate.Get());
        require(std::filesystem::remove(entry), "primary remained occupied");
        auto after_eviction = restore();
        require(after_eviction.Get()!=nullptr, "alternate survives missing primary");
        same_blocks(reference.Get(), after_eviction.Get());
        root.clear();
    }
    std::puts("PASS generated mip bytes, source changes, asynchronous write and repair");
}

void modern_dds_checks(IDirect3DDevice9* device) {
    using namespace engine::graphics;
    require(Level_Bytes(8192,8192,D3DFMT_DXT1)==33554432 && Level_Bytes(1,1,D3DFMT_DXT5)==16 &&
            Level_Bytes(3,4,D3DFMT_R5G6B5)==24,"payload budget");
    for (UINT format:{28u,29u,71u,72u,74u,75u,77u,78u,87u,91u,98u,99u}) {
        constexpr UINT w=1024,h=512;
        const int legacy=format==71||format==72?1:format==74||format==75?3:5;
        auto data=image(w,h,legacy,false);
        data.insert(data.begin()+128,20,0);
        auto put=[&](int off,UINT v){std::memcpy(data.data()+off,&v,4);};
        put(84,0x30315844);put(128,format);put(132,3);put(140,1);
        if (format==28 || format==29 || format==87 || format==91) {
            data.resize(148+w*h*4);
            for(UINT y=0;y<h;++y)for(UINT x=0;x<w;++x) {
                auto c=colors[(y>=h/2)*2+(x>=w/2)];
                if(format<30)c=(c&0xff00ff00)|((c>>16)&255)|((c&255)<<16);
                put(148+4*(y*w+x),c);
            }
        }
        if (format>=98) {
            // Solid BC7 mode 6 blocks, matching both endpoints and zero indices.
            for (UINT y=0;y<h/4;++y) for(UINT x=0;x<w/4;++x) {
                auto* block=data.data()+148+16*(y*(w/4)+x);
                std::memset(block,0,16);
                auto c=colors[(y>=h/8)*2+(x>=w/8)];
                int bit=0;
                auto bits=[&](UINT v,int n){for(int j=0;j<n;++j,++bit)block[bit/8]|=BYTE(((v>>j)&1)<<(bit%8));};
                bits(64,7);
                for(int shift:{16,8,0,24})for(int i=0;i<2;++i)bits((c>>(shift+1))&127,7);
                bits(3,2);
            }
        }
        ComPtr<IDirect3DTexture9> texture;
        check(Decode_Asset_Texture_2D(device,data.data(),UINT(data.size()),0,true,&texture));
        pixels(device,texture.Get(),0,format>=98?1:0);
        require(texture->GetLevelCount()==11 && Texture_Bytes(texture.Get())>Level_Bytes(w,h,D3DFMT_DXT1),"DX10 mips");
        for (int corrupt:{132,140,128,0}) {
            auto bad=data;
            if (corrupt)bad[corrupt]=0;
            else bad.pop_back();
            IDirect3DTexture9* rejected=nullptr;
            require(FAILED(Decode_Asset_Texture_2D(device,bad.data(),UINT(bad.size()),0,true,&rejected)) &&
                    !rejected,"malformed DX10");
        }
        std::printf("PASS DX10 format=%u, rendered quadrants and rejection checks\n",format);
    }
}
void sampling_checks(IDirect3D9* api, IDirect3DDevice9* d, const D3DCAPS9& caps) {
    ComPtr<IDirect3DTexture9> tex;
    check(d->CreateTexture(128,128,0,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&tex,nullptr));
    for(int i=0;i<8;i++) {
        D3DLOCKED_RECT lr{};
        check(tex->LockRect(i,&lr,nullptr,0));
        for(int y=0;y<(128>>i);y++) for(int x=0;x<(128>>i);x++){
            DWORD v=i>=2?128:(((y<<i)&2)?255:0);
            ((DWORD*)((BYTE*)lr.pBits+y*lr.Pitch))[x]=0xff000000|(v*0x010101);
        }
        check(tex->UnlockRect(i));
    }
    check(d->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
    check(d->SetRenderState(D3DRS_ZENABLE,FALSE));
    check(d->SetRenderState(D3DRS_LIGHTING,FALSE));
    check(d->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS,TRUE));
    ComPtr<IDirect3DSurface9> dest,cpu;
    check(d->GetRenderTarget(0,&dest));
    check(d->CreateOffscreenPlainSurface(16,16,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,&cpu,nullptr));
    auto read=[&](bool edge) {
        check(d->GetRenderTargetData(dest.Get(),cpu.Get()));
        D3DLOCKED_RECT lock{};
        check(cpu->LockRect(&lock,nullptr,D3DLOCK_READONLY));
        int partial=0;int sums[2]={};
        for(int y=0;y<16;y++)for(int x=0;x<16;x++) {
            BYTE v=((BYTE*)lock.pBits)[y*lock.Pitch+x*4];
            partial+=(v>0 && v<255);
            sums[(y>>1)&1]+=v;
        }
        check(cpu->UnlockRect());
        return edge ? partial : (sums[1]-sums[0])/128;

    };
    check(d->SetFVF(D3DFVF_XYZRHW|D3DFVF_TEX1));
    check(d->SetTexture(0,tex.Get()));
    check(d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1));
    check(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE));
    // A horizontal footprint spans several texels. The alternating rows
    // should remain distinct vertically with enough anisotropic samples.
    for(int ratio:{4,8,16}) for(int af:{1,ratio}) {
        if (af>1 && !(caps.TextureFilterCaps&D3DPTFILTERCAPS_MINFANISOTROPIC)) continue;
        if(af>int(caps.MaxAnisotropy))continue;
        float u=ratio/8.f;
        const float q[][6]={{-.5f,-.5f,0,1,0,0},{15.5f,-.5f,0,1,u,0},{-.5f,15.5f,0,1,0,.125f},{15.5f,15.5f,0,1,u,.125f}};
        check(d->SetSamplerState(0,D3DSAMP_MINFILTER,af==1?D3DTEXF_LINEAR:D3DTEXF_ANISOTROPIC));
        check(d->SetSamplerState(0,D3DSAMP_MAXANISOTROPY,af));
        check(d->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR));
        check(d->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_LINEAR));
        check(d->BeginScene());check(d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,q,sizeof(q[0])));check(d->EndScene());
        const int contrast=read(false);
        require(af==1 ? contrast<32 : contrast>64,"anisotropic strip contrast");
        std::printf("PASS strip ratio=%d AF=%d contrast=%d\n",ratio,af,contrast);
    }
    check(d->SetTexture(0,nullptr));
    check(d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE));
    check(d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE));
    struct V{float x,y,z,w; DWORD col;};
    V tri[]={{-.5f,-.5f,0,1,0xffffffff},{15.5f,-.5f,0,1,0xffffffff},{-.5f,14.9f,0,1,0xffffffff}};
    for(int samples:{0,2,4,8}) {
        const auto type=D3DMULTISAMPLE_TYPE(samples);
        DWORD levels=0;
        if (FAILED(api->CheckDeviceMultiSampleType(0,D3DDEVTYPE_HAL,D3DFMT_A8R8G8B8,TRUE,type,&levels))) continue;
        ComPtr<IDirect3DSurface9> target;
        check(d->CreateRenderTarget(16,16,D3DFMT_A8R8G8B8,type,0,FALSE,&target,nullptr));
        check(d->SetRenderTarget(0,target.Get()));
        check(d->Clear(0,nullptr,D3DCLEAR_TARGET,0xff000000,1.f,0));
        check(d->BeginScene());
        check(d->DrawPrimitiveUP(D3DPT_TRIANGLELIST,1,tri,sizeof(tri[0])));
        check(d->EndScene());
        check(d->SetRenderTarget(0,dest.Get()));
        check(d->StretchRect(target.Get(),nullptr,dest.Get(),nullptr,D3DTEXF_NONE));
        const int partial=read(true);
        require(samples ? partial>0 : partial==0,"multisample edge resolve");
        std::printf("PASS triangle samples=%d intermediate=%d\n",samples,partial);
    }
}

void authored_checks(IDirect3DDevice9* device) {
    unsigned cases=0;
    for (bool varied:{false,true}) for (UINT w:{4u,32u,256u,1024u}) for (UINT h:{4u,128u,512u}) for (int format:{1,3,5}) {
        auto data=image(w,h,format);
        // Vary endpoints, alpha blocks, interpolation codes and edge padding.
        unsigned seed=w*1000003u+h*97u+format;
        if (varied) for (unsigned j=128;j<data.size();++j) {
            seed=1664525u*seed+1013904223u;
            data[j]=BYTE(seed>>24);
        }
        auto length=UINT(data.size());
        const auto type=format==1 ? D3DFMT_DXT1 : format==3 ? D3DFMT_DXT3 : D3DFMT_DXT5;
        const auto levels=std::bit_width((std::max)(w,h));
        g::dds::Chain chain;
        require(!chain.Parse(data.data(),length-1,w,h,levels,type),"short chain");
        require(!chain.Parse(data.data(),length,w,h,levels-1,type),"missing level");
        data[112]=2;
        require(!chain.Parse(data.data(),length,w,h,levels,type),"unsupported surface");
        data[112]=0;
        require(chain.Parse(data.data(),length,w,h,levels,type),"eligible chain");
        ComPtr<IDirect3DTexture9> texture,reference;
        check(g::Decode_Texture_2D(device,data.data(),length,~0u,~0u,~0u,0,D3DFMT_UNKNOWN,
                                   D3DPOOL_MANAGED,~0u,5,0,nullptr,nullptr,&reference));
        texture.Attach(chain.Upload(device,data.data()));
        if (!chain.Transfer(texture.Get(),data.data(),reference.Get())) {
            std::fprintf(stderr,"Failed %ux%u fmt=%d\n",w,h,format);
            require(false,"reference bytes");
        }
        D3DLOCKED_RECT lock{};
        check(texture->LockRect(levels-1,&lock,nullptr,0));
        *static_cast<BYTE*>(lock.pBits)^=1;
        check(texture->UnlockRect(levels-1));
        require(!chain.Transfer(texture.Get(),data.data(),reference.Get()),"tail corruption");
        ++cases;
    }
    std::printf("PASS %u authored chains\n",cases);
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
    check(api->CreateDevice(0,D3DDEVTYPE_HAL,window,D3DCREATE_SOFTWARE_VERTEXPROCESSING|D3DCREATE_NOWINDOWCHANGES,&pp,&device));
    D3DCAPS9 caps{};check(device->GetDeviceCaps(&caps));
    std::printf("Backend=%s limits=%lux%lu\n",vulkan?"Vulkan":"Direct3D9",caps.MaxTextureWidth,caps.MaxTextureHeight);
    require(caps.MaxTextureWidth>=8192 && caps.MaxTextureHeight>=8192,"8K hardware support required for validation");
    authored_checks(device.Get());
    if (argc>2 && std::strcmp(argv[2],"authored")==0) {
        device.Reset();
        require(!api.Detach()->Release(),"graphics references released");
        DestroyWindow(window);
        return 0;
    }
    modern_dds_checks(device.Get());
    conversion_checks(device.Get());
    generated_mip_checks(device.Get());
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
    sampling_checks(api.Get(),device.Get(),caps);
    device.Reset();const auto refs=api.Detach()->Release();require(!refs,"graphics references released");
    DestroyWindow(window);std::printf("PASS %u texture cases; device_refs=0\n",cases);
}
