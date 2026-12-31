#pragma once
#include "frame_state.hpp"
#include "isolated_mesh_sample.hpp"

// One worker-side D3D9 output transaction. A short, already drawn range may
// be sampled again into a private color and depth pair. The pair must look
// exactly like the output it replaces and must never be that output.
// Nothing here reads engine state, presents, or selects a range or target.
namespace engine::graphics::frames::private_output {
using Microsoft::WRL::ComPtr;
using frame_state_detail::Output_State;
using frame_state_detail::Starting_State;

enum class Reason : unsigned char {
    Accepted,
    Not_Run,
    Incomplete, // A required surface or binding is absent.
    Device,     // A surface belongs to another device.
    Container,  // A texture level or swap chain image, never private.
    Surface,    // Wrong usage, pool or resource type.
    Format,
    Extent,
    Samples,    // Count or quality.
    Alias,      // The pair shares a surface with the saved output.
    Mrt,        // Another color target is bound.
    Baseline,   // Native output is unreadable or differs from the caller's record.
    Source,     // Stale or foreign slice, or an alpha outside its interval.
    Commands,   // The slice is not a short run of plain draws.
    Bind,       // The pair was not bound as requested.
    Replay,     // A sampled command failed or draws were not all accounted for.
    Escaped     // A sampled command left another output bound.
};

constexpr bool Lost(HRESULT hr) noexcept {
    return hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET;
}
// Device loss must reach the owner's recovery gate from either phase.
// Otherwise a failed restoration outranks the failure that preceded it.
constexpr HRESULT Combine(HRESULT work,HRESULT restoration) noexcept {
    if (Lost(restoration)) return restoration;
    if (Lost(work)) return work;
    return FAILED(restoration) ? restoration : work;
}

// Compare everything a native getter can report. The state block itself has
// no readable contents. Its Apply status is the only evidence for the rest.
inline HRESULT Verify(const Starting_State& saved,IDirect3DDevice9* real) noexcept {
    if (!real || real!=saved.device.Get()) return D3DERR_INVALIDCALL;
    Output_State output;
    auto hr=output.Read_Output(real,saved.targets);
    if (FAILED(hr)) return hr;
    if (!saved.Same_Output(output)) return D3DERR_INVALIDCALL;
    const struct { D3DTRANSFORMSTATETYPE slot; const D3DMATRIX& value; } transforms[]={
        {D3DTS_WORLD,saved.world},{D3DTS_VIEW,saved.view},{D3DTS_PROJECTION,saved.projection}};
    for (const auto& expected:transforms) {
        D3DMATRIX actual{};
        if (FAILED(hr=real->GetTransform(expected.slot,&actual))) return hr;
        if (std::memcmp(&actual,&expected.value,sizeof actual)) return D3DERR_INVALIDCALL;
    }
    ComPtr<IDirect3DVertexBuffer9> stream;
    UINT offset=0,stride=0;
    if (FAILED(hr=real->GetStreamSource(0,&stream,&offset,&stride))) return hr;
    // The offset and stride of an unbound stream are not meaningful.
    if (stream.Get()!=saved.stream.Get() ||
        (stream && (offset!=saved.offset || stride!=saved.stride))) return D3DERR_INVALIDCALL;
    if (saved.mixed && real->GetSoftwareVertexProcessing()!=saved.software) return D3DERR_INVALIDCALL;
    return S_OK;
}
inline HRESULT Restore(const Starting_State& saved,IDirect3DDevice9* real) noexcept {
    const auto hr=saved.Apply(real);
    return FAILED(hr) ? hr : Verify(saved,real);
}

// Only Adopt can fill a pair, so a nonempty pair has passed every check
// that does not depend on the output it will replace.
class Pair {
    ComPtr<IDirect3DSurface9> color,depth;
    IDirect3DDevice9* device=nullptr; // Pinned by both surfaces.
    D3DSURFACE_DESC color_desc{},depth_desc{};

    static Reason Inspect(IDirect3DDevice9* real,IDirect3DSurface9* surface,DWORD usage,
                          D3DSURFACE_DESC& desc) noexcept {
        ComPtr<IDirect3DDevice9> owner,container;
        if (FAILED(surface->GetDevice(&owner)) || owner.Get()!=real) return Reason::Device;
        // A standalone surface reports its device. Texture levels and swap
        // chain images report the resource through which others can reach them.
        if (FAILED(surface->GetContainer(__uuidof(IDirect3DDevice9),
                reinterpret_cast<void**>(container.GetAddressOf()))) ||
            container.Get()!=real) return Reason::Container;
        if (FAILED(surface->GetDesc(&desc)) || desc.Type!=D3DRTYPE_SURFACE ||
            desc.Pool!=D3DPOOL_DEFAULT || !(desc.Usage&usage)) return Reason::Surface;
        return Reason::Accepted;
    }
    static Reason Same_Shape(const D3DSURFACE_DESC& a,const D3DSURFACE_DESC& b) noexcept {
        if (a.Width!=b.Width || a.Height!=b.Height) return Reason::Extent;
        if (a.MultiSampleType!=b.MultiSampleType ||
            a.MultiSampleQuality!=b.MultiSampleQuality) return Reason::Samples;
        return Reason::Accepted;
    }
    Output_State Bound(DWORD targets) const noexcept {
        Output_State out;
        out.targets=targets;
        out.colors[0]=color;
        out.depth=depth;
        out.viewport={0,0,color_desc.Width,color_desc.Height,0,1};
        out.scissor={0,0,static_cast<LONG>(color_desc.Width),static_cast<LONG>(color_desc.Height)};
        return out;
    }
public:
    // BOTH the primary and private depth surfaces must have been created
    // with Discard=FALSE. Unbinding a discardable primary loses its contents.
    // D3D9 cannot query this flag, so the caller must know both creations.
    Reason Adopt(IDirect3DDevice9* real,IDirect3DSurface9* private_color,
                 IDirect3DSurface9* private_depth) noexcept {
        *this={};
        if (!real || !private_color || !private_depth) return Reason::Incomplete;
        if (private_color==private_depth) return Reason::Alias;
        D3DSURFACE_DESC c{},d{};
        auto why=Inspect(real,private_color,D3DUSAGE_RENDERTARGET,c);
        if (why!=Reason::Accepted) return why;
        why=Inspect(real,private_depth,D3DUSAGE_DEPTHSTENCIL,d);
        if (why!=Reason::Accepted) return why;
        if ((c.Format!=D3DFMT_A8R8G8B8 && c.Format!=D3DFMT_X8R8G8B8) ||
            (d.Format!=D3DFMT_D24S8 && d.Format!=D3DFMT_D24X8)) return Reason::Format;
        if (!c.Width || !c.Height) return Reason::Extent;
        // A nonmaskable type does not state an actual sample count.
        if (c.MultiSampleType==D3DMULTISAMPLE_NONMASKABLE) return Reason::Samples;
        why=Same_Shape(c,d);
        if (why!=Reason::Accepted) return why;
        color=private_color;
        depth=private_depth;
        device=real;
        color_desc=c;
        depth_desc=d;
        return Reason::Accepted;
    }
    Reason Replaces(IDirect3DDevice9* real,const Output_State& output) const noexcept {
        if (!device || !color || !depth || !output.targets || output.targets>4 || !output.colors[0] || !output.depth) return Reason::Incomplete;
        if (device!=real) return Reason::Device;
        if (output.depth==depth) return Reason::Alias;
        for (const auto& bound:output.colors) if (bound==color) return Reason::Alias;
        for (DWORD i=1;i<4;++i) if (output.colors[i]) return Reason::Mrt;
        D3DSURFACE_DESC c{},d{};
        if (FAILED(output.colors[0]->GetDesc(&c)) || FAILED(output.depth->GetDesc(&d))) return Reason::Baseline;
        if (c.Format!=color_desc.Format || d.Format!=depth_desc.Format) return Reason::Format;
        const auto why=Same_Shape(c,color_desc);
        return why!=Reason::Accepted ? why : Same_Shape(d,depth_desc);
    }
    HRESULT Check_Bound(IDirect3DDevice9* real,DWORD targets,bool& held) const noexcept {
        held=false;
        Output_State actual;
        const auto hr=actual.Read_Output(real,targets);
        if (FAILED(hr)) return hr;
        held=Bound(targets).Same_Output(actual);
        return held ? S_OK : D3DERR_INVALIDCALL;
    }
    // Prove the bindings before clearing. Target zero resets the viewport,
    // so both rectangles are always set after both surfaces.
    HRESULT Enter(IDirect3DDevice9* real,DWORD targets) const noexcept {
        const auto output=Bound(targets);
        HRESULT hr;
        if (FAILED(hr=real->SetRenderTarget(0,color.Get()))) return hr;
        if (FAILED(hr=real->SetDepthStencilSurface(depth.Get()))) return hr;
        if (FAILED(hr=real->SetViewport(&output.viewport))) return hr;
        if (FAILED(hr=real->SetScissorRect(&output.scissor))) return hr;
        bool held;
        if (FAILED(hr=Check_Bound(real,targets,held))) return hr;
        const DWORD planes=D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER |
            (depth_desc.Format==D3DFMT_D24S8 ? D3DCLEAR_STENCIL : 0);
        return real->Clear(0,nullptr,planes,0xff000000,1,0);
    }
};

// Written by the worker. The owner may read it only after the join.
struct Receipt {
    Reason reason=Reason::Not_Run;
    bool entered=false; // False proves that no device setter was called.
    HRESULT work=D3DERR_INVALIDCALL,restoration=S_OK;
};

// Bind only after checking the actual output on the worker. A failed bind
// may have changed part of the device state, so it also needs restoration.
class Scope {
    Starting_State saved;
    const Pair& target;
    Receipt& receipt;
    bool active=false;
public:
    Scope(const Pair& pair,Receipt& record) noexcept : target(pair),receipt(record) {}
    Scope(const Scope&)=delete;
    ~Scope() { if (active) Finish(E_ABORT); }
    [[nodiscard]] HRESULT Begin(IDirect3DDevice9* real,const Output_State& expected) noexcept {
        if (active || !real) return D3DERR_INVALIDCALL;
        receipt={};
        receipt.reason=Reason::Baseline;
        auto hr=saved.Acquire(real);
        if (FAILED(hr)) return receipt.work=hr;
        if (!expected.Same_Output(saved)) return receipt.work;
        receipt.reason=target.Replaces(real,saved);
        if (receipt.reason!=Reason::Accepted) return receipt.work;
        active=receipt.entered=true;
        receipt.reason=Reason::Bind;
        hr=target.Enter(real,saved.targets);
        if (FAILED(hr)) return Finish(hr);
        receipt.reason=Reason::Replay;
        return S_OK;
    }
    HRESULT Finish(HRESULT hr) noexcept {
        if (!std::exchange(active,false)) return D3DERR_INVALIDCALL;
        auto* real=saved.device.Get();
        if (SUCCEEDED(hr)) {
            bool held;
            hr=target.Check_Bound(real,saved.targets,held);
            receipt.reason=held ? Reason::Accepted : Reason::Escaped;
        }
        receipt.work=hr;
        receipt.restoration=Restore(saved,real);
        return Combine(hr,receipt.restoration);
    }
};

// Push as a nondraw command between BeginScene and EndScene. The packet must
// pin the source tape, and the owner must retain both tapes until the GPU
// fence that follows this packet. A failure stops the packet's later draws.
struct Sample {
    Pair target;
    Output_State expected; // The output the owner believes is bound here.
    isolated_sample::Isolated_Sample_Plan plan;
    Receipt receipt{};

    HRESULT operator()(Tape::Playback& out,IDirect3DDevice9* real) noexcept {
        using namespace isolated_sample;
        receipt={};
        const auto status=Validate_Playback(plan,out,real);
        constexpr auto capacity=sizeof(out.completed)/sizeof(*out.completed);
        if (!Eligible(status) || out.result.samples>=capacity) {
            receipt.reason=status==Eligibility::Chain_Node_Mismatch ||
                status==Eligibility::Scope_Whole_Body || out.result.samples>=capacity ?
                Reason::Commands : Reason::Source;
            return receipt.work;
        }
        Scope scope(target,receipt);
        auto hr=scope.Begin(real,expected);
        if (FAILED(hr)) return hr;
        const auto before=out.result.samples;
        hr=Execute_Isolated_Sample(plan,out,real);
        if (SUCCEEDED(hr) && out.result.samples-before!=plan.slice.draws) hr=D3DERR_INVALIDCALL;
        return scope.Finish(hr);
    }
};
}
