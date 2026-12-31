#pragma once
#include "frame_tape.hpp"
#include <wrl/client.h>

namespace engine::graphics::frames {
namespace frame_state_detail {
using Microsoft::WRL::ComPtr;

// State blocks do not own the output surfaces. A retained world may only
// draw into this presentation's actual outputs, including absent MRTs.
struct Output_State {
    ComPtr<IDirect3DSurface9> colors[4],depth;
    DWORD targets=0;
    D3DVIEWPORT9 viewport{};
    RECT scissor{};

    HRESULT Read_Output(IDirect3DDevice9* real,DWORD count) noexcept {
        if (!count || count>4) return D3DERR_INVALIDCALL;
        targets=count;
        for (DWORD i=0;i<targets;++i) {
            const auto hr=real->GetRenderTarget(i,&colors[i]);
            if (i && hr==D3DERR_NOTFOUND) continue;
            if (FAILED(hr)) return hr;
            if (!i && !colors[i]) return D3DERR_INVALIDCALL;
        }
        auto hr=real->GetDepthStencilSurface(&depth);
        if (FAILED(hr) && hr!=D3DERR_NOTFOUND) return hr;
        hr=real->GetViewport(&viewport);
        if (FAILED(hr)) return hr;
        return real->GetScissorRect(&scissor);
    }
    bool Same_Output(const Output_State& other) const noexcept {
        if (!targets || targets!=other.targets || depth.Get()!=other.depth.Get() ||
            std::memcmp(&viewport,&other.viewport,sizeof viewport) ||
            std::memcmp(&scissor,&other.scissor,sizeof scissor)) return false;
        for (DWORD i=0;i<targets;++i)
            if (colors[i].Get()!=other.colors[i].Get()) return false;
        return true;
    }
};

// Never recapture a block while its tape is outstanding. Tape retirement
// releases the block and retained bindings together. Buffer writes still
// need ordered uploads or a producer barrier.
struct Starting_State : Output_State {
    ComPtr<IDirect3DDevice9> device;
    ComPtr<IDirect3DStateBlock9> block;
    ComPtr<IDirect3DVertexBuffer9> stream;
    UINT offset=0,stride=0;
    D3DMATRIX world{},view{},projection{};
    bool mixed=false;
    BOOL software=FALSE;

    HRESULT Acquire(IDirect3DDevice9* real) noexcept {
        D3DDEVICE_CREATION_PARAMETERS creation{};
        D3DCAPS9 caps{};
        auto hr=real->GetCreationParameters(&creation);
        if (FAILED(hr)) return hr;
        if (creation.BehaviorFlags&D3DCREATE_PUREDEVICE) return D3DERR_INVALIDCALL;
        if (FAILED(hr=real->GetDeviceCaps(&caps))) return hr;
        device=real;
        mixed=(creation.BehaviorFlags&D3DCREATE_MIXED_VERTEXPROCESSING)!=0;
        if (mixed) software=real->GetSoftwareVertexProcessing();

        // CreateStateBlock captures immediately. Return the native error
        // unchanged so a failed restoration can still trigger device recovery.
        if (FAILED(hr=real->CreateStateBlock(D3DSBT_ALL,&block))) return hr;
        if (!block) return E_FAIL;
        if (FAILED(hr=Read_Output(real,caps.NumSimultaneousRTs))) return hr;

        // The engine can suppress clean transform and stream bindings. Keep
        // their exact native values, including the offset of stream zero.
        if (FAILED(hr=real->GetTransform(D3DTS_WORLD,&world))) return hr;
        if (FAILED(hr=real->GetTransform(D3DTS_VIEW,&view))) return hr;
        if (FAILED(hr=real->GetTransform(D3DTS_PROJECTION,&projection))) return hr;
        return real->GetStreamSource(0,&stream,&offset,&stride);
    }

    HRESULT Apply(IDirect3DDevice9* real) const noexcept {
        if (real!=device.Get()) return D3DERR_INVALIDCALL;
        HRESULT hr;
        if (mixed && real->GetSoftwareVertexProcessing()!=software) {
            hr=real->SetSoftwareVertexProcessing(software);
            if (FAILED(hr)) return hr;
        }
        for (DWORD i=0;i<targets;++i) {
            hr=real->SetRenderTarget(i,colors[i].Get());
            if (FAILED(hr)) return hr;
        }
        // Bind directly, without detaching a potentially discardable surface.
        hr=real->SetDepthStencilSurface(depth.Get());
        if (FAILED(hr)) return hr;
        hr=block->Apply();
        if (FAILED(hr)) return hr;
        hr=real->SetTransform(D3DTS_WORLD,&world);
        if (FAILED(hr)) return hr;
        hr=real->SetTransform(D3DTS_VIEW,&view);
        if (FAILED(hr)) return hr;
        hr=real->SetTransform(D3DTS_PROJECTION,&projection);
        if (FAILED(hr)) return hr;
        hr=real->SetStreamSource(0,stream.Get(),offset,stride);
        if (FAILED(hr)) return hr;
        // SetRenderTarget resets the viewport. Clear must use the captured
        // rectangle, even if the original target covers a larger surface.
        hr=real->SetViewport(&viewport);
        if (FAILED(hr)) return hr;
        return real->SetScissorRect(&scissor);
    }
};
}

// A cached null shader can suppress the first SetVertexShader of a frame.
// Query while the device owner is already capturing the non-pure baseline.
// An unsupported query or a bound shader leaves the draw unproven.
template<class Device> bool Fixed_Vertex_Baseline(Device* real) noexcept {
    Microsoft::WRL::ComPtr<IDirect3DVertexShader9> vertex;
    return real->GetVertexShader(vertex.GetAddressOf())==S_OK && !vertex;
}

inline bool Capture_State(Tape& tape,IDirect3DDevice9* real) noexcept {
    if (!real || tape.count || (tape.device && tape.device!=real)) return false;
    frame_state_detail::Starting_State state;
    if (FAILED(state.Acquire(real))) return false;
    tape.fixed_vertex=tick_assets && Fixed_Vertex_Baseline(real);
    // A failed Push destroys this temporary without touching device state.
    return tape.Push("RestoreFrameState",[state=std::move(state)](IDirect3DDevice9* d) noexcept {
        return state.Apply(d);
    });
}
}
