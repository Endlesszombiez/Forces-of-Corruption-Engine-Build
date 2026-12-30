#pragma once
#include "mesh_render.hpp"
#include <d3d9.h>
#include <wrl/client.h>
#include <cstring>

namespace engine::graphics::mesh_inputs {
template<unsigned Size>
struct Level_Storage {
    static constexpr unsigned capacity=Size;
    int vertices[capacity],triangles[capacity];
    unsigned used=0;
    static bool Valid(const game_stl::Vector<int>& v,unsigned& count) noexcept {
        const auto first=reinterpret_cast<std::uintptr_t>(v.First);
        const auto last=reinterpret_cast<std::uintptr_t>(v.Last);
        const auto end=reinterpret_cast<std::uintptr_t>(v.End);
        if ((!first && end) || first>last || last>end || (first|last|end)%alignof(int) ||
            (last-first)/sizeof(int)>256) return false;
        count=unsigned((last-first)/sizeof(int));
        return true;
    }
};

using Levels=Level_Storage<65536>;

template<class Index,class Vertex,class Declaration>
struct Buffers {
    Microsoft::WRL::ComPtr<Index> indices;
    Microsoft::WRL::ComPtr<Vertex> stream;
    Microsoft::WRL::ComPtr<Declaration> declaration;
};
using Pins=Buffers<IDirect3DIndexBuffer9,IDirect3DVertexBuffer9,IDirect3DVertexDeclaration9>;

template<class Index,class Vertex,class Declaration>
struct Geometry_Input : Buffers<Index,Vertex,Declaration> {
    using Base=Buffers<Index,Vertex,Declaration>;
    using Base::indices;
    using Base::stream;
    using Base::declaration;
    Mesh_Geometry view{};
    std::uintptr_t key=0;

    bool Matches(const Mesh_Geometry& mesh,Declaration* layout) const noexcept {
        if (view.Indices!=mesh.Indices || view.Vertices_Buffer!=mesh.Vertices_Buffer ||
            declaration.Get()!=layout || view.Format!=mesh.Format || view.Stride!=mesh.Stride ||
            view.Vertices!=mesh.Vertices || view.Primitives!=mesh.Primitives ||
            view.Levels!=mesh.Levels || view.Scale_Level!=mesh.Scale_Level) return false;
        if (view.Levels==1) return true;
        unsigned n=0,vertices=0;
        return Levels::Valid(mesh.Primitive_Levels,n) && Levels::Valid(mesh.Vertex_Levels,vertices) &&
            vertices>=n && n==view.Primitive_Levels.size() &&
            (!n || (!std::memcmp(view.Primitive_Levels.First,mesh.Primitive_Levels.First,n*sizeof(int)) &&
                    !std::memcmp(view.Vertex_Levels.First,mesh.Vertex_Levels.First,n*sizeof(int))));
    }
    template<unsigned N>
    bool Capture(Level_Storage<N>& levels,const Mesh_Geometry& mesh,Declaration* layout) noexcept {
        if (!mesh.Indices || !mesh.Vertices_Buffer || !layout || mesh.Levels<1 ||
            mesh.Vertices<0 || mesh.Primitives<0 || !mesh.Stride) return false;
        unsigned n=0,vertices=0;
        if (mesh.Levels>1 && (!Levels::Valid(mesh.Primitive_Levels,n) ||
            !Levels::Valid(mesh.Vertex_Levels,vertices) || vertices<n ||
            n>N-levels.used)) return false;

        auto* v=levels.vertices+levels.used;
        auto* t=levels.triangles+levels.used;
        if (n) {
            std::memcpy(v,mesh.Vertex_Levels.First,n*sizeof(int));
            std::memcpy(t,mesh.Primitive_Levels.First,n*sizeof(int));
            levels.used+=n;
        }
        view.Vertex_Levels={v,v+n,v+n};
        view.Primitive_Levels={t,t+n,t+n};
        view.Vertices=mesh.Vertices;
        view.Primitives=mesh.Primitives;
        view.Format=mesh.Format;
        view.Stride=mesh.Stride;
        view.Levels=mesh.Levels;
        view.Scale_Level=mesh.Scale_Level;
        indices=static_cast<Index*>(mesh.Indices);
        stream=static_cast<Vertex*>(mesh.Vertices_Buffer);
        declaration=layout;
        view.Indices=indices.Get();
        view.Vertices_Buffer=stream.Get();
        key=reinterpret_cast<std::uintptr_t>(&mesh);
        return true;
    }
    void Release() noexcept {
        indices.Reset();
        stream.Reset();
        declaration.Reset();
        view.Indices=view.Vertices_Buffer=nullptr;
        key=0;
    }
};
using Geometry=Geometry_Input<IDirect3DIndexBuffer9,IDirect3DVertexBuffer9,IDirect3DVertexDeclaration9>;

// ACT builds the index once after main and shadow collection. The key is
// a pinned buffer, never a game object. On a second view validate all
// fields, including the actual LOD table and the current declaration.
// Full clusters and unusual layouts retain the private per-task path.
template<class Entry,unsigned Capacity=512,unsigned Rows=2048>
struct Directory {
    static_assert(Capacity && !(Capacity&(Capacity-1)));
    Entry entries[Capacity];
    unsigned slots[2*Capacity]{};
    Level_Storage<Rows> levels;
    unsigned used=0;
    template<class Layout>
    const Entry* Find(const Mesh_Geometry& mesh,Layout* layout,unsigned& vacant) const noexcept {
        const auto hash=(reinterpret_cast<std::uintptr_t>(mesh.Vertices_Buffer)>>4)*11400714819323198485ull;
        vacant=2*Capacity;
        for (unsigned i=0;i<16;++i) {
            const auto slot=(unsigned(hash>>32)+i)&(2*Capacity-1);
            const auto index=slots[slot];
            if (!index) { vacant=slot; break; }
            if (entries[index-1].Matches(mesh,layout)) return &entries[index-1];
        }
        return nullptr;
    }
    template<class Layout>
    const Entry* Intern(const Mesh_Geometry& mesh,Layout* layout) noexcept {
        unsigned slot;
        if (auto* entry=Find(mesh,layout,slot)) return entry;
        if (slot==2*Capacity || used==Capacity || !entries[used].Capture(levels,mesh,layout)) return nullptr;
        entries[used].key=0;
        slots[slot]=++used;
        return &entries[used-1];
    }
};
using Geometry_Page=Directory<Geometry>;
}
