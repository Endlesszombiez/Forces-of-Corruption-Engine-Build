#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/texture_pipeline.hpp"
namespace engine::graphics {
// Recovered two-word descriptor. The first word is opaque and zero in the
// shipped records; only the parent link at+8 and identity comparisons are used.
struct Texture_Runtime_Type {
    std::uintptr_t Opaque;
    const Texture_Runtime_Type* Base;
};
const Texture_Runtime_Type* Texture_Base_Type() noexcept;
const Texture_Runtime_Type* Texture_2D_Type() noexcept;
const Texture_Runtime_Type* Texture_Cube_Type() noexcept;
std::string Texture_Path_Base(const char* path);
void* Construct_Texture_2D(void* storage);
HRESULT Create_Empty_Texture(UINT width,UINT height,UINT levels,D3DFORMAT format,IDirect3DTexture9** output) noexcept;
HRESULT Copy_Texture_Surface(IDirect3DSurface9* destination,IDirect3DSurface9* source) noexcept;
HRESULT Filter_Texture(IDirect3DTexture9* texture) noexcept;
bool Save_Texture_DDS(IDirect3DBaseTexture9* texture,const char* filename) noexcept;
}
class alTexture : public RefCountClass, public MultiLinkedListMember {
public:
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
};
static_assert(sizeof(alTexture)==0x20);
class alD3dTexture : public alTexture {
public:
    alD3dTexture();
    ~alD3dTexture() override;
    virtual const engine::graphics::Texture_Runtime_Type* Runtime_Type() const noexcept;
    virtual void Reload_File(std::uint32_t quality);
    virtual std::uint32_t Kind() const noexcept = 0;
    virtual IDirect3DBaseTexture9* Native_Texture() const noexcept = 0;
    virtual HRESULT Create_GPU() noexcept = 0;
    virtual bool Save_DDS(const char* filename) const noexcept;
    engine::graphics::Texture_Resource_Fields& Resource_Fields() noexcept;
    void Schedule_Create();
    std::string Name; //+20
    std::uint64_t Date; //+40
    std::string Label; //+48: normalized reload path with .tga suffix
    std::uint8_t Mipmaps; //+68
    std::uint8_t Reserved69[7];
    engine::graphics::Encoded_Texture_Source* Source; //+70
};
class alD3dTexture2D : public alD3dTexture {
public:
    alD3dTexture2D();
    explicit alD3dTexture2D(IDirect3DTexture9* texture);
    ~alD3dTexture2D() override;
    void Destroy() override;
    const engine::graphics::Texture_Runtime_Type* Runtime_Type() const noexcept override;
    std::uint32_t Kind() const noexcept override;
    IDirect3DBaseTexture9* Native_Texture() const noexcept override;
    HRESULT Create_GPU() noexcept override;
    IDirect3DTexture9* Resource; //+78
    std::uint8_t Flag80; //only this byte initialized by recovered constructors
    std::uint8_t Reserved81[0x17];
};
class alD3dTextureCube : public alD3dTexture {
public:
    alD3dTextureCube();
    explicit alD3dTextureCube(IDirect3DCubeTexture9* texture);
    ~alD3dTextureCube() override;
    const engine::graphics::Texture_Runtime_Type* Runtime_Type() const noexcept override;
    std::uint32_t Kind() const noexcept override;
    IDirect3DBaseTexture9* Native_Texture() const noexcept override;
    HRESULT Create_GPU() noexcept override;
    IDirect3DCubeTexture9* Resource; //+78
};
static_assert(offsetof(alD3dTexture,Name)==0x20);
static_assert(offsetof(alD3dTexture,Date)==0x40);
static_assert(offsetof(alD3dTexture,Label)==0x48);
static_assert(offsetof(alD3dTexture,Mipmaps)==0x68);
static_assert(offsetof(alD3dTexture,Source)==0x70);
static_assert(sizeof(alD3dTexture)==0x78);
static_assert(offsetof(alD3dTexture2D,Resource)==0x78);
static_assert(offsetof(alD3dTexture2D,Flag80)==0x80);
static_assert(sizeof(alD3dTexture2D)==0x98);
static_assert(offsetof(alD3dTextureCube,Resource)==0x78);
static_assert(sizeof(alD3dTextureCube)==0x80);
