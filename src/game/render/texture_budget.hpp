#pragma once
#include <atomic>
#include <algorithm>
#include <d3d9.h>
#include <cstdint>

namespace engine::graphics {
// Payload bytes, independent of D3D driver padding and managed copies.
// Do not change the recovered float counter used by the graphics benchmark.
inline std::atomic_uint64_t texture_payload{0}, hd_mesh_payload{0};
inline uint64_t Level_Bytes(UINT w,UINT h,D3DFORMAT fmt) noexcept {
    const uint64_t pixels=uint64_t(w)*h;
    switch(fmt) {
    case D3DFMT_DXT1:case D3DFMT_DXT2:case D3DFMT_DXT3:case D3DFMT_DXT4:case D3DFMT_DXT5:
        return uint64_t((w+3)/4)*((h+3)/4)*(fmt==D3DFMT_DXT1?8:16);
    case D3DFMT_A8:case D3DFMT_L8:case D3DFMT_P8:case D3DFMT_A4L4:return pixels;
    case D3DFMT_R5G6B5:case D3DFMT_A1R5G5B5:case D3DFMT_X1R5G5B5:case D3DFMT_A4R4G4B4:
    case D3DFMT_A8L8:case D3DFMT_L16:case D3DFMT_R16F:case D3DFMT_V8U8:return pixels*2;
    case D3DFMT_R8G8B8:return pixels*3;
    case D3DFMT_A16B16G16R16F:case D3DFMT_A16B16G16R16:case D3DFMT_G32R32F:return pixels*8;
    case D3DFMT_A32B32G32R32F:return pixels*16;
    default:return pixels*4;
    }
}
template<class T> uint64_t Texture_Bytes(T* resource) noexcept {
    D3DSURFACE_DESC desc{};
    if (!resource || FAILED(resource->GetLevelDesc(0,&desc))) return 0;
    const auto count=resource->GetLevelCount();
    uint64_t bytes=0;
    for (UINT level=0;level<count;++level) {
        bytes+=Level_Bytes(desc.Width,desc.Height,desc.Format);
        desc.Width=std::max(1u,desc.Width/2);
        desc.Height=std::max(1u,desc.Height/2);
    }
    return bytes;
}
}
