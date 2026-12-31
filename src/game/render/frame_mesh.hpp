#pragma once
#include "frame_tape.hpp"
#include "geometry_inputs.hpp"

namespace engine::graphics::frames {
// One material pass, in authored order. The preceding effect commands select
// the shaders, textures and blend state. Keep both buffers pinned even when
// the owner cache elides a redundant bind. Only the tape owns constants/LODs.
struct Mesh : mesh_inputs::Pins {
    // Shared pins live in this tape or its one GPU-fenced source. The
    // ordinary path owns all three COM references directly in the command.
    const mesh_inputs::Pins* shared=nullptr;
    const mesh_inputs::Pins& Resources() const noexcept { return shared ? *shared : *this; }
    bool change_indices,change_stream,paid=false,sky=false;
    unsigned stride;
    struct Level { int vertices,triangles; };
    Level base;
    int levels,selected;
    unsigned count,low;
    const Level* table;
    const float* constants;
    unsigned high_first,high_count;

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
        const auto& pins=Resources();
        HRESULT hr;
        bool bind_layout=true;
        if (auto* pass=Pass_Bindings::active)
            pass->Geometry(pins.indices.Get(),pins.stream.Get(),stride,pins.declaration.Get(),
                           bind_indices,bind_stream,bind_layout);
        if (bind_indices && FAILED(hr=device->SetIndices(pins.indices.Get()))) return hr;
        if (bind_stream && FAILED(hr=device->SetStreamSource(0,pins.stream.Get(),0,stride))) return hr;
        if (bind_layout && FAILED(hr=device->SetVertexDeclaration(pins.declaration.Get()))) return hr;
        if (low && FAILED(hr=Tape::Upload_Vertex(device,0,upload,low))) return hr;
        if (high_count && FAILED(hr=Tape::Upload_Vertex(device,
            high_first,upload+4*low,high_count))) return hr;
        const auto range=Geometry();
        hr=device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,range.vertices,0,range.triangles);
        if (shared && SUCCEEDED(hr) && Tape::executing) {
            if (sky) {
                auto& result=*Tape::executing;
                const auto now=Stamp();
                if (!result.sky_submitted++) result.sky_first=now;
                result.sky_last=now;
            } else {
                ++Tape::executing->asset_draws;
                Tape::executing->tick_draws+=paid;
            }
        }
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};
}
