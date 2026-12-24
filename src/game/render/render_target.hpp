#pragma once
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/device.hpp"
#include "game/render/render_target_state.hpp"
class alD3dTexture;
class alRenderTarget : public RefCountClass,public MultiLinkedListMember {
public:
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
};
class alDepthBuffer : public RefCountClass,public MultiLinkedListMember {
public:
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
};
class alD3dRenderTarget : public alRenderTarget {
public:
    alD3dRenderTarget();
    ~alD3dRenderTarget() override;
    void Destroy() override;
    HRESULT Recreate();
    HRESULT Release_GPU();
    HRESULT Bind(std::int32_t index,std::uint32_t face);
    HRESULT Unbind();
    IDirect3DSurface9* Get_Surface(std::uint32_t face) const;
    engine::graphics::Resource_Node Resource; //20
    alD3dTexture* Texture; //38
    IDirect3DSurface9* Saved; //40, owned reference while bound
    std::int32_t Index,Mode,Width,Height; //48..54: mode0 relative2D,1 absolute2D,2 cube
    float ScaleX,ScaleY; //58..5c
    std::uint32_t Format,Generation; //60..64
};
class alD3dDepthBuffer : public alDepthBuffer {
public:
    alD3dDepthBuffer();
    ~alD3dDepthBuffer() override;
    void Destroy() override;
    HRESULT Recreate();
    HRESULT Release_GPU();
    HRESULT Bind();
    HRESULT Unbind();
    engine::graphics::Resource_Node Resource; //20
    IDirect3DSurface9* Surface; //38
    IDirect3DSurface9* Saved; //40; may be null when no prior depth surface
    std::int32_t Absolute,Width,Height; //48..50
    float ScaleX,ScaleY; //54..58
    std::uint32_t Format; //5c
};
static_assert(sizeof(alRenderTarget)==0x20 && sizeof(alDepthBuffer)==0x20);
static_assert(offsetof(alD3dRenderTarget,Resource)==0x20 && offsetof(alD3dRenderTarget,Texture)==0x38);
static_assert(offsetof(alD3dRenderTarget,Index)==0x48 && offsetof(alD3dRenderTarget,Mode)==0x4c);
static_assert(offsetof(alD3dRenderTarget,Generation)==0x64 && sizeof(alD3dRenderTarget)==0x68);
static_assert(offsetof(alD3dDepthBuffer,Resource)==0x20 && offsetof(alD3dDepthBuffer,Surface)==0x38);
static_assert(offsetof(alD3dDepthBuffer,Absolute)==0x48 && offsetof(alD3dDepthBuffer,Width)==0x4c);
static_assert(offsetof(alD3dDepthBuffer,Format)==0x5c && sizeof(alD3dDepthBuffer)==0x60);
