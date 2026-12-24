#pragma once
#include <cstddef>
#include <cstdint>
#include <d3d9.h>
class FileClass;
namespace engine::graphics {
struct Encoded_Texture_Source {
    std::uint32_t Mip_Reduction=0;
    std::uint32_t Reserved04=0;
    void* Data=nullptr;
    std::uint32_t Bytes=0;
    std::uint32_t Reserved14=0;
};
static_assert(sizeof(Encoded_Texture_Source)==0x18);
// View of fields shared by the recovered texture objects. The prefix, names,
// object virtual tables and derived fields are owned by their constructors;
// this pipeline never constructs, dispatches or destroys those objects.
struct Texture_Resource_Fields {
    std::uint8_t Prefix00[0x40];
    std::uint64_t Date;
    std::uint8_t Label48[0x20];
    std::uint8_t Mipmaps;
    std::uint8_t Reserved69[7];
    Encoded_Texture_Source* Source;
    IDirect3DBaseTexture9* Resource;
};
static_assert(offsetof(Texture_Resource_Fields,Date)==0x40);
static_assert(offsetof(Texture_Resource_Fields,Mipmaps)==0x68);
static_assert(offsetof(Texture_Resource_Fields,Source)==0x70);
static_assert(offsetof(Texture_Resource_Fields,Resource)==0x78);
static_assert(sizeof(Texture_Resource_Fields)==0x80);
// Successful staging replaces prior source only after a complete read/close.
// Failure leaves source, resource, options and timestamp unchanged.
bool Stage_Texture_Source(Texture_Resource_Fields& texture,FileClass& stream,std::uint32_t reduction,bool mipmaps);
void Release_Texture_Source(Texture_Resource_Fields& texture) noexcept;
// Native DirectX image decode bridge, also used by screenshot resampling.
// image_info, when supplied, is a28-byte D3DXIMAGE_INFO-compatible output.
HRESULT Decode_Texture_2D(IDirect3DDevice9* device,const void* data,UINT bytes,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,DWORD filter,DWORD mip_filter,D3DCOLOR color_key,void* image_info,PALETTEENTRY* palette,IDirect3DTexture9** output) noexcept;
// A decoder attempt consumes staged input. Failed decoding preserves the prior
// GPU resource and accounting. Missing device leaves input available for retry.
HRESULT Create_Texture_2D_Resource(Texture_Resource_Fields& texture) noexcept;
HRESULT Create_Texture_Cube_Resource(Texture_Resource_Fields& texture) noexcept;
// Derived teardown releases both pending encoded input and the COM resource.
void Release_Texture_2D_Storage(Texture_Resource_Fields& texture) noexcept;
void Release_Texture_Cube_Storage(Texture_Resource_Fields& texture) noexcept;
}
