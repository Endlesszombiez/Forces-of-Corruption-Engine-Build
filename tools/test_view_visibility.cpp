// Standalone differential test against the production tree traversal.
#include "game/render/view_visibility.hpp"
#include "game/render/frustum_walk.hpp"
#include "game/render/frame_consumer.hpp"
#include <cassert>
#include <random>
#include <vector>
namespace engine::graphics {
void Prefetch_Spatial_NTA(const void*) noexcept {}
std::uint32_t Classify_Frustum_Box(const void* f,const void* b,std::uint32_t* m) noexcept {
    return Test_Frustum_Box(f,b,m);
}
}
using namespace engine::graphics;
using namespace engine::graphics::visibility;
using frames::Tape;
struct Fixture {
    static constexpr unsigned size=63;
    Cull_Query_Node nodes[size]{};
    Cull_Query_Entry entries[size*3]{};
    Cull_Query_Entry* values[size*3]{};
    Cull_Query_Owner owner{nullptr,nullptr,nodes};
    Fixture() {
        for (unsigned i=0;i<size;++i) {
            auto& p=nodes[i];
            if (2*i+2<size) {
                p.Left=nodes+2*i+1;
                p.Right=nodes+2*i+2;
            }
            p.Entries={values+i*3,values+i*3+3,values+i*3+3};
            for (unsigned k=i*3;k<i*3+3;++k) values[k]=entries+k;
        }
    }
};
Camera_Frustum Frustum(float x) {
    Camera_Frustum f{};
    for (int i=0;i<6;++i) {
        f.Planes[i][i%3]=i<3 ? 1.f : -1.f;
        f.Planes[i][3]=15+f.Planes[i][0]*x;
    }
    return f;
}
void Compare() {
    std::mt19937 random(654);
    Fixture f;
    Tape t;
    for (unsigned step=0;step<4096;++step) {
        auto set=[&](float* b) {
            for (unsigned i=0;i<3;++i) {
                b[i]=float(int(random()%70)-35);
                b[i+3]=float(random()%40);
            }
        };
        for (auto& n:f.nodes) set(n.Bounds);
        for (auto& e:f.entries) set(e.Bounds);
        auto view=Frustum(float(step%20));
        Tree tree{};
        assert(tree.Copy(t,f.nodes,3*f.size,&view));
        tree.Classify();
        Cull_Query_Entry* selected[3*f.size]{};
        assert(tree.Resolve(f.owner,&view,selected));
        std::vector<Cull_Query_Entry*> native;
        Visit_Frustum(*f.nodes,&view,0,false,[&](auto e){native.push_back(e);});
        assert(native.size()==tree.accepted);
        for (unsigned i=0;i<tree.accepted;++i) assert(selected[i]==native[i]);
        ++f.entries[3*f.size-1].Bounds[0];
        assert(!tree.Resolve(f.owner,&view,selected)); // includes rejected nodes
        --f.entries[3*f.size-1].Bounds[0];
        ++view.Planes[5][3];
        assert(!tree.Resolve(f.owner,&view,selected));
        --view.Planes[5][3];
        std::swap(f.nodes[0].Left,f.nodes[0].Right);
        assert(!tree.Resolve(f.owner,&view,selected));
        std::swap(f.nodes[0].Left,f.nodes[0].Right);
        t.Clear();
    }
}
int main() {
    Compare();
    auto f=std::make_unique<Fixture>();
    Cull_Query_Node empty{};
    Cull_Query_Owner dynamic{nullptr,nullptr,&empty};
    Camera_Geometry camera{};
    const auto a=Frustum(0),b=Frustum(30);
    std::memcpy(camera.Frustum,&a,sizeof a);
    std::memcpy(camera.FullFrustum,&b,sizeof b);
    Tape source,target;
    assert(source.Init(4096));
    source.serial=122;
    target.serial=123;
    source.controls=_mm_getcsr();
    source.Start_World(.25f);
    assert(source.Push("Test",[](IDirect3DDevice9*){return S_OK;}));
    source.Close_World();
    constexpr unsigned n=3*Fixture::size;
    auto publish=[&](unsigned count) {
        return Snapshot::Publish(source,&f->owner,count,&dynamic,0,camera);
    };
    assert(!publish(n+1) && !source.optional_used && source.count==1);
    assert(!publish(Tree::limit+1) && !source.optional_used);
    source.optional_used=1024*1024-64;
    assert(!publish(n) && source.optional_used==1024*1024-64);
    source.optional_used=0;
    assert(publish(n) && source.count==2);
    f.reset(); // destroy every input before the consumer gets control
    frames::Consumer worker;
    assert(worker.Start());
    worker.Submit(source);
    worker.Join_Frame();
    auto& result=*static_cast<const Snapshot*>(source.visibility);
    assert(result.trees[0].accepted==n && !result.trees[1].accepted);
    assert(result.start>=source.result.start && result.end<=source.result.end);
    f=std::make_unique<Fixture>();
    target.view_source=&source;
    target.view_open=true;
    frames::capturing=&target;
    auto bind=[&]{
        Collection scope(f.get(),&target,&f->owner,&dynamic,&target);
        assert(!scope.Bind(f.get(),&source,&a,f->owner));
        if (!scope.Bind(f.get(),&target,&a,f->owner)) return false;
        assert(scope.Bind(f.get(),&target,&b,dynamic));
        assert(!scope.Bind(f.get(),&target,&b,dynamic));
        return true;
    };
    ++target.generation;
    assert(!bind() && !f->owner.Results);
    --target.generation;
    ++f->entries[n-1].Bounds[0];
    assert(!bind() && !f->owner.Results);
    for (const auto& item:f->entries) assert(!item.Query_Next);
    --f->entries[n-1].Bounds[0];
    assert(bind());
    auto* head=f->owner.Results;
    Cull_Query_Entry* list[n]{};
    assert(result.trees[0].Resolve(f->owner,&a,list));
    for (unsigned i=n;i;--i) { assert(head==list[i-1]); head=head->Query_Next; }
    assert(!head);
    frames::capturing=nullptr;
    target.Clear();
    source.Clear();
    assert(!source.visibility && !source.optional_used);
    std::puts("4096 visibility comparisons, source destruction, binding and rollback passed");
}
