#include "game/render/geometry_inputs.hpp"
#include <cassert>
#include <cstdio>
#include <memory>

namespace {
using namespace engine::graphics;
struct Resource {
    unsigned refs=1;
    unsigned AddRef() { return ++refs; }
    unsigned Release() { assert(refs); return --refs; }
};
using Descriptor=mesh_inputs::Geometry_Input<Resource,Resource,Resource>;
}

int main() {
    auto levels=std::make_unique<mesh_inputs::Levels>();
    Resource ib,vb,layout;
    Descriptor pin;
    int v[]={8,16,32}, t[]={3,7,12};
    Mesh_Geometry mesh{};
    mesh.Vertices=32;
    mesh.Primitives=12;
    mesh.Format=4;
    mesh.Levels=3;
    mesh.Scale_Level=1;
    mesh.Stride=24;
    mesh.Indices=&ib;
    mesh.Vertices_Buffer=&vb;
    mesh.Vertex_Levels={v,v+3,v+3};
    mesh.Primitive_Levels={t,t+3,t+3};
    assert(!pin.Capture(*levels,mesh,nullptr));
    mesh.Vertex_Levels.Last--;
    assert(!pin.Capture(*levels,mesh,&layout));
    mesh.Vertex_Levels.Last++;
    mesh.Primitive_Levels.End--;
    assert(!pin.Capture(*levels,mesh,&layout));
    mesh.Primitive_Levels.End++;
    levels->used=levels->capacity-2;
    assert(!pin.Capture(*levels,mesh,&layout));
    assert(levels->used==levels->capacity-2 && ib.refs==1 && vb.refs==1 && layout.refs==1);
    --levels->used;
    assert(pin.Capture(*levels,mesh,&layout));
    assert(levels->used==levels->capacity && ib.refs==2 && vb.refs==2 && layout.refs==2);
    auto& view=pin.view;
    mesh={};
    std::memset(v,0,sizeof v);
    std::memset(t,0,sizeof t);
    ib.Release(); vb.Release(); layout.Release();
    assert(view.Vertices==32 && view.Primitives==12 && view.Stride==24 && view.Scale_Level);
    assert(view.Format==4 && view.Levels==3 && view.Indices==&ib && view.Vertices_Buffer==&vb);
    assert(view.Vertex_Levels.size()==3 && view.Vertex_Levels.First[1]==16);
    assert(view.Primitive_Levels.size()==3 && view.Primitive_Levels.First[2]==12);
    {
        // Recording takes independent references before the frame returns.
        auto recorded=pin.indices,stream=pin.stream,decl=pin.declaration;
        pin.Release();
        assert(ib.refs==1 && vb.refs==1 && layout.refs==1 && !pin.key);
        mesh.Indices=&ib;
        mesh.Vertices_Buffer=&vb;
        mesh.Levels=2;
        mesh.Stride=48;
        assert(pin.Capture(*levels,mesh,&layout));
        assert(!view.Vertex_Levels.size() && !view.Primitive_Levels.size());
        pin.Release();
    }
    assert(!ib.refs && !vb.refs && !layout.refs);
    std::puts("Geometry ownership, invalid and empty tables, capacity, pin transfer and release passed");
}
