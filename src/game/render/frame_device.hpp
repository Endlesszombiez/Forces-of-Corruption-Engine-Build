#pragma once
#include <d3d9.h>
#include <wrl/client.h>
#include <atomic>
#include <functional>
#include <new>
#include <cstddef>
#include <climits>
#include <cstdio>
#include "frame_tape.hpp"
#include "sky_world.hpp"
#include "pixel_texture.hpp"
#include "transparent_pass.hpp"

namespace engine::graphics::frames {
namespace frame_device_detail {
using Microsoft::WRL::ComPtr;

// The creator retains the real device. Only the creator records and inspects
// this state. The consumer receives the real device and closed commands,
// never the proxy, any task pointers, or this per-capture shadow.
struct Surface {
    bool known=false;
    ComPtr<IDirect3DSurface9> object;
    void Set(IDirect3DSurface9* value) noexcept {
        object=value;
        known=true;
    }
    HRESULT Get(IDirect3DSurface9** result) const noexcept {
        *result=object.Get();
        if (!*result) return D3DERR_NOTFOUND;
        (*result)->AddRef();
        return D3D_OK;
    }
};
struct Scalar {
    bool known=false;
    DWORD value=0;
};
struct Shadow {
    unsigned long long serial=0;
    Surface colors[4],depth;
    D3DVIEWPORT9 viewport{};
    RECT scissor{};
    bool has_viewport=false,has_scissor=false;
    Scalar sampler[16][14]{},render[256]{};
};
inline Shadow state;
inline Shadow& Current() noexcept {
    const auto serial=Serial();
    if (state.serial!=serial) {
        state={};
        state.serial=serial;
    }
    return state;
}

// Use the original API for degenerate or unknown UP layouts. In particular,
// do not infer how many prefix bytes are readable for a nonzero base index.
inline std::size_t Elements(D3DPRIMITIVETYPE type,UINT count) noexcept {
    const std::size_t n=count;
    if (!n) return 0;
    switch (type) {
        case D3DPT_POINTLIST: return n;
        case D3DPT_LINELIST: return 2*n;
        case D3DPT_LINESTRIP: return n+1;
        case D3DPT_TRIANGLELIST: return 3*n;
        case D3DPT_TRIANGLESTRIP: case D3DPT_TRIANGLEFAN: return n+2;
        default: return 0;
    }
}

// A new, unshared managed image cannot be reachable from a sealed tape.
// It has no implicit binding, transfer, render-target or shared-handle
// side effects. Keep updates of existing images and all copies fenced.
inline bool Private_Image(UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,
                          const HANDLE* shared) noexcept {
    return !shared && !usage && pool==D3DPOOL_MANAGED && levels==1 &&
        (format==D3DFMT_A8R8G8B8 || format==D3DFMT_X8R8G8B8);
}

// Direct device calls can carry only values, retained device interfaces,
// or a copy of a known input layout. Source ranges exist on ACT only.
// Copy all variable inputs before committing the command. On exhaustion
// Copy drains the prefix and we call the device once with original inputs.
namespace device_call {
template<class T> concept Number=std::is_arithmetic_v<T> || std::is_enum_v<T>;
template<class T> concept Layout=Number<T> || std::is_same_v<T,RECT> || std::is_same_v<T,D3DRECT> ||
    std::is_same_v<T,D3DMATRIX> || std::is_same_v<T,D3DMATERIAL9> || std::is_same_v<T,D3DLIGHT9> ||
    std::is_same_v<T,D3DCLIPSTATUS9> || std::is_same_v<T,PALETTEENTRY> || std::is_same_v<T,D3DVIEWPORT9>;
// Fixed-size descriptors travel inline with the command itself.
template<Layout T> struct Descriptor { T data; };
template<Layout T> Descriptor<T> Fixed(const T* data) noexcept {
    static_assert(std::is_trivially_copyable_v<T> && alignof(T)<=16);
    return {*data};
}
template<Layout T> const T* Value(const Descriptor<T>& d) noexcept { return &d.data; }
template<Layout T> Descriptor<T> Freeze(Descriptor<T> d) noexcept { return d; }

template<Layout T> struct Input {
    const T* data;
    std::size_t count;
};
template<Layout T> Input<T> Read(const T* data,std::size_t count=1) noexcept {
    return {data,count};
}
inline auto Bytes(const void* data,std::size_t count) noexcept {
    return Read(static_cast<const unsigned char*>(data),count);
}
template<class T> requires std::is_base_of_v<IUnknown,T> struct Resource { T* object; };
template<class T> requires std::is_base_of_v<IUnknown,T>
Resource<T> Pin(T* object) noexcept { return {object}; }

template<Number T> T Value(T n) noexcept { return n; }
template<class T> T* Value(const ComPtr<T>& object) noexcept { return object.Get(); }
template<class T> T* Value(Resource<T> pin) noexcept { return pin.object; }
template<Layout T> const T* Value(Input<T> input) noexcept { return input.data; }
template<Layout T> struct Frozen { const T* data; };
template<Layout T> const T* Value(Frozen<T> input) noexcept { return input.data; }

template<Number T> T Freeze(T n) noexcept { return n; }
template<class T> ComPtr<T> Freeze(Resource<T> pin) noexcept { return ComPtr<T>(pin.object); }
template<Layout T> Frozen<T> Freeze(Input<T> input) noexcept {
    static_assert(std::is_trivially_copyable_v<T> && alignof(T)<=16);
    if (!input.count) return {};
    if (input.count>SIZE_MAX/sizeof(T)) {
        frames::Barrier("device_input_size");
        return {};
    }
    return {static_cast<const T*>(Copy(input.data,input.count*sizeof(T)))};
}
template<auto method,class... Args>
HRESULT Emit(IDirect3DDevice9* real,const char* name,Args... args) noexcept {
    auto command=[... payload=Freeze(args)](IDirect3DDevice9* d) noexcept {
        return std::invoke(method,d,Value(payload)...);
    };
    if (!capturing) return std::invoke(method,real,Value(args)...);
    return Record(name,std::move(command));
}
}

class Device_Proxy final : public IDirect3DDevice9 {
    // Adopt the reference returned by CreateDevice. D3DX effects may outlive
    // renderer shutdown. Every proxy reference pins this exact device, even
    // after a new device has been attached to the recording channel.
    IDirect3DDevice9* const real;
    // Interface availability is fixed for the lifetime of this COM object.
    // Only a definitive negative answer can be served without exposing an
    // unwrapped device. Never share this result across device replacements.
    static bool No_Extended_Device(IDirect3DDevice9* device) noexcept {
        ComPtr<IDirect3DDevice9Ex> extended;
        const auto hr=device->QueryInterface(IID_PPV_ARGS(&extended));
        return hr==E_NOINTERFACE && !extended;
    }
    const bool no_extended;
    // Recording is owner-only. Repeated D3DX probes can occur on every
    // draw, so log a single negative witness per device generation.
    unsigned long long negative_generation=0,image_generation[2]{};
    std::atomic<ULONG> references{1};
    bool Recording() const noexcept {
        return capturing && capturing->device==real;
    }
    void Barrier(const char* reason) const noexcept {
        if ((capturing || awaiting) && Native_Device()==real) frames::Barrier(reason);
    }
public:
    explicit Device_Proxy(IDirect3DDevice9* device) noexcept
        : real(device),no_extended(No_Extended_Device(device)) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) noexcept override {
        if (!ppvObj) return E_POINTER;
        if (riid==__uuidof(IUnknown) || riid==__uuidof(IDirect3DDevice9)) {
            *ppvObj=static_cast<IDirect3DDevice9*>(this);
            AddRef();
            return S_OK;
        }
        // Preserve the recording identity before a forwarded query can
        // flush the tape. Other interfaces, including DXVK interop, still
        // require the prefix to finish before any native pointer escapes.
        const auto serial=Recording() ? capturing->serial : 0;
        const auto sync=serial ? capturing->frame : 0;
        const auto generation=serial ? capturing->generation : 0;
        const auto iid=riid;
        const bool cached=no_extended && iid==__uuidof(IDirect3DDevice9Ex);
        HRESULT hr=E_NOINTERFACE;
        if (cached) *ppvObj=nullptr;
        else {
            Barrier("QueryInterface");
            hr=real->QueryInterface(riid,ppvObj);
        }
        if (serial && (!cached || negative_generation!=generation)) {
            if (cached) negative_generation=generation;
            std::fprintf(stderr,
                "Fork device query sync=%u serial=%llu generation=%llu path=%s status=%ld "
                "iid=%08lx-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x\n",
                sync,serial,generation,cached ? "negative" : "forward",static_cast<long>(hr),
                iid.Data1,iid.Data2,iid.Data3,iid.Data4[0],iid.Data4[1],iid.Data4[2],iid.Data4[3],
                iid.Data4[4],iid.Data4[5],iid.Data4[6],iid.Data4[7]);
        }
        return hr;
    }
    ULONG STDMETHODCALLTYPE AddRef() noexcept override {
        references.fetch_add(1,std::memory_order_relaxed);
        return real->AddRef();
    }
    ULONG STDMETHODCALLTYPE Release() noexcept override {
        // The native reference count includes resource owners that never
        // received this wrapper. Preserve it for the shutdown diagnostics.
        const auto remaining=real->Release();
        if (references.fetch_sub(1,std::memory_order_acq_rel)==1) delete this;
        return remaining;
    }
    HRESULT STDMETHODCALLTYPE TestCooperativeLevel() noexcept override {
        return real->TestCooperativeLevel();
    }
    UINT STDMETHODCALLTYPE GetAvailableTextureMem() noexcept override {
        Barrier("GetAvailableTextureMem");
        return real->GetAvailableTextureMem();
    }
    HRESULT STDMETHODCALLTYPE EvictManagedResources() noexcept override {
        Barrier("EvictManagedResources");
        return real->EvictManagedResources();
    }
    HRESULT STDMETHODCALLTYPE GetDirect3D(IDirect3D9** ppD3D9) noexcept override {
        return real->GetDirect3D(ppD3D9);
    }
    HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3DCAPS9* pCaps) noexcept override {
        return real->GetDeviceCaps(pCaps);
    }
    HRESULT STDMETHODCALLTYPE GetDisplayMode(UINT iSwapChain,D3DDISPLAYMODE* pMode) noexcept override {
        return real->GetDisplayMode(iSwapChain,pMode);
    }
    HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) noexcept override {
        return real->GetCreationParameters(pParameters);
    }
    HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT XHotSpot,UINT YHotSpot,IDirect3DSurface9* pCursorBitmap) noexcept override {
        Barrier("SetCursorProperties");
        return real->SetCursorProperties(XHotSpot,YHotSpot,pCursorBitmap);
    }
    void STDMETHODCALLTYPE SetCursorPosition(int X,int Y,DWORD Flags) noexcept override {
        Barrier("SetCursorPosition");
        return real->SetCursorPosition(X,Y,Flags);
    }
    BOOL STDMETHODCALLTYPE ShowCursor(BOOL bShow) noexcept override {
        Barrier("ShowCursor");
        return real->ShowCursor(bShow);
    }
    HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters,
        IDirect3DSwapChain9** pSwapChain) noexcept override {
        Barrier("CreateAdditionalSwapChain");
        return real->CreateAdditionalSwapChain(pPresentationParameters,pSwapChain);
    }
    HRESULT STDMETHODCALLTYPE GetSwapChain(UINT iSwapChain,IDirect3DSwapChain9** pSwapChain) noexcept override {
        Barrier("GetSwapChain");
        return real->GetSwapChain(iSwapChain,pSwapChain);
    }
    UINT STDMETHODCALLTYPE GetNumberOfSwapChains() noexcept override {
        return real->GetNumberOfSwapChains();
    }
    HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) noexcept override {
        Barrier("Reset");
        return real->Reset(pPresentationParameters);
    }
    HRESULT STDMETHODCALLTYPE Present(const RECT* pSourceRect,const RECT* pDestRect,HWND hDestWindowOverride,
        const RGNDATA* pDirtyRegion) noexcept override {
        Barrier("Present");
        return real->Present(pSourceRect,pDestRect,hDestWindowOverride,pDirtyRegion);
    }
    HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT iSwapChain,UINT iBackBuffer,D3DBACKBUFFER_TYPE Type,
        IDirect3DSurface9** ppBackBuffer) noexcept override {
        if (!Recording()) Barrier("GetBackBuffer");
        return real->GetBackBuffer(iSwapChain,iBackBuffer,Type,ppBackBuffer);
    }
    HRESULT STDMETHODCALLTYPE GetRasterStatus(UINT iSwapChain,D3DRASTER_STATUS* pRasterStatus) noexcept override {
        Barrier("GetRasterStatus");
        return real->GetRasterStatus(iSwapChain,pRasterStatus);
    }
    HRESULT STDMETHODCALLTYPE SetDialogBoxMode(BOOL bEnableDialogs) noexcept override {
        Barrier("SetDialogBoxMode");
        return real->SetDialogBoxMode(bEnableDialogs);
    }
    void STDMETHODCALLTYPE SetGammaRamp(UINT iSwapChain,DWORD Flags,const D3DGAMMARAMP* pRamp) noexcept override {
        Barrier("SetGammaRamp");
        return real->SetGammaRamp(iSwapChain,Flags,pRamp);
    }
    void STDMETHODCALLTYPE GetGammaRamp(UINT iSwapChain,D3DGAMMARAMP* pRamp) noexcept override {
        Barrier("GetGammaRamp");
        return real->GetGammaRamp(iSwapChain,pRamp);
    }
    HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width,UINT Height,UINT Levels,DWORD Usage,D3DFORMAT Format,
        D3DPOOL Pool,IDirect3DTexture9** ppTexture,HANDLE* pSharedHandle) noexcept override {
        // The replay device is created with D3DCREATE_MULTITHREADED.
        // Return the real result to the owner immediately. No output
        // pointer or allocator callback is ever sent to the consumer.
        const bool pending=awaiting && Native_Device()==real;
        const bool fresh=Pixel_Allocation::Claim() && pending && ppTexture && Width && Height &&
                         Private_Image(Levels,Usage,Format,Pool,pSharedHandle);
        if (!Recording() && !fresh) Barrier("CreateTexture");
        const auto hr=real->CreateTexture(Width,Height,Levels,Usage,Format,Pool,ppTexture,pSharedHandle);
        auto& observed=image_generation[unsigned(fresh)];
        if (pending && (observed!=Device_Generation() || FAILED(hr))) {
            observed=Device_Generation();
            std::fprintf(stderr,"Fork image creation generation=%llu fresh=%u size=%ux%u levels=%u usage=%lu "
                "format=%u pool=%u shared=%u status=%ld\n",observed,unsigned(fresh),Width,Height,
                Levels,Usage,unsigned(Format),unsigned(Pool),unsigned(pSharedHandle!=nullptr),static_cast<long>(hr));
        }
        return hr;
    }
    HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT Width,UINT Height,UINT Depth,UINT Levels,DWORD Usage,
        D3DFORMAT Format,D3DPOOL Pool,IDirect3DVolumeTexture9** ppVolumeTexture,HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateVolumeTexture");
        return real->CreateVolumeTexture(Width,Height,Depth,Levels,Usage,Format,Pool,ppVolumeTexture,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT EdgeLength,UINT Levels,DWORD Usage,D3DFORMAT Format,
        D3DPOOL Pool,IDirect3DCubeTexture9** ppCubeTexture,HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateCubeTexture");
        return real->CreateCubeTexture(EdgeLength,Levels,Usage,Format,Pool,ppCubeTexture,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length,DWORD Usage,DWORD FVF,D3DPOOL Pool,
        IDirect3DVertexBuffer9** ppVertexBuffer,HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateVertexBuffer");
        return real->CreateVertexBuffer(Length,Usage,FVF,Pool,ppVertexBuffer,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length,DWORD Usage,D3DFORMAT Format,D3DPOOL Pool,
        IDirect3DIndexBuffer9** ppIndexBuffer,HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateIndexBuffer");
        return real->CreateIndexBuffer(Length,Usage,Format,Pool,ppIndexBuffer,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width,UINT Height,D3DFORMAT Format,
        D3DMULTISAMPLE_TYPE MultiSample,DWORD MultisampleQuality,BOOL Lockable,IDirect3DSurface9** ppSurface,
        HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateRenderTarget");
        return real->CreateRenderTarget(Width,Height,Format,MultiSample,MultisampleQuality,Lockable,ppSurface,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width,UINT Height,D3DFORMAT Format,
        D3DMULTISAMPLE_TYPE MultiSample,DWORD MultisampleQuality,BOOL Discard,IDirect3DSurface9** ppSurface,
        HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateDepthStencilSurface");
        return real->CreateDepthStencilSurface(Width,Height,Format,MultiSample,MultisampleQuality,Discard,ppSurface,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE UpdateSurface(IDirect3DSurface9* pSourceSurface,const RECT* pSourceRect,
        IDirect3DSurface9* pDestinationSurface,const POINT* pDestPoint) noexcept override {
        ++resource_revision;
        Barrier("UpdateSurface");
        return real->UpdateSurface(pSourceSurface,pSourceRect,pDestinationSurface,pDestPoint);
    }
    HRESULT STDMETHODCALLTYPE UpdateTexture(IDirect3DBaseTexture9* pSourceTexture,
        IDirect3DBaseTexture9* pDestinationTexture) noexcept override {
        ++resource_revision;
        Barrier("UpdateTexture");
        return real->UpdateTexture(pSourceTexture,pDestinationTexture);
    }
    HRESULT STDMETHODCALLTYPE GetRenderTargetData(IDirect3DSurface9* pRenderTarget,IDirect3DSurface9* pDestSurface) noexcept override {
        Barrier("GetRenderTargetData");
        return real->GetRenderTargetData(pRenderTarget,pDestSurface);
    }
    HRESULT STDMETHODCALLTYPE GetFrontBufferData(UINT iSwapChain,IDirect3DSurface9* pDestSurface) noexcept override {
        Barrier("GetFrontBufferData");
        return real->GetFrontBufferData(iSwapChain,pDestSurface);
    }
    HRESULT STDMETHODCALLTYPE StretchRect(IDirect3DSurface9* pSourceSurface,const RECT* pSourceRect,
        IDirect3DSurface9* pDestSurface,const RECT* pDestRect,D3DTEXTUREFILTERTYPE Filter) noexcept override {
        if (!Recording() || !pSourceSurface || !pDestSurface) { Barrier("StretchRect"); return real->StretchRect(pSourceSurface,pSourceRect,pDestSurface,pDestRect,Filter); }
        return device_call::Emit<&IDirect3DDevice9::StretchRect>(real,"StretchRect",
            device_call::Pin(pSourceSurface),device_call::Read(pSourceRect,pSourceRect ? 1 : 0),
            device_call::Pin(pDestSurface),device_call::Read(pDestRect,pDestRect ? 1 : 0),Filter);
    }
    HRESULT STDMETHODCALLTYPE ColorFill(IDirect3DSurface9* pSurface,const RECT* pRect,D3DCOLOR color) noexcept override {
        if (!Recording() || !pSurface) { Barrier("ColorFill"); return real->ColorFill(pSurface,pRect,color); }
        return device_call::Emit<&IDirect3DDevice9::ColorFill>(real,"ColorFill",
            device_call::Pin(pSurface),device_call::Read(pRect,pRect ? 1 : 0),color);
    }
    HRESULT STDMETHODCALLTYPE CreateOffscreenPlainSurface(UINT Width,UINT Height,D3DFORMAT Format,D3DPOOL Pool,
        IDirect3DSurface9** ppSurface,HANDLE* pSharedHandle) noexcept override {
        if (!Recording()) Barrier("CreateOffscreenPlainSurface");
        return real->CreateOffscreenPlainSurface(Width,Height,Format,Pool,ppSurface,pSharedHandle);
    }
    HRESULT STDMETHODCALLTYPE SetRenderTarget(DWORD RenderTargetIndex,IDirect3DSurface9* pRenderTarget) noexcept override {
        if (!Recording() || RenderTargetIndex>=4 || (!RenderTargetIndex && !pRenderTarget)) { Barrier("SetRenderTarget"); return real->SetRenderTarget(RenderTargetIndex,pRenderTarget); }
        auto& s=Current();
        if (!RenderTargetIndex) {
            D3DSURFACE_DESC desc{};
            if (FAILED(pRenderTarget->GetDesc(&desc))) { Barrier("TargetDescription"); return real->SetRenderTarget(RenderTargetIndex,pRenderTarget); }
            s.viewport={0,0,desc.Width,desc.Height,0.f,1.f};
            s.has_viewport=true;
            s.scissor={0,0,static_cast<LONG>(desc.Width),static_cast<LONG>(desc.Height)};
            s.has_scissor=true;
        }
        s.colors[RenderTargetIndex].Set(pRenderTarget);
        return device_call::Emit<&IDirect3DDevice9::SetRenderTarget>(real,"SetRenderTarget",
            RenderTargetIndex,device_call::Pin(pRenderTarget));
    }
    HRESULT STDMETHODCALLTYPE GetRenderTarget(DWORD RenderTargetIndex,IDirect3DSurface9** ppRenderTarget) noexcept override {
        if (!Recording() || !ppRenderTarget || RenderTargetIndex>=4) { Barrier("GetRenderTarget"); return real->GetRenderTarget(RenderTargetIndex,ppRenderTarget); }
        const auto& surface=Current().colors[RenderTargetIndex];
        if (surface.known) return surface.Get(ppRenderTarget);
        return real->GetRenderTarget(RenderTargetIndex,ppRenderTarget);
    }
    HRESULT STDMETHODCALLTYPE SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) noexcept override {
        if (!Recording()) { Barrier("SetDepthStencilSurface"); return real->SetDepthStencilSurface(pNewZStencil); }
        auto& s=Current();
        s.depth.Set(pNewZStencil);
        return device_call::Emit<&IDirect3DDevice9::SetDepthStencilSurface>(real,"SetDepthStencilSurface",
            device_call::Pin(pNewZStencil));
    }
    HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) noexcept override {
        if (!Recording() || !ppZStencilSurface) { Barrier("GetDepthStencilSurface"); return real->GetDepthStencilSurface(ppZStencilSurface); }
        const auto& surface=Current().depth;
        if (surface.known) return surface.Get(ppZStencilSurface);
        return real->GetDepthStencilSurface(ppZStencilSurface);
    }
    // Scene transitions and clears share the same ordered tape as the draws.
    // The caller may reuse its D3DRECT array immediately after Clear returns.
    HRESULT STDMETHODCALLTYPE BeginScene() noexcept override {
        if (!Recording()) { Barrier("BeginScene"); return real->BeginScene(); }
        return device_call::Emit<&IDirect3DDevice9::BeginScene>(real,"BeginScene");
    }
    HRESULT STDMETHODCALLTYPE EndScene() noexcept override {
        if (!Recording()) { Barrier("EndScene"); return real->EndScene(); }
        return device_call::Emit<&IDirect3DDevice9::EndScene>(real,"EndScene");
    }
    HRESULT STDMETHODCALLTYPE Clear(DWORD Count,const D3DRECT* pRects,DWORD Flags,D3DCOLOR Color,float Z,
        DWORD Stencil) noexcept override {
        if (!Recording() || (Count && !pRects) || (!Count && pRects)) { Barrier("Clear"); return real->Clear(Count,pRects,Flags,Color,Z,Stencil); }
        return device_call::Emit<&IDirect3DDevice9::Clear>(real,"Clear",
            Count,device_call::Read(pRects,Count),Flags,Color,Z,Stencil);
    }
    HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE State,const D3DMATRIX* pMatrix) noexcept override {
        if (!Recording() || !pMatrix) { Barrier("SetTransform"); return real->SetTransform(State,pMatrix); }
        if (State==D3DTS_WORLD && sky_world::Flush::Record(*capturing,*pMatrix)) return D3D_OK;
        if (Transparent_Pass::Transform(State,pMatrix)) return D3D_OK;
        return device_call::Emit<&IDirect3DDevice9::SetTransform>(real,"SetTransform",State,device_call::Fixed(pMatrix));
    }
    HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State,D3DMATRIX* pMatrix) noexcept override {
        Barrier("GetTransform");
        return real->GetTransform(State,pMatrix);
    }
    HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE State,const D3DMATRIX* pMatrix) noexcept override {
        if (!Recording() || !pMatrix) { Barrier("MultiplyTransform"); return real->MultiplyTransform(State,pMatrix); }
        if (State==D3DTS_WORLD) capturing->sky_transform=nullptr;
        return device_call::Emit<&IDirect3DDevice9::MultiplyTransform>(real,"MultiplyTransform",
            State,device_call::Fixed(pMatrix));
    }
    HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9* pViewport) noexcept override {
        if (!Recording() || !pViewport) { Barrier("SetViewport"); return real->SetViewport(pViewport); }
        auto& s=Current();
        s.viewport=*pViewport;
        s.has_viewport=true;
        if (Transparent_Pass::Viewport(pViewport)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetViewport>(real,"SetViewport",device_call::Fixed(pViewport));
    }
    HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9* pViewport) noexcept override {
        if (!Recording() || !pViewport) { Barrier("GetViewport"); return real->GetViewport(pViewport); }
        const auto& s=Current();
        if (!s.has_viewport) return real->GetViewport(pViewport);
        *pViewport=s.viewport;
        return D3D_OK;
    }
    HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9* pMaterial) noexcept override {
        if (!Recording() || !pMaterial) { Barrier("SetMaterial"); return real->SetMaterial(pMaterial); }
        if (Transparent_Pass::Material(pMaterial)) return D3D_OK;
        return device_call::Emit<&IDirect3DDevice9::SetMaterial>(real,"SetMaterial",device_call::Fixed(pMaterial));
    }
    HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9* pMaterial) noexcept override {
        Barrier("GetMaterial");
        return real->GetMaterial(pMaterial);
    }
    HRESULT STDMETHODCALLTYPE SetLight(DWORD Index,const D3DLIGHT9* pLight) noexcept override {
        if (!Recording() || !pLight) { Barrier("SetLight"); return real->SetLight(Index,pLight); }
        if (Transparent_Pass::Light(Index,pLight)) return D3D_OK;
        return device_call::Emit<&IDirect3DDevice9::SetLight>(real,"SetLight",Index,device_call::Fixed(pLight));
    }
    HRESULT STDMETHODCALLTYPE GetLight(DWORD Index,D3DLIGHT9* pLight) noexcept override {
        Barrier("GetLight");
        return real->GetLight(Index,pLight);
    }
    HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index,BOOL Enable) noexcept override {
        if (!Recording()) { Barrier("LightEnable"); return real->LightEnable(Index,Enable); }
        if (Transparent_Pass::Light_Enable(Index,Enable)) return D3D_OK;
        return device_call::Emit<&IDirect3DDevice9::LightEnable>(real,"LightEnable",Index,Enable);
    }
    HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index,BOOL* pEnable) noexcept override {
        Barrier("GetLightEnable");
        return real->GetLightEnable(Index,pEnable);
    }
    HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD Index,const float* pPlane) noexcept override {
        if (!Recording() || !pPlane) { Barrier("SetClipPlane"); return real->SetClipPlane(Index,pPlane); }
        return device_call::Emit<&IDirect3DDevice9::SetClipPlane>(real,"SetClipPlane",Index,device_call::Read(pPlane,4));
    }
    HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index,float* pPlane) noexcept override {
        Barrier("GetClipPlane");
        return real->GetClipPlane(Index,pPlane);
    }
    HRESULT STDMETHODCALLTYPE SetRenderState(D3DRENDERSTATETYPE State,DWORD Value) noexcept override {
        if (!Recording() || unsigned(State)>=256) { Barrier("SetRenderState"); return real->SetRenderState(State,Value); }
        auto& value=Current().render[State];
        value={true,Value};
        if (Transparent_Pass::Render(State,Value)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetRenderState>(real,"SetRenderState",State,Value);
    }
    HRESULT STDMETHODCALLTYPE GetRenderState(D3DRENDERSTATETYPE State,DWORD* pValue) noexcept override {
        if (!Recording() || !pValue || unsigned(State)>=256) { Barrier("GetRenderState"); return real->GetRenderState(State,pValue); }
        auto& value=Current().render[State];
        if (!value.known) return real->GetRenderState(State,pValue);
        *pValue=value.value;
        return D3D_OK;
    }
    // State blocks can later apply without going through the device. Keep the
    // entire remaining frame synchronous once one is requested.
    HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type,IDirect3DStateBlock9** ppSB) noexcept override {
        Barrier("CreateStateBlock");
        return real->CreateStateBlock(Type,ppSB);
    }
    HRESULT STDMETHODCALLTYPE BeginStateBlock() noexcept override {
        Barrier("BeginStateBlock");
        return real->BeginStateBlock();
    }
    HRESULT STDMETHODCALLTYPE EndStateBlock(IDirect3DStateBlock9** ppSB) noexcept override {
        Barrier("EndStateBlock");
        return real->EndStateBlock(ppSB);
    }
    HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) noexcept override {
        if (!Recording() || !pClipStatus) { Barrier("SetClipStatus"); return real->SetClipStatus(pClipStatus); }
        return device_call::Emit<&IDirect3DDevice9::SetClipStatus>(real,"SetClipStatus",device_call::Fixed(pClipStatus));
    }
    HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9* pClipStatus) noexcept override {
        Barrier("GetClipStatus");
        return real->GetClipStatus(pClipStatus);
    }
    HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage,IDirect3DBaseTexture9** ppTexture) noexcept override {
        Barrier("GetTexture");
        return real->GetTexture(Stage,ppTexture);
    }
    HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage,IDirect3DBaseTexture9* pTexture) noexcept override {
        if (!Recording()) { Barrier("SetTexture"); return real->SetTexture(Stage,pTexture); }
        if (Transparent_Pass::Texture(Stage,pTexture)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetTexture>(real,"SetTexture",Stage,device_call::Pin(pTexture));
    }
    HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage,D3DTEXTURESTAGESTATETYPE Type,DWORD* pValue) noexcept override {
        Barrier("GetTextureStageState");
        return real->GetTextureStageState(Stage,Type,pValue);
    }
    HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage,D3DTEXTURESTAGESTATETYPE Type,DWORD Value) noexcept override {
        if (!Recording()) { Barrier("SetTextureStageState"); return real->SetTextureStageState(Stage,Type,Value); }
        if (Transparent_Pass::Stage(Stage,Type,Value)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetTextureStageState>(real,"SetTextureStageState",Stage,Type,Value);
    }
    HRESULT STDMETHODCALLTYPE GetSamplerState(DWORD Sampler,D3DSAMPLERSTATETYPE Type,DWORD* pValue) noexcept override {
        if (!Recording() || !pValue || Sampler>=16 || unsigned(Type)>=14) { Barrier("GetSamplerState"); return real->GetSamplerState(Sampler,Type,pValue); }
        auto& value=Current().sampler[Sampler][Type];
        if (!value.known) return real->GetSamplerState(Sampler,Type,pValue);
        *pValue=value.value;
        return D3D_OK;
    }
    HRESULT STDMETHODCALLTYPE SetSamplerState(DWORD Sampler,D3DSAMPLERSTATETYPE Type,DWORD Value) noexcept override {
        if (!Recording() || Sampler>=16 || unsigned(Type)>=14) { Barrier("SetSamplerState"); return real->SetSamplerState(Sampler,Type,Value); }
        auto& value=Current().sampler[Sampler][Type];
        value={true,Value};
        if (Transparent_Pass::Sampler(Sampler,Type,Value)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetSamplerState>(real,"SetSamplerState",Sampler,Type,Value);
    }
    HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) noexcept override {
        Barrier("ValidateDevice");
        return real->ValidateDevice(pNumPasses);
    }
    HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT PaletteNumber,const PALETTEENTRY* pEntries) noexcept override {
        if (!Recording() || !pEntries) { Barrier("SetPaletteEntries"); return real->SetPaletteEntries(PaletteNumber,pEntries); }
        return device_call::Emit<&IDirect3DDevice9::SetPaletteEntries>(real,"SetPaletteEntries",
            PaletteNumber,device_call::Read(pEntries,256));
    }
    HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT PaletteNumber,PALETTEENTRY* pEntries) noexcept override {
        Barrier("GetPaletteEntries");
        return real->GetPaletteEntries(PaletteNumber,pEntries);
    }
    HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT PaletteNumber) noexcept override {
        if (!Recording()) { Barrier("SetCurrentTexturePalette"); return real->SetCurrentTexturePalette(PaletteNumber); }
        return device_call::Emit<&IDirect3DDevice9::SetCurrentTexturePalette>(real,"SetCurrentTexturePalette",
            PaletteNumber);
    }
    HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT* PaletteNumber) noexcept override {
        Barrier("GetCurrentTexturePalette");
        return real->GetCurrentTexturePalette(PaletteNumber);
    }
    HRESULT STDMETHODCALLTYPE SetScissorRect(const RECT* pRect) noexcept override {
        if (!Recording() || !pRect) { Barrier("SetScissorRect"); return real->SetScissorRect(pRect); }
        auto& s=Current();
        s.scissor=*pRect;
        s.has_scissor=true;
        return device_call::Emit<&IDirect3DDevice9::SetScissorRect>(real,"SetScissorRect",device_call::Fixed(pRect));
    }
    HRESULT STDMETHODCALLTYPE GetScissorRect(RECT* pRect) noexcept override {
        Barrier("GetScissorRect");
        return real->GetScissorRect(pRect);
    }
    // Switching processing modes can fail synchronously and affects the effect's rollback.
    // Flush on a change so subsequent queries always have a real answer.
    HRESULT STDMETHODCALLTYPE SetSoftwareVertexProcessing(BOOL bSoftware) noexcept override {
        Barrier("SetSoftwareVertexProcessing");
        return real->SetSoftwareVertexProcessing(bSoftware);
    }
    BOOL STDMETHODCALLTYPE GetSoftwareVertexProcessing() noexcept override {
        if (!Recording()) Barrier("GetSoftwareVertexProcessing");
        return real->GetSoftwareVertexProcessing();
    }
    HRESULT STDMETHODCALLTYPE SetNPatchMode(float nSegments) noexcept override {
        if (!Recording()) { Barrier("SetNPatchMode"); return real->SetNPatchMode(nSegments); }
        return device_call::Emit<&IDirect3DDevice9::SetNPatchMode>(real,"SetNPatchMode",nSegments);
    }
    float STDMETHODCALLTYPE GetNPatchMode() noexcept override {
        Barrier("GetNPatchMode");
        return real->GetNPatchMode();
    }
    HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType,UINT StartVertex,UINT PrimitiveCount) noexcept override {
        if (!Recording()) { Barrier("DrawPrimitive"); return real->DrawPrimitive(PrimitiveType,StartVertex,PrimitiveCount); }
        if (Transparent_Pass::Draw(PrimitiveType,StartVertex,PrimitiveCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::DrawPrimitive>(real,"DrawPrimitive",
            PrimitiveType,StartVertex,PrimitiveCount);
    }
    HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType,INT BaseVertexIndex,
        UINT MinVertexIndex,UINT NumVertices,UINT startIndex,UINT primCount) noexcept override {
        if (!Recording()) { Barrier("DrawIndexedPrimitive"); return real->DrawIndexedPrimitive(PrimitiveType,BaseVertexIndex,MinVertexIndex,NumVertices,startIndex,primCount); }
        if (Transparent_Pass::Indexed(PrimitiveType,BaseVertexIndex,MinVertexIndex,NumVertices,startIndex,primCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::DrawIndexedPrimitive>(real,"DrawIndexedPrimitive",
            PrimitiveType,BaseVertexIndex,MinVertexIndex,NumVertices,startIndex,primCount);
    }
    HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType,UINT PrimitiveCount,
        const void* pVertexStreamZeroData,UINT VertexStreamZeroStride) noexcept override {
        if (!Recording() || !pVertexStreamZeroData || !VertexStreamZeroStride) { Barrier("DrawPrimitiveUP"); return real->DrawPrimitiveUP(PrimitiveType,PrimitiveCount,pVertexStreamZeroData,VertexStreamZeroStride); }
        const auto count=Elements(PrimitiveType,PrimitiveCount);
        if (!count || count>UINT_MAX/VertexStreamZeroStride) { Barrier("UPLayout"); return real->DrawPrimitiveUP(PrimitiveType,PrimitiveCount,pVertexStreamZeroData,VertexStreamZeroStride); }
        return device_call::Emit<&IDirect3DDevice9::DrawPrimitiveUP>(real,"DrawPrimitiveUP",
            PrimitiveType,PrimitiveCount,device_call::Bytes(pVertexStreamZeroData,count*VertexStreamZeroStride),VertexStreamZeroStride);
    }
    HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType,UINT MinVertexIndex,
        UINT NumVertices,UINT PrimitiveCount,const void* pIndexData,D3DFORMAT IndexDataFormat,
        const void* pVertexStreamZeroData,UINT VertexStreamZeroStride) noexcept override {
        if (!Recording() || !pVertexStreamZeroData || !VertexStreamZeroStride) { Barrier("DrawIndexedPrimitiveUP"); return real->DrawIndexedPrimitiveUP(PrimitiveType,MinVertexIndex,NumVertices,PrimitiveCount,pIndexData,IndexDataFormat,pVertexStreamZeroData,VertexStreamZeroStride); }
        if (MinVertexIndex || !NumVertices || !pIndexData ||
            (IndexDataFormat!=D3DFMT_INDEX16 && IndexDataFormat!=D3DFMT_INDEX32)) { Barrier("IndexedUPLayout"); return real->DrawIndexedPrimitiveUP(PrimitiveType,MinVertexIndex,NumVertices,PrimitiveCount,pIndexData,IndexDataFormat,pVertexStreamZeroData,VertexStreamZeroStride); }
        const auto count=Elements(PrimitiveType,PrimitiveCount);
        if (!count || NumVertices>UINT_MAX/VertexStreamZeroStride) { Barrier("UPLayout"); return real->DrawIndexedPrimitiveUP(PrimitiveType,MinVertexIndex,NumVertices,PrimitiveCount,pIndexData,IndexDataFormat,pVertexStreamZeroData,VertexStreamZeroStride); }
        return device_call::Emit<&IDirect3DDevice9::DrawIndexedPrimitiveUP>(real,"DrawIndexedPrimitiveUP",
            PrimitiveType,MinVertexIndex,NumVertices,PrimitiveCount,
            device_call::Bytes(pIndexData,count*(IndexDataFormat==D3DFMT_INDEX16 ? 2 : 4)),IndexDataFormat,
            device_call::Bytes(pVertexStreamZeroData,NumVertices*VertexStreamZeroStride),VertexStreamZeroStride);
    }
    HRESULT STDMETHODCALLTYPE ProcessVertices(UINT SrcStartIndex,UINT DestIndex,UINT VertexCount,
        IDirect3DVertexBuffer9* pDestBuffer,IDirect3DVertexDeclaration9* pVertexDecl,DWORD Flags) noexcept override {
        Barrier("ProcessVertices");
        return real->ProcessVertices(SrcStartIndex,DestIndex,VertexCount,pDestBuffer,pVertexDecl,Flags);
    }
    HRESULT STDMETHODCALLTYPE CreateVertexDeclaration(const D3DVERTEXELEMENT9* pVertexElements,
        IDirect3DVertexDeclaration9** ppDecl) noexcept override {
        if (!Recording()) Barrier("CreateVertexDeclaration");
        return real->CreateVertexDeclaration(pVertexElements,ppDecl);
    }
    HRESULT STDMETHODCALLTYPE SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) noexcept override {
        if (!Recording()) { Barrier("SetVertexDeclaration"); return real->SetVertexDeclaration(pDecl); }
        if (Transparent_Pass::Declaration(pDecl)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetVertexDeclaration>(real,"SetVertexDeclaration",
            device_call::Pin(pDecl));
    }
    HRESULT STDMETHODCALLTYPE GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) noexcept override {
        Barrier("GetVertexDeclaration");
        return real->GetVertexDeclaration(ppDecl);
    }
    HRESULT STDMETHODCALLTYPE SetFVF(DWORD FVF) noexcept override {
        if (!Recording()) { Barrier("SetFVF"); return real->SetFVF(FVF); }
        if (Transparent_Pass::Fvf(FVF)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetFVF>(real,"SetFVF",FVF);
    }
    HRESULT STDMETHODCALLTYPE GetFVF(DWORD* pFVF) noexcept override {
        Barrier("GetFVF");
        return real->GetFVF(pFVF);
    }
    HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD* pFunction,IDirect3DVertexShader9** ppShader) noexcept override {
        if (!Recording()) Barrier("CreateVertexShader");
        return real->CreateVertexShader(pFunction,ppShader);
    }
    HRESULT STDMETHODCALLTYPE SetVertexShader(IDirect3DVertexShader9* pShader) noexcept override {
        if (!Recording()) { Barrier("SetVertexShader"); return real->SetVertexShader(pShader); }
        capturing->fixed_vertex=pShader==nullptr;
        if (Transparent_Pass::Vertex(pShader)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetVertexShader>(real,"SetVertexShader",device_call::Pin(pShader));
    }
    HRESULT STDMETHODCALLTYPE GetVertexShader(IDirect3DVertexShader9** ppShader) noexcept override {
        Barrier("GetVertexShader");
        return real->GetVertexShader(ppShader);
    }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantF(UINT StartRegister,const float* pConstantData,
        UINT Vector4fCount) noexcept override {
        if (!Recording() || !pConstantData || !Vector4fCount || Vector4fCount>256) { Barrier("SetVertexShaderConstantF"); return real->SetVertexShaderConstantF(StartRegister,pConstantData,Vector4fCount); }
        if (Transparent_Pass::Constants(false,StartRegister,pConstantData,Vector4fCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetVertexShaderConstantF>(real,"SetVertexShaderConstantF",
            StartRegister,device_call::Read(pConstantData,Vector4fCount*4ull),Vector4fCount);
    }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantF(UINT StartRegister,float* pConstantData,UINT Vector4fCount) noexcept override {
        Barrier("GetVertexShaderConstantF");
        return real->GetVertexShaderConstantF(StartRegister,pConstantData,Vector4fCount);
    }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantI(UINT StartRegister,const int* pConstantData,
        UINT Vector4iCount) noexcept override {
        if (!Recording() || !pConstantData || !Vector4iCount || Vector4iCount>256) { Barrier("SetVertexShaderConstantI"); return real->SetVertexShaderConstantI(StartRegister,pConstantData,Vector4iCount); }
        if (Transparent_Pass::Integers(false,StartRegister,pConstantData,Vector4iCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetVertexShaderConstantI>(real,"SetVertexShaderConstantI",
            StartRegister,device_call::Read(pConstantData,Vector4iCount*4ull),Vector4iCount);
    }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantI(UINT StartRegister,int* pConstantData,UINT Vector4iCount) noexcept override {
        Barrier("GetVertexShaderConstantI");
        return real->GetVertexShaderConstantI(StartRegister,pConstantData,Vector4iCount);
    }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantB(UINT StartRegister,const BOOL* pConstantData,UINT BoolCount) noexcept override {
        if (!Recording() || !pConstantData || !BoolCount || BoolCount>256) { Barrier("SetVertexShaderConstantB"); return real->SetVertexShaderConstantB(StartRegister,pConstantData,BoolCount); }
        if (Transparent_Pass::Booleans(false,StartRegister,pConstantData,BoolCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetVertexShaderConstantB>(real,"SetVertexShaderConstantB",
            StartRegister,device_call::Read(pConstantData,BoolCount),BoolCount);
    }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantB(UINT StartRegister,BOOL* pConstantData,UINT BoolCount) noexcept override {
        Barrier("GetVertexShaderConstantB");
        return real->GetVertexShaderConstantB(StartRegister,pConstantData,BoolCount);
    }
    HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber,IDirect3DVertexBuffer9* pStreamData,
        UINT OffsetInBytes,UINT Stride) noexcept override {
        if (!Recording()) { Barrier("SetStreamSource"); return real->SetStreamSource(StreamNumber,pStreamData,OffsetInBytes,Stride); }
        if (Transparent_Pass::Stream(StreamNumber,pStreamData,OffsetInBytes,Stride)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetStreamSource>(real,"SetStreamSource",
            StreamNumber,device_call::Pin(pStreamData),OffsetInBytes,Stride);
    }
    HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber,IDirect3DVertexBuffer9** ppStreamData,
        UINT* pOffsetInBytes,UINT* pStride) noexcept override {
        Barrier("GetStreamSource");
        return real->GetStreamSource(StreamNumber,ppStreamData,pOffsetInBytes,pStride);
    }
    HRESULT STDMETHODCALLTYPE SetStreamSourceFreq(UINT StreamNumber,UINT Setting) noexcept override {
        if (!Recording()) { Barrier("SetStreamSourceFreq"); return real->SetStreamSourceFreq(StreamNumber,Setting); }
        if (Transparent_Pass::Frequency(StreamNumber,Setting)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetStreamSourceFreq>(real,"SetStreamSourceFreq",StreamNumber,Setting);
    }
    HRESULT STDMETHODCALLTYPE GetStreamSourceFreq(UINT StreamNumber,UINT* pSetting) noexcept override {
        Barrier("GetStreamSourceFreq");
        return real->GetStreamSourceFreq(StreamNumber,pSetting);
    }
    HRESULT STDMETHODCALLTYPE SetIndices(IDirect3DIndexBuffer9* pIndexData) noexcept override {
        if (!Recording()) { Barrier("SetIndices"); return real->SetIndices(pIndexData); }
        if (Transparent_Pass::Indices(pIndexData)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetIndices>(real,"SetIndices",device_call::Pin(pIndexData));
    }
    HRESULT STDMETHODCALLTYPE GetIndices(IDirect3DIndexBuffer9** ppIndexData) noexcept override {
        Barrier("GetIndices");
        return real->GetIndices(ppIndexData);
    }
    HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD* pFunction,IDirect3DPixelShader9** ppShader) noexcept override {
        if (!Recording()) Barrier("CreatePixelShader");
        return real->CreatePixelShader(pFunction,ppShader);
    }
    HRESULT STDMETHODCALLTYPE SetPixelShader(IDirect3DPixelShader9* pShader) noexcept override {
        if (!Recording()) { Barrier("SetPixelShader"); return real->SetPixelShader(pShader); }
        if (Transparent_Pass::Pixel(pShader)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetPixelShader>(real,"SetPixelShader",device_call::Pin(pShader));
    }
    HRESULT STDMETHODCALLTYPE GetPixelShader(IDirect3DPixelShader9** ppShader) noexcept override {
        Barrier("GetPixelShader");
        return real->GetPixelShader(ppShader);
    }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantF(UINT StartRegister,const float* pConstantData,
        UINT Vector4fCount) noexcept override {
        if (!Recording() || !pConstantData || !Vector4fCount || Vector4fCount>256) { Barrier("SetPixelShaderConstantF"); return real->SetPixelShaderConstantF(StartRegister,pConstantData,Vector4fCount); }
        if (Transparent_Pass::Constants(true,StartRegister,pConstantData,Vector4fCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetPixelShaderConstantF>(real,"SetPixelShaderConstantF",
            StartRegister,device_call::Read(pConstantData,Vector4fCount*4ull),Vector4fCount);
    }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantF(UINT StartRegister,float* pConstantData,UINT Vector4fCount) noexcept override {
        Barrier("GetPixelShaderConstantF");
        return real->GetPixelShaderConstantF(StartRegister,pConstantData,Vector4fCount);
    }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantI(UINT StartRegister,const int* pConstantData,UINT Vector4iCount) noexcept override {
        if (!Recording() || !pConstantData || !Vector4iCount || Vector4iCount>256) { Barrier("SetPixelShaderConstantI"); return real->SetPixelShaderConstantI(StartRegister,pConstantData,Vector4iCount); }
        if (Transparent_Pass::Integers(true,StartRegister,pConstantData,Vector4iCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetPixelShaderConstantI>(real,"SetPixelShaderConstantI",
            StartRegister,device_call::Read(pConstantData,Vector4iCount*4ull),Vector4iCount);
    }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantI(UINT StartRegister,int* pConstantData,UINT Vector4iCount) noexcept override {
        Barrier("GetPixelShaderConstantI");
        return real->GetPixelShaderConstantI(StartRegister,pConstantData,Vector4iCount);
    }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantB(UINT StartRegister,const BOOL* pConstantData,UINT BoolCount) noexcept override {
        if (!Recording() || !pConstantData || !BoolCount || BoolCount>256) { Barrier("SetPixelShaderConstantB"); return real->SetPixelShaderConstantB(StartRegister,pConstantData,BoolCount); }
        if (Transparent_Pass::Booleans(true,StartRegister,pConstantData,BoolCount)) return S_OK;
        return device_call::Emit<&IDirect3DDevice9::SetPixelShaderConstantB>(real,"SetPixelShaderConstantB",
            StartRegister,device_call::Read(pConstantData,BoolCount),BoolCount);
    }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantB(UINT StartRegister,BOOL* pConstantData,UINT BoolCount) noexcept override {
        Barrier("GetPixelShaderConstantB");
        return real->GetPixelShaderConstantB(StartRegister,pConstantData,BoolCount);
    }
    HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT Handle,const float* pNumSegs,
        const D3DRECTPATCH_INFO* pRectPatchInfo) noexcept override {
        Barrier("DrawRectPatch");
        return real->DrawRectPatch(Handle,pNumSegs,pRectPatchInfo);
    }
    HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT Handle,const float* pNumSegs,const D3DTRIPATCH_INFO* pTriPatchInfo) noexcept override {
        Barrier("DrawTriPatch");
        return real->DrawTriPatch(Handle,pNumSegs,pTriPatchInfo);
    }
    HRESULT STDMETHODCALLTYPE DeletePatch(UINT Handle) noexcept override {
        Barrier("DeletePatch");
        return real->DeletePatch(Handle);
    }
    HRESULT STDMETHODCALLTYPE CreateQuery(D3DQUERYTYPE Type,IDirect3DQuery9** ppQuery) noexcept override {
        Barrier("CreateQuery");
        return real->CreateQuery(Type,ppQuery);
    }
};
}

inline void Clear_Shadow() noexcept { frame_device_detail::state={}; }
inline IDirect3DDevice9* Wrap(IDirect3DDevice9* real) noexcept {
    Clear_Shadow();
    return real ? new(std::nothrow) frame_device_detail::Device_Proxy(real) : nullptr;
}
}
