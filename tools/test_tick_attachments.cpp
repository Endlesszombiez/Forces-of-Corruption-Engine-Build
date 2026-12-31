#include "game/render/tick_attachments.hpp"
#include <cassert>
#include <cstdio>
#include <limits>
#include <initializer_list>

using namespace engine::graphics;

namespace {
template<class T> struct Array { T *First,*Last,*End; };
template<class T,std::size_t N> Array<T> View(T (&a)[N]) { return {a,a+N,a+N}; }
struct Matrix { float Row[3][4]; };
constexpr Matrix identity{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
struct Bind {
    Array<unsigned short> Parents;
    Array<Matrix> Local,Inverse_Bind;
};
struct Pose {
    Bind* Constants;
    int Count;
    Array<unsigned char> Flags;
    Array<Matrix> Matrices[3];
    void* Animation=nullptr;
};
struct Mesh {
    void** Table;
    const void* Parent;
    unsigned char Flags[3]{};
    float Transform[12]{};
};
struct Binding { int Bone; Mesh* Object; };
struct Root {
    Pose* Skeleton;
    Array<Binding> Children;
    float Transform[12]{0,-1,0,30,1,0,0,40,0,0,1,50};
    unsigned char Flags[3]{};
    int Mode=0;
    void *Before_Render=nullptr,*ClipA=nullptr,*ClipB=nullptr;
};
struct Writer {
    struct Sample { const float* key; const void* parent; float rows[12]; };
    Sample values[8]{};
    unsigned count=0;
    void Child(const float* key,const void* parent,std::uint64_t root,int bone) noexcept {
        assert(root==42 && bone>=0);
        Attachment(key,parent,key);
    }
    void Attachment(const float* key,const void* parent,const float* rows) noexcept {
        assert(count<8);
        auto& s=values[count++];
        s.key=key;
        s.parent=parent;
        std::memcpy(s.rows,rows,sizeof s.rows);
    }
};
}

int main() {
    {
        struct Node { void** vtable; Node* Parent; unsigned char Flags[3]; };
        void* native[16]{}, *base[16]{}, *foreign[16]{};
        base[15]=base;
        Node tree[17]{};
        auto clean=[&]{ return tick_attachments::Clean_Pose_Chain(tree,base[15]); };
        tree[0].vtable=native;
        assert(!clean());
        tick_attachments::Register(tree);
        assert(clean());
        for (int i=1;i<17;++i) {
            tree[i].vtable=i%2 ? base : native;
            tree[i-1].Parent=&tree[i];
            assert(clean()==(i<16));
        }
        tree[15].Parent=nullptr;
        tree[14].Flags[0]=0x20;
        assert(!clean());
        tree[14].Flags[0]=0;
        tree[2].vtable=foreign;
        assert(!clean());
        tree[2].vtable=nullptr;
        assert(!clean());
        tree[2].vtable=native;
        tree[2].Parent=tree;
        assert(!clean());
        tree[2].Parent=nullptr;
        assert(clean());
        tree[0].vtable=base;
        assert(!clean());
        tick_attachments::hierarchy_table.store(nullptr);
    }
    void* table[1]{};
    collision_children::mesh_table.store(table);
    unsigned short parents[256]{};
    unsigned char flags[256]{};
    Matrix locals[256],pose[256]{};
    for (unsigned i=0;i<256;++i) {
        parents[i]=static_cast<unsigned short>(i ? i-1 : 0);
        locals[i]=identity;
        flags[i]=5;
    }
    locals[1].Row[0][3]=2;
    locals[2].Row[1][3]=3;
    parents[3]=0;
    Bind bind{View(parents),View(locals),View(locals)};
    Pose skeleton{&bind,256,View(flags),{View(pose),View(pose),View(pose)}};
    Mesh meshes[4]{};
    Binding bindings[]={{255,&meshes[0]},{2,&meshes[1]},{2,&meshes[2]},{0,&meshes[3]}};
    Root root{&skeleton,View(bindings)};
    for (auto& mesh:meshes) { mesh.Table=table; mesh.Parent=&root; }
    auto publish=[&] {
        Writer w;
        tick_attachments::Publish(root,w);
        return w;
    };
    const auto w=publish();
    assert(w.count==4);
    const float expected[12]{0,-1,0,27,1,0,0,42,0,0,1,50};
    for (unsigned i=0;i<4;++i) {
        assert(w.values[i].key==meshes[i].Transform && w.values[i].parent==&root);
        assert(!std::memcmp(w.values[i].rows,i==1 || i==2 ? expected : root.Transform,sizeof expected));
        for (float v:meshes[i].Transform) assert(v==0);
    }
    for (const auto& m:pose) for (const auto& row:m.Row) for (float v:row) assert(v==0);

    Root observed=root;
    for (auto& mesh:meshes) mesh.Parent=&observed;
    std::memcpy(&pose[0],root.Transform,48);
    pose[2]=identity;
    for (auto& b:bindings) std::memcpy(b.Object->Transform,&pose[b.Bone],48);
    auto observe=[&] {
        Writer output;
        tick_attachments::Observe(observed,42,output);
        return output.count;
    };
    assert(observe()==4);
    observed.Before_Render=&observed;
    assert(!observe());
    Writer approved,other;
    tick_attachments::Observe(observed,42,approved,&observed);
    tick_attachments::Observe(observed,42,other,&root);
    assert(approved.count==4 && !other.count);
    observed.Before_Render=nullptr;
    flags[1]=8; assert(observe()==2); flags[1]=5;
    observed.Flags[0]=0x20; assert(!observe()); observed.Flags[0]=0;
    observed.Mode=1; assert(!observe()); observed.ClipA=&observed; assert(observe()==4);
    observed.Mode=2; assert(!observe()); observed.Mode=0;
    pose[0].Row[0][0]+=1; assert(!observe()); pose[0].Row[0][0]-=1;
    meshes[2].Transform[3]=22; assert(observe()==3);
    pose[2].Row[0][3]=std::numeric_limits<float>::infinity();
    std::memcpy(meshes[2].Transform,&pose[2],48);
    assert(observe()==2);
    for (auto& mesh:meshes) mesh.Parent=&root;

    // Invalid ancestors only suppress their descendants. Bone 255 is on
    // an independent branch, and bone zero always uses the root directly.
    for (unsigned mask:{2u,8u,0x30u,0x80u}) {
        flags[1]=static_cast<unsigned char>(mask);
        assert(publish().count==2);
    }
    flags[1]=5;
    parents[1]=2; assert(publish().count==2);
    parents[1]=0;
    locals[1].Row[0][3]=std::numeric_limits<float>::infinity();
    assert(publish().count==2);
    locals[1].Row[0][3]=2;
    flags[0]=2; assert(!publish().count);
    flags[0]=5;
    skeleton.Count=257; assert(!publish().count);
    skeleton.Count=0; assert(!publish().count);
    skeleton.Count=256;
    skeleton.Animation=&root; assert(!publish().count);
    skeleton.Animation=nullptr;
    root.Flags[1]=2; assert(!publish().count);
    root.Flags[1]=0;
    root.Mode=1; assert(!publish().count);
    root.Mode=2; assert(!publish().count);
    root.Mode=0;
    root.Before_Render=&root; assert(!publish().count);
    root.Before_Render=nullptr;
    root.ClipA=&root; assert(!publish().count);
    root.ClipA=nullptr;
    skeleton.Constants=nullptr; assert(!publish().count);
    skeleton.Constants=&bind;
    bind.Local.Last--; assert(!publish().count);
    bind.Local=View(locals);
    skeleton.Matrices[1].End--; assert(!publish().count);
    skeleton.Matrices[1]=View(pose);
    skeleton.Flags.First=nullptr; assert(!publish().count);
    skeleton.Flags=View(flags);
    root.Children.Last=root.Children.First; assert(!publish().count);
    Binding oversized[tick_attachments::child_limit+1]{};
    oversized[0]=bindings[0];
    root.Children=View(oversized); assert(!publish().count);
    root.Children=View(bindings);

    meshes[0].Table=nullptr;
    meshes[1].Parent=nullptr;
    meshes[2].Flags[1]=2;
    meshes[3].Flags[1]=8;
    assert(!publish().count);
    meshes[0].Table=table;
    meshes[1].Parent=&root;
    meshes[2].Flags[1]=meshes[3].Flags[1]=0;
    bindings[0].Bone=-1;
    bindings[1].Bone=256;
    bindings[2].Object=nullptr;
    assert(publish().count==1);

    // Distinguish (x+y)+(z+t) from ((x+y)+z)+t with cancellation.
    bindings[3].Bone=1;
    root.Transform[0]=1;
    root.Transform[1]=0;
    root.Transform[2]=1;
    root.Transform[3]=-1.e10f;
    locals[1].Row[2][3]=1.e10f;
    const auto grouped=publish();
    assert(grouped.count==1 && grouped.values[0].rows[3]==2);
    root.Transform[3]=std::numeric_limits<float>::quiet_NaN();
    assert(!publish().count);
    collision_children::mesh_table.store(nullptr);
    std::puts("Verified static attachment snapshots, grouping, bounds and fallback");
}
