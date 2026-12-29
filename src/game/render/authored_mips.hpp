#pragma once
#include <d3d9.h>
#include <algorithm>
#include <bit>
#include <cstring>
#include <wrl/client.h>

namespace engine::graphics::dds {
// Already encoded, tightly packed, full mip chains only. D3DX still
// identifies the source. Every unsupported layout uses the normal decoder.
struct Chain {
    struct Level { unsigned width,height,offset,stride,rows; };
    Level levels[14];
    unsigned count=0;
    D3DFORMAT format=D3DFMT_UNKNOWN;

    bool Parse(const void* bytes,unsigned length,unsigned width,unsigned height,
               unsigned mips,D3DFORMAT type) noexcept {
        count=0;
        if (!bytes || length<128 || !std::has_single_bit(width) || !std::has_single_bit(height) ||
            width<4 || height<4 || width>8192 || height>8192 ||
            mips!=unsigned(std::bit_width((std::max)(width,height))) ||
            (type!=D3DFMT_DXT1 && type!=D3DFMT_DXT3 && type!=D3DFMT_DXT5)) return false;
        unsigned header[32];
        std::memcpy(header,bytes,sizeof header);
        if (header[0]!=0x20534444 || header[1]!=124 || header[3]!=height || header[4]!=width ||
            header[6]>1 || header[7]!=mips || header[19]!=32 || header[20]!=4 ||
            header[21]!=unsigned(type) || header[28] || (header[27]&0x401008)!=0x401008 ||
            (header[2]&0x21007)!=0x21007) return false;
        unsigned offset=128;
        for (unsigned i=0;i<mips;++i) {
            const unsigned w=(std::max)(1u,width>>i), h=(std::max)(1u,height>>i);
            const unsigned stride=((w+3)/4)*(type==D3DFMT_DXT1 ? 8u : 16u);
            const unsigned rows=(h+3)/4;
            if (rows*stride>length-offset) return false;
            levels[i]={w,h,offset,stride,rows};
            offset+=rows*stride;
        }
        if (offset!=length) return false;
        count=mips;
        format=type;
        return true;
    }

    // Check all pitches, actual formats, device properties and byte ranges
    // before use. An incomplete upload is never attached to an engine asset.
    using Surface_Load=HRESULT(WINAPI*)(IDirect3DSurface9*,const PALETTEENTRY*,const RECT*,
        const void*,D3DFORMAT,UINT,const PALETTEENTRY*,const RECT*,DWORD,D3DCOLOR);
    static Surface_Load Surface_Decoder() noexcept;
    static bool Tail(IDirect3DTexture9* texture,unsigned i,const Level& mip,
                     D3DFORMAT format,const BYTE* input) noexcept {
        // Partial DXT blocks are recompressed by D3DX. Preserve the decoder's
        // endpoint choice and edge padding by invoking its surface path.
        const auto load=Surface_Decoder();
        Microsoft::WRL::ComPtr<IDirect3DSurface9> surface;
        if (!load || FAILED(texture->GetSurfaceLevel(i,&surface))) return false;
        RECT area{0,0,LONG(mip.width),LONG(mip.height)};
        // D3DX_DEFAULT includes dithering. FILTER_NONE matches solid colors
        // but changes endpoints and interpolation codes in textured blocks.
        constexpr DWORD default_filter=0xffffffffu;
        return SUCCEEDED(load(surface.Get(),nullptr,nullptr,input,format,mip.stride,nullptr,&area,default_filter,0));
    }

    bool Transfer(IDirect3DTexture9* texture,const void* data,IDirect3DTexture9* reference=nullptr) const noexcept {
        if (!count || !texture || !data || texture->GetLevelCount()!=count ||
            (reference && reference->GetLevelCount()!=count)) return false;
        for (unsigned i=0;i<count;++i) {
            const auto& mip=levels[i];
            auto valid_desc=[&](IDirect3DTexture9* object) {
                D3DSURFACE_DESC desc{};
                return SUCCEEDED(object->GetLevelDesc(i,&desc)) && desc.Format==format &&
                    desc.Width==mip.width && desc.Height==mip.height && desc.Pool==D3DPOOL_MANAGED && !desc.Usage;
            };
            if (!valid_desc(texture) || (reference && !valid_desc(reference))) return false;
            const auto* input=static_cast<const BYTE*>(data)+mip.offset;
            if (!reference && (mip.width<4 || mip.height<4)) {
                if (!Tail(texture,i,mip,format,input)) return false;
                continue;
            }
            D3DLOCKED_RECT lock{},source{};
            if (FAILED(texture->LockRect(i,&lock,nullptr,reference ? D3DLOCK_READONLY : 0))) return false;
            bool valid=lock.pBits && lock.Pitch>=int(mip.stride);
            if (reference) {
                if (FAILED(reference->LockRect(i,&source,nullptr,D3DLOCK_READONLY))) valid=false;
                else {
                    valid=valid && source.pBits && source.Pitch>=int(mip.stride);
                    for (unsigned y=0;valid && y<mip.rows;++y)
                        valid=!std::memcmp(static_cast<BYTE*>(lock.pBits)+size_t(y)*lock.Pitch,
                            static_cast<BYTE*>(source.pBits)+size_t(y)*source.Pitch,mip.stride);
                    if (FAILED(reference->UnlockRect(i))) valid=false;
                }
            } else if (valid && unsigned(lock.Pitch)==mip.stride) {
                std::memcpy(lock.pBits,input,mip.rows*mip.stride);
            } else if (valid) {
                for (unsigned y=0;y<mip.rows;++y)
                    std::memcpy(static_cast<BYTE*>(lock.pBits)+size_t(y)*lock.Pitch,input+y*mip.stride,mip.stride);
            }
            if (FAILED(texture->UnlockRect(i)) || !valid) return false;
        }
        return true;
    }

    IDirect3DTexture9* Upload(IDirect3DDevice9* device,const void* data) const noexcept {
        D3DCAPS9 caps{};
        if (!count || FAILED(device->GetDeviceCaps(&caps)) || caps.MaxTextureWidth<levels[0].width ||
            caps.MaxTextureHeight<levels[0].height || (caps.TextureCaps&D3DPTEXTURECAPS_SQUAREONLY)) return nullptr;
        Microsoft::WRL::ComPtr<IDirect3DTexture9> texture;
        if (FAILED(device->CreateTexture(levels[0].width,levels[0].height,count,0,format,D3DPOOL_MANAGED,
                                         &texture,nullptr)) || !Transfer(texture.Get(),data)) return nullptr;
        return texture.Detach();
    }
};
}
