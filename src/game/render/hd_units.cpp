#include "texture_budget.hpp"
#include "unit_models.hpp"
#include "asset_manager.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "renderable_mesh.hpp"
#include "game/profile/enhancements.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/model/vertex_types.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include <atomic>
#include <cstdio>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <wrl/client.h>

namespace engine::graphics::units {
namespace {
// Gameplay owns the original CPU mesh, materials, bone palettes and collision.
// Hierarchy clones share alD3dMesh. Bind only the color-pass buffers to that
// identity, without extending any recovered object or save layout.
using Microsoft::WRL::ComPtr;
struct Buffer {
    alD3dMesh* Original;
    ComPtr<IDirect3DIndexBuffer9> Indices;
    ComPtr<IDirect3DVertexBuffer9> Vertices;
    UINT Count=0, Triangles=0;

    bool Upload(const Part& part, const D3DCAPS9& caps) {
        auto* type=model::Get_Vertex_Type(Original->Format);
        if (!type || !Original->Stride || type->Methods->Size(type)!=Original->Stride ||
            Original->Bones.Count!=static_cast<int>(part.Bones.size())) return false;
        for (int i=0; i<Original->Bones.Count; ++i)
            if (part.Bones[i]!=static_cast<unsigned>(Original->Bones.Values[i])) return false;
        Count=static_cast<UINT>(part.Vertices.size());
        Triangles=static_cast<UINT>(part.Indices.size()/3);
        if (Count-1>caps.MaxVertexIndex || Triangles>caps.MaxPrimitiveCount ||
            Count>UINT_MAX/Original->Stride) return false;
        const auto bytes=static_cast<UINT>(part.Indices.size()*4);
        auto* d=Device();
        if (FAILED(d->CreateIndexBuffer(bytes,0,D3DFMT_INDEX32,D3DPOOL_MANAGED,&Indices,nullptr)) ||
            FAILED(d->CreateVertexBuffer(Count*Original->Stride,0,Original->FVF,D3DPOOL_MANAGED,&Vertices,nullptr)))
            return false;
        void* data=nullptr;
        if (FAILED(Indices->Lock(0,bytes,&data,0))) return false;
        std::memcpy(data,part.Indices.data(),bytes);
        if (FAILED(Indices->Unlock()) || FAILED(Vertices->Lock(0,0,&data,0))) return false;
        auto* dst=static_cast<unsigned char*>(data);
        for (const auto& v:part.Vertices) {
            type->Methods->Pack(type,dst,v.data());
            dst+=Original->Stride;
        }
        return SUCCEEDED(Vertices->Unlock());
    }
};
struct Replacement {
    std::string Name;
    Model Pending;
    std::vector<Buffer> Parts;
    bool Failed=false, Reported=false;
    uint64_t Payload=0;
    ~Replacement() { hd_mesh_payload-=Payload; }
    bool Upload() {
        D3DCAPS9 caps{};
        if (!Device() || FAILED(Device()->GetDeviceCaps(&caps))) return false;
        for (size_t i=0; i<Parts.size(); ++i)
            if (!Parts[i].Upload(Pending[i],caps)) return false;
        for (const auto& part:Parts)
            Payload+=uint64_t(part.Count)*part.Original->Stride+uint64_t(part.Triangles)*12;
        hd_mesh_payload+=Payload;
        Pending.clear();
        return true;
    }
};
struct Binding { std::shared_ptr<Replacement> Owner; size_t Index; };
std::mutex lock;
std::unordered_map<void*,Binding> bindings;
std::atomic_bool active=false;
}

void Attach(const Asset_Load_Context& context) noexcept {
    if (!context.Renderables.ActiveCount || !enhancements::Enabled(enhancements::Feature::HD_Art)) return;
    try {
        std::vector<std::string_view> slots;
        std::vector<alD3dMesh*> originals;
        for (int i=0; i<context.Renderables.ActiveCount; ++i) {
            auto* r=static_cast<Renderable*>(context.Renderables.Vector[i]);
            if (!r || r->Runtime_Type()!=Mesh_Renderable_Type()) continue;
            auto& parts=static_cast<Renderable_Mesh*>(r)->Submeshes;
            for (int j=0; j<parts.Count; ++j) {
                slots.emplace_back(r->Name());
                originals.push_back(static_cast<alD3dMesh*>(parts.Data[j].Mesh));
            }
        }
        if (slots.empty()) return;
        auto model=Read_HD(context.Name,slots);
        if (model.empty()) return;
        auto group=std::make_shared<Replacement>();
        group->Name=context.Name;
        for (const auto& part:model) {
            auto* original=originals[part.Target];
            if (!original) throw std::runtime_error("missing mesh");
            group->Parts.push_back(Buffer{original});
        }
        group->Pending=std::move(model);
        // Worker loads publish before deferred uploads finish. Wait until the
        // first draw to pack all surfaces together on the device thread.
        std::lock_guard guard(lock);
        try {
            for (size_t i=0; i<group->Parts.size(); ++i)
                if (!bindings.emplace(group->Parts[i].Original,Binding{group,i}).second)
                    throw std::runtime_error("duplicate mesh");
            active=true;
        } catch (...) {
            std::erase_if(bindings,[&](const auto& e){return e.second.Owner==group;});
            throw;
        }
    } catch (...) {
        std::fprintf(stderr,"HD3D incompatible model: %s. Using original.\n",context.Name.c_str());
    }
}
void Forget(void* mesh) noexcept {
    if (!active) return;
    std::lock_guard guard(lock);
    auto it=bindings.find(mesh);
    if (it==bindings.end()) return;
    // Any unuploaded siblings still refer to this mesh for vertex packing.
    if (!it->second.Owner->Pending.empty()) it->second.Owner->Failed=true;
    bindings.erase(it);
    active=!bindings.empty();
}
bool Draw_HD(void* mesh) {
    if (!active || !enhancements::Enabled(enhancements::Feature::HD_Art)) return false;
    Binding binding;
    {
        std::lock_guard guard(lock);
        auto it=bindings.find(mesh);
        if (it==bindings.end() || it->second.Owner->Failed) return false;
        binding=it->second;
        auto& group=*binding.Owner;
        if (!group.Pending.empty() && !group.Upload()) {
            group.Failed=true;
            group.Parts.clear();
            group.Pending.clear();
            std::fprintf(stderr,"HD3D upload failed: %s. Using original.\n",group.Name.c_str());
            return false;
        }
    }
    auto& group=*binding.Owner;
    const auto& b=group.Parts[binding.Index];
    if (FAILED(leaf::Set_Cached_Indices_LY(b.Indices.Get())) ||
        FAILED(leaf::Set_Stream_Source_MS(0,b.Vertices.Get(),0,b.Original->Stride)) ||
        FAILED(Device()->SetVertexDeclaration(model::Vertex_Declaration(b.Original->Format))) ||
        FAILED(leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,b.Count,0,b.Triangles))) {
        Invalidate_Device_Bindings();
        group.Failed=true;
        std::fprintf(stderr,"HD3D draw failed: %s. Using original.\n",group.Name.c_str());
        return false;
    }
    if (!group.Reported) {
        group.Reported=true;
        std::fprintf(stderr,"HD3D drawn: %s INDEX32 vertices=%u triangles=%u\n",group.Name.c_str(),b.Count,b.Triangles);
    }
    return true;
}
}
