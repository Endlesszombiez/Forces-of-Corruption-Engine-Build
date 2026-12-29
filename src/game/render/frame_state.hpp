#pragma once
#include "frame_tape.hpp"
#include <wrl/client.h>

namespace engine::graphics::frames {
namespace frame_state_detail {
using Microsoft::WRL::ComPtr;

// Construct on the owner before Clear. Never recapture a block while its tape
// is outstanding. Tape retirement releases the block and the retained bindings
// together. Buffer writes still need ordered uploads or a producer barrier.
struct Starting_State {
    ComPtr<IDirect3DDevice9> device;
    ComPtr<IDirect3DStateBlock9> block;
    ComPtr<IDirect3DSurface9> colors[4],depth;
    ComPtr<IDirect3DVertexBuffer9> stream;
    DWORD targets=0;
    UINT offset=0,stride=0;
    D3DVIEWPORT9 viewport{};
    RECT scissor{};
    D3DMATRIX world{},view{},projection{};
    bool mixed=false;
    BOOL software=FALSE;

    bool Acquire(IDirect3DDevice9* real) noexcept {
        D3DDEVICE_CREATION_PARAMETERS creation{};
        D3DCAPS9 caps{};
        if (FAILED(real->GetCreationParameters(&creation)) ||
            (creation.BehaviorFlags&D3DCREATE_PUREDEVICE) ||
            FAILED(real->GetDeviceCaps(&caps)) ||
            !caps.NumSimultaneousRTs || caps.NumSimultaneousRTs>4) return false;
        device=real;
        mixed=(creation.BehaviorFlags&D3DCREATE_MIXED_VERTEXPROCESSING)!=0;
        if (mixed) software=real->GetSoftwareVertexProcessing();

        // CreateStateBlock captures immediately. Render and depth targets are
        // separate bindings. Preserve absent optional targets explicitly too.
        if (FAILED(real->CreateStateBlock(D3DSBT_ALL,&block)) || !block) return false;
        targets=caps.NumSimultaneousRTs;
        for (DWORD i=0;i<targets;++i) {
            const auto hr=real->GetRenderTarget(i,&colors[i]);
            if (i && hr==D3DERR_NOTFOUND) continue;
            if (FAILED(hr) || (!i && !colors[i])) return false;
        }
        const auto hr=real->GetDepthStencilSurface(&depth);
        if (FAILED(hr) && hr!=D3DERR_NOTFOUND) return false;

        // The engine can suppress clean transform and stream bindings. Keep
        // their exact native values, including the offset of stream zero.
        return SUCCEEDED(real->GetViewport(&viewport)) &&
               SUCCEEDED(real->GetScissorRect(&scissor)) &&
               SUCCEEDED(real->GetTransform(D3DTS_WORLD,&world)) &&
               SUCCEEDED(real->GetTransform(D3DTS_VIEW,&view)) &&
               SUCCEEDED(real->GetTransform(D3DTS_PROJECTION,&projection)) &&
               SUCCEEDED(real->GetStreamSource(0,&stream,&offset,&stride));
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

inline bool Capture_State(Tape& tape,IDirect3DDevice9* real) noexcept {
    if (!real || tape.count || (tape.device && tape.device!=real)) return false;
    frame_state_detail::Starting_State state;
    if (!state.Acquire(real)) return false;
    // A failed Push destroys this temporary without touching device state.
    return tape.Push("RestoreFrameState",[state=std::move(state)](IDirect3DDevice9* d) noexcept {
        return state.Apply(d);
    });
}
}
