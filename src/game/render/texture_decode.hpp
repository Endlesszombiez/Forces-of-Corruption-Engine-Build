#pragma once
#include <d3d9.h>
namespace engine::graphics {
// Native DirectX image decode bridge, also used by screenshot resampling.
// image_info, when supplied, is a 28-byte D3DXIMAGE_INFO-compatible output.
HRESULT Decode_Texture_2D(IDirect3DDevice9* device,const void* data,UINT bytes,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,DWORD filter,DWORD mip_filter,D3DCOLOR color_key,void* image_info,PALETTEENTRY* palette,IDirect3DTexture9** output) noexcept;
HRESULT Decode_Texture_Cube(IDirect3DDevice9* device,const void* data,UINT bytes,IDirect3DCubeTexture9** output) noexcept;
struct Texture_Dimensions {UINT Width=0,Height=0,Reduction=0;};
Texture_Dimensions Fit_Texture_Dimensions(UINT width,UINT height,UINT reduction,const D3DCAPS9& caps) noexcept;
// Large assets use explicit dimensions, quality reduction and device limits.
// Success transfers one COM reference; failure leaves output null.
HRESULT Decode_Asset_Texture_2D(IDirect3DDevice9* device,const void* data,UINT bytes,UINT reduction,bool mipmaps,IDirect3DTexture9** output) noexcept;
}
