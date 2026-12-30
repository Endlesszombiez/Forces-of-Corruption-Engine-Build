#ifdef NDEBUG
#undef NDEBUG
#endif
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

Mesh_Geometry Input(Resource& ib,Resource& vb,int (&vertices)[3],int (&triangles)[3]) {
    Mesh_Geometry mesh{};
    mesh.Indices=&ib;
    mesh.Vertices_Buffer=&vb;
    mesh.Vertices=32;
    mesh.Primitives=12;
    mesh.Format=4;
    mesh.Stride=24;
    mesh.Levels=3;
    mesh.Scale_Level=1;
    mesh.Vertex_Levels={vertices,vertices+3,vertices+3};
    mesh.Primitive_Levels={triangles,triangles+3,triangles+3};
    return mesh;
}

void Directory_Matching() {
    Resource ib,vb,layout,other;
    {
        mesh_inputs::Directory<Descriptor,4,6> page{};
        const Descriptor* first;
        {
            int v[]={8,16,32},t[]={3,7,12};
            auto original=Input(ib,vb,v,t);
            first=page.Intern(original,&layout);
            assert(first && !first->key && first->view.Vertex_Levels.First!=v &&
                   first->view.Primitive_Levels.First!=t);
            v[1]=t[2]=0;
        }
        // A different mesh and table allocation can name the same immutable inputs.
        int v[]={8,16,32},t[]={3,7,12};
        auto fresh=Input(ib,vb,v,t);
        unsigned vacant;
        const auto find=[&](const Mesh_Geometry& candidate) {
            return page.Find(candidate,&layout,vacant);
        };
        assert(first->view.Vertex_Levels.First[1]==16 && first->view.Primitive_Levels.First[2]==12);
        assert(find(fresh)==first && page.Intern(fresh,&layout)==first);
        assert(!page.Find(fresh,&other,vacant));
        auto changed=fresh;
        changed.Indices=&other; assert(!find(changed));
        changed=fresh; changed.Vertices_Buffer=&other; assert(!find(changed));
        changed=fresh; ++changed.Format; assert(!find(changed));
        changed=fresh; ++changed.Stride; assert(!find(changed));
        changed=fresh; ++changed.Vertices; assert(!find(changed));
        changed=fresh; ++changed.Primitives; assert(!find(changed));
        changed=fresh; ++changed.Levels; assert(!find(changed));
        changed=fresh; changed.Scale_Level=0; assert(!find(changed));
        changed=fresh; --changed.Primitive_Levels.Last; assert(!find(changed));
        ++v[1]; assert(!find(fresh)); --v[1];
        ++t[2]; assert(!find(fresh)); --t[2];
        assert(page.used==1 && page.levels.used==3);
        assert(ib.refs==2 && vb.refs==2 && layout.refs==2 && other.refs==1);

        // Malformed ranges must fail both lookup and insertion without consuming a row or slot.
        const auto invalid=[&](const Mesh_Geometry& bad) {
            assert(!find(bad) && !page.Intern(bad,&layout));
            assert(page.used==1 && page.levels.used==3 && find(fresh)==first);
        };
        changed=fresh; --changed.Vertex_Levels.Last; invalid(changed);
        changed=fresh; --changed.Primitive_Levels.End; invalid(changed);
        changed=fresh; changed.Vertex_Levels.First=nullptr; invalid(changed);
        changed=fresh; changed.Primitive_Levels.First=t+2; changed.Primitive_Levels.Last=t+1; invalid(changed);
        int oversized[257]{};
        changed=fresh; changed.Primitive_Levels={oversized,oversized+257,oversized+257}; invalid(changed);
        changed=fresh; changed.Levels=0; invalid(changed);
        changed=fresh; changed.Vertices=-1; invalid(changed);
        changed=fresh; changed.Stride=0; invalid(changed);

        // Same hash, different layout. Fill the last row exactly, then admit a
        // single-level mesh even though there is no room for another LOD table.
        auto* second=page.Intern(fresh,&other);
        assert(second && second!=first && page.Find(fresh,&other,vacant)==second);
        assert(page.levels.used==6 && page.used==2 && find(fresh)==first);
        ++v[0];
        assert(!page.Intern(fresh,&layout) && page.used==2 && page.levels.used==6);
        --v[0];
        assert(page.Intern(fresh,&layout)==first);
        changed=fresh;
        changed.Levels=1;
        auto* single=page.Intern(changed,&layout);
        assert(single && !single->view.Vertex_Levels.size() && !single->view.Primitive_Levels.size());
        changed.Vertex_Levels=changed.Primitive_Levels={};
        assert(page.Intern(changed,&layout)==single && page.used==3 && page.levels.used==6);
        assert(ib.refs==4 && vb.refs==4 && layout.refs==3 && other.refs==2);
    }
    assert(ib.refs==1 && vb.refs==1 && layout.refs==1 && other.refs==1);
}

void Supplement_Lifetime() {
    using Page=mesh_inputs::Supplement_Directory<Descriptor>;
    using Overflow=mesh_inputs::Directory<Descriptor>;
    static_assert(sizeof(Page)<sizeof(Overflow)/32);
    Resource ib,vb,layout,other;
    int v[]={8,16,32},t[]={3,7,12};
    auto mesh=Input(ib,vb,v,t);
    mesh.Levels=1;
    unsigned allocation=0;
    auto writer=std::make_shared_for_overwrite<Page>();
    std::shared_ptr<void> erased=writer;
    const Descriptor* pins[9]{};
    for (int i=0;i<8;++i) {
        mesh.Format=i;
        pins[i]=writer->Intern(mesh,&layout,allocation);
        assert(pins[i] && !pins[i]->key && writer->Bytes()==sizeof(Page));
        assert(writer->Intern(mesh,&layout,allocation)==pins[i]);
    }
    assert(writer->Size()==8 && ib.refs==9 && vb.refs==9 && layout.refs==9);
    mesh.Format=8;
    auto bad=mesh;
    bad.Stride=0;
    assert(!writer->Intern(bad,&layout,allocation) && writer->Bytes()==sizeof(Page));
    mesh.Levels=3;
    pins[8]=writer->Intern(mesh,&layout,allocation);
    assert(pins[8] && writer->Bytes()==sizeof(Page)+sizeof(Overflow));
    assert(writer->Size()==9 && writer->Level_Count()==3 && !allocation);
    // The owner address is the tape identity for pins in either block.
    // Retain it in ACT through early source reclamation and task cleanup.
    std::shared_ptr<const Page> reader=std::static_pointer_cast<const Page>(erased);
    assert(reader.get()==writer.get() && erased.get()==reader.get());
    writer.reset();
    erased.reset();
    for (int i=0;i<9;++i) {
        mesh.Format=i;
        mesh.Levels=i==8 ? 3 : 1;
        assert(reader->Find(mesh,&layout)==pins[i] && !reader->Find(mesh,&other));
    }
    ++v[1];
    assert(!reader->Find(mesh,&layout) && pins[8]->view.Vertex_Levels.First[1]==16);
    --v[1];
    ++t[0];
    assert(!reader->Find(mesh,&layout) && pins[8]->view.Primitive_Levels.First[0]==3);
    assert(reader->Size()==9 && ib.refs==10 && vb.refs==10 && layout.refs==10 && other.refs==1);
    reader.reset();
    assert(ib.refs==1 && vb.refs==1 && layout.refs==1);
}

void Supplement_Limits() {
    using Overflow=mesh_inputs::Directory<Descriptor,2,3>;
    using Page=mesh_inputs::Supplement_Directory<Descriptor,2,3,Overflow>;
    Resource ib,vb,layout;
    int v[]={8,16,32},t[]={3,7,12};
    auto mesh=Input(ib,vb,v,t);
    unsigned allocation=0;
    {
        Page page;
        const auto* first=page.Intern(mesh,&layout,allocation);
        assert(first && page.Level_Count()==3 && page.Bytes()==sizeof(Page));
        auto bad=mesh;
        --bad.Vertex_Levels.Last;
        assert(!page.Intern(bad,&layout,allocation) && page.Bytes()==sizeof(Page));
        ++mesh.Format;
        const auto* second=page.Intern(mesh,&layout,allocation);
        assert(second && page.Level_Count()==6 && page.Size()==2);
        assert(page.Bytes()==sizeof(Page)+sizeof(Overflow));
        ++mesh.Format;
        mesh.Levels=1;
        const auto* third=page.Intern(mesh,&layout,allocation);
        assert(third && page.Intern(mesh,&layout,allocation)==third);
        ++mesh.Format;
        assert(!page.Intern(mesh,&layout,allocation) && !page.Find(mesh,&layout));
        assert(page.Size()==3 && page.Level_Count()==6 && !allocation);
        mesh.Levels=3;
        mesh.Format-=2;
        assert(page.Intern(mesh,&layout,allocation)==second);
        --mesh.Format;
        assert(page.Intern(mesh,&layout,allocation)==first && page.Size()==3);
        assert(ib.refs==4 && vb.refs==4 && layout.refs==4);
    }
    // A previous allocation failure suppresses another allocation attempt.
    // The original pins remain usable while new tasks fall back locally.
    {
        Page page;
        const auto* first=page.Intern(mesh,&layout,allocation);
        ++mesh.Format;
        allocation=1;
        assert(!page.Intern(mesh,&layout,allocation) && allocation==1 && page.Size()==1);
        --mesh.Format;
        assert(first && page.Bytes()==sizeof(Page) && page.Intern(mesh,&layout,allocation)==first);
    }
    assert(ib.refs==1 && vb.refs==1 && layout.refs==1);
}

void Directory_Limits() {
    Resource ib,vb,layout;
    int v[]={8,16,32},t[]={3,7,12};
    auto mesh=Input(ib,vb,v,t);
    mesh.Levels=1;
    {
        mesh_inputs::Directory<Descriptor,2,1> page{};
        const auto* first=page.Intern(mesh,&layout);
        ++mesh.Format;
        const auto* second=page.Intern(mesh,&layout);
        ++mesh.Format;
        assert(first && second && first!=second && !page.Intern(mesh,&layout));
        --mesh.Format;
        assert(page.Intern(mesh,&layout)==second && page.used==2 && !page.levels.used);
    }
    // One buffer produces a single probe cluster. Stop at the bounded search
    // depth even when the directory has unoccupied space elsewhere.
    {
        mesh_inputs::Directory<Descriptor,32,1> page{};
        for (int i=0;i<16;++i) {
            mesh.Format=i;
            assert(page.Intern(mesh,&layout));
        }
        mesh.Format=16;
        assert(!page.Intern(mesh,&layout) && page.used==16);
        mesh.Format=15;
        assert(page.Intern(mesh,&layout)==&page.entries[15]);
        assert(ib.refs==17 && vb.refs==17 && layout.refs==17);
    }
    assert(ib.refs==1 && vb.refs==1 && layout.refs==1);
}
}

int main() {
    Directory_Matching();
    Directory_Limits();
    Supplement_Lifetime();
    Supplement_Limits();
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
    std::puts("Geometry ownership, directory matching, invalid tables, capacity and pin release passed");
}
