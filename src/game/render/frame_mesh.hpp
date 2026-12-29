#pragma once
#include "frame_tape.hpp"
#include <wrl/client.h>

namespace engine::graphics::frames {
// One material pass, in authored order. The preceding effect commands select
// the shaders, textures and blend state. Keep both buffers pinned even when
// the owner cache elides a redundant bind. Only the tape owns constants/LODs.
struct Mesh {
    Microsoft::WRL::ComPtr<IDirect3DIndexBuffer9> indices;
    Microsoft::WRL::ComPtr<IDirect3DVertexBuffer9> stream;
    Microsoft::WRL::ComPtr<IDirect3DVertexDeclaration9> declaration;
    bool change_indices,change_stream;
    unsigned stride;
    struct Level { int vertices,triangles; };
    Level base;
    int levels,selected;
    unsigned count;
    const Level* table;
    const float* constants;
    unsigned low,high_first,high_count;

    Level Geometry() const noexcept {
        if (levels<=1) return base;
        if (count) return table[unsigned(selected)<count ? unsigned(selected) : count-1];
        return {(base.vertices/levels)*selected,(base.triangles/levels)*selected};
    }
    template<class Device> HRESULT Submit(Device* device,const float* rebuilt=nullptr) const noexcept {
        return Submit_View(device,rebuilt ? rebuilt : constants,change_indices,change_stream);
    }
    template<class Device> HRESULT Submit_View(Device* device,const float* upload,
                                                bool bind_indices,bool bind_stream) const noexcept {
        HRESULT hr;
        if (bind_indices && FAILED(hr=device->SetIndices(indices.Get()))) return hr;
        if (bind_stream && FAILED(hr=device->SetStreamSource(0,stream.Get(),0,stride))) return hr;
        if (FAILED(hr=device->SetVertexDeclaration(declaration.Get()))) return hr;
        if (low && FAILED(hr=device->SetVertexShaderConstantF(0,upload,low))) return hr;
        if (high_count && FAILED(hr=device->SetVertexShaderConstantF(
            high_first,upload+4*low,high_count))) return hr;
        const auto range=Geometry();
        return device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,range.vertices,0,range.triangles);
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};
}
