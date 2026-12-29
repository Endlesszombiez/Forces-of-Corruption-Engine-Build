#pragma once
#include "mesh_render.hpp"
#include <d3d9.h>
#include <wrl/client.h>
#include <cstring>

namespace engine::graphics::mesh_inputs {
// ACT owns the selection table through all material passes. Capture_Mesh
// copies selected inputs and takes its own references before publication.
struct Levels {
    static constexpr unsigned capacity=65536;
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

template<class Index,class Vertex,class Declaration>
struct Geometry_Input {
    Mesh_Geometry view{};
    Microsoft::WRL::ComPtr<Index> indices;
    Microsoft::WRL::ComPtr<Vertex> stream;
    Microsoft::WRL::ComPtr<Declaration> declaration;
    std::uintptr_t key=0;

    bool Capture(Levels& levels,const Mesh_Geometry& mesh,Declaration* layout) noexcept {
        if (!mesh.Indices || !mesh.Vertices_Buffer || !layout || mesh.Levels<1 ||
            mesh.Vertices<0 || mesh.Primitives<0 || !mesh.Stride) return false;
        unsigned n=0,vertices=0;
        if (mesh.Levels>1 && (!Levels::Valid(mesh.Primitive_Levels,n) ||
            !Levels::Valid(mesh.Vertex_Levels,vertices) || vertices<n ||
            n>Levels::capacity-levels.used)) return false;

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
}
