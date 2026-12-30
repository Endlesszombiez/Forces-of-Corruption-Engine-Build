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
    Tick_Packet t{};
    t.data.reset(new std::byte[t.capacity]);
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
        if (step%3) {
            for (auto& plane:view.Planes) {
                for (unsigned i=0;i<3;++i) plane[i]=float(int(random()%2001)-1000)/1000.f;
                plane[3]=float(int(random()%2001)-1000);
            }
            for (auto& n:f.nodes) for (auto& x:n.Bounds) x*=25;
            for (auto& e:f.entries) for (auto& x:e.Bounds) x*=25;
        }
        std::memset(t.data.get(),0xa5,24000);
        Tree tree{};
        assert(tree.Copy(t,f.nodes,3*f.size,&view));
        tree.Classify(true);
        Cull_Query_Entry* selected[3*f.size]{};
        assert(tree.Resolve(f.owner,&view,selected));
        std::vector<Cull_Query_Entry*> native;
        Visit_Frustum(*f.nodes,&view,0,false,[&](auto e){native.push_back(e);});
        assert(native.size()==tree.accepted);
        for (unsigned i=0;i<tree.accepted;++i) assert(selected[i]==native[i]);
        // Change parent masks, turn an outside subtree into a partial
        // one, and independently change individual entry classifications.
        for (unsigned k=0;k<7;++k) {
            set(f.nodes[random()%f.size].Bounds);
            set(f.entries[random()%(3*f.size)].Bounds);
        }
        if (step%2) set(f.nodes[0].Bounds);
        Tree::Selection stats{};
        assert(tree.Select(f.owner,&view,selected,stats));
        native.clear();
        Visit_Frustum(*f.nodes,&view,0,false,[&](auto e){native.push_back(e);});
        assert(native.size()==stats.count);
        for (unsigned i=0;i<stats.count;++i) assert(selected[i]==native[i]);
        // A relocation within the same live tree changes local counts.
        auto* last=f.nodes[3].Entries.Last;
        --f.nodes[3].Entries.Last;
        auto shifted=view;
        for (unsigned i=0;i<6;++i) for (unsigned j=0;j<4;++j) {
            const auto a=tree.range.low[i][j],b=tree.range.high[i][j];
            const auto x=a+(b-a)*(float(random()%1001)/1000.f);
            shifted.Planes[i][j]=(std::clamp)(x,a,b);
        }
        assert(tree.Select(f.owner,&shifted,selected,stats) && stats.moved);
        native.clear();
        Visit_Frustum(*f.nodes,&shifted,0,false,[&](auto e){native.push_back(e);});
        assert(native.size()==stats.count);
        for (unsigned i=0;i<stats.count;++i) assert(selected[i]==native[i]);
        f.nodes[3].Entries.Last=last;
        shifted.Planes[0][0]=std::numeric_limits<float>::quiet_NaN();
        assert(!tree.Select(f.owner,&shifted,selected,stats));
        ++f.entries[3*f.size-1].Bounds[0];
        assert(!tree.Resolve(f.owner,&view,selected)); // includes rejected nodes
        --f.entries[3*f.size-1].Bounds[0];
        view.Planes[5][3]+=40;
        assert(!tree.Resolve(f.owner,&view,selected));
        assert(!tree.Select(f.owner,&view,selected,stats));
        view.Planes[5][3]-=40;
        std::swap(f.nodes[0].Left,f.nodes[0].Right);
        assert(!tree.Resolve(f.owner,&view,selected));
        std::swap(f.nodes[0].Left,f.nodes[0].Right);
        t.used=0;
    }
}
void Reentrancy() {
    Cull_Query_Entry entries[4]{};
    for (auto& entry:entries) entry.Object=&entry;
    {
        Cull_Dispatch fallback;
        assert(!fallback.Collect(entries,[&](auto emit){
            for (unsigned i=0;i<=Cull_Dispatch::limit;++i) emit(entries);
        }));
        assert(!Cull_Dispatch::Active());
        entries[0].System=entries;
        assert(fallback.Collect(entries,[&](auto emit){emit(entries);}));
        Cull_Dispatch::Unlink(entries+1);
        assert(!fallback.Removed());
        Cull_Dispatch::Unlink(entries);
        assert(fallback.Removed() && !fallback.Run([](void*) {assert(false);return 42;}));
    }
    assert(!Cull_Dispatch::Active());
    Cull_Dispatch outer;
    assert(!outer.Reserve(Cull_Dispatch::limit+1));
    auto** selected=outer.Reserve(4);
    for (unsigned i=0;i<4;++i) selected[i]=entries+i;
    outer.Seal(4);
    unsigned seen=0;
    auto result=outer.Run([&](void* item)->std::uintptr_t {
        const auto i=static_cast<Cull_Query_Entry*>(item)-entries;
        seen=10*seen+unsigned(i+1);
        if (i==3) {
            for (auto& e:entries) e.Query_Next=&e;
            Cull_Dispatch nested;
            auto** list=nested.Reserve(2);
            assert(list && list!=selected);
            list[0]=entries+2;
            list[1]=entries+3;
            nested.Seal(2);
            assert(nested.Run([&](void* p){
                assert(p==entries+3);
                Cull_Dispatch::Unlink(entries+2);
                entries[2]={};
                entries[2].Object=entries+2;
                return 11;
            })==11);
            assert(nested.Removed());
        }
        if (i==1) {
            try {
                Cull_Dispatch nested;
                nested.Reserve(1)[0]=entries;
                nested.Seal(1);
                nested.Run([](void*)->int{throw 42;});
                assert(false);
            } catch(int code) {assert(code==42);}
            Cull_Dispatch::Unlink(entries);
        }
        return i;
    });
    assert(result==1 && seen==42 && outer.Removed());
}
void Full_Trees() {
    constexpr unsigned n=Tree::limit;
    auto nodes=std::make_unique<Cull_Query_Node[]>(n);
    auto entries=std::make_unique<Cull_Query_Entry[]>(n);
    auto values=std::make_unique<Cull_Query_Entry*[]>(n);
    auto directories=std::make_unique<Directory[]>(2);
    for (unsigned i=0;i<n;++i) {
        auto& p=nodes[i];
        auto** slot=values.get()+i;
        *slot=entries.get()+i;
        entries[i].Object=*slot;
        p.Entries={slot,slot+1,slot+1};
        if (2*i+1<n) p.Left=&nodes[2*i+1];
        if (2*i+2<n) p.Right=&nodes[2*i+2];
    }
    Cull_Query_Owner owner{nullptr,nullptr,nodes.get()};
    Camera_Geometry camera{};
    auto planes=Frustum(0);
    std::memcpy(camera.Frustum,&planes,sizeof planes);
    std::memcpy(camera.FullFrustum,&planes,sizeof planes);
    Tick_Packet packet{};
    assert(!packet.Open(owner,n+1,owner,n,camera,directories.get()));
    assert(!packet.Open(owner,n,owner,n+1,camera,directories.get()));
    assert(packet.Open(owner,n,owner,n,camera,directories.get()));
    assert(packet.used==packet.capacity && !packet.Optional<unsigned>(1));
    packet.Prepare();
    for (unsigned i=0;i<2;++i) {
        auto& tree=packet.trees[i];
        assert(tree.accepted==n);
        Cull_Dispatch callbacks;
        auto** selected=callbacks.Reserve(n);
        assert(selected && directories[i].Resolve(tree,owner,selected));
        callbacks.Seal(n);
        std::vector<bool> seen(n);
        unsigned count=0;
        callbacks.Run([&](void* object) {
            auto index=static_cast<Cull_Query_Entry*>(object)-entries.get();
            assert(unsigned(index)<n && !seen[index]);
            seen[index]=true;
            return ++count;
        });
        assert(count==n);
    }
}
int main() {
    Full_Trees();
    Reentrancy();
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
    for (auto& entry:f->entries) entry.Object=&entry;
    Cull_Query_Entry* list[n]{};
    auto bind=[&]{
        Cull_Dispatch first,second;
        Collection scope(f.get(),&target,&f->owner,&dynamic,&target);
        assert(!scope.Bind(f.get(),&source,&a,f->owner,first));
        if (!scope.Bind(f.get(),&target,&a,f->owner,first)) return false;
        assert(result.trees[0].Resolve(f->owner,&a,list));
        unsigned remaining=n;
        {
            Suspend suspended;
            assert(!current);
            first.Run([&](void* p){assert(remaining && p==list[--remaining]);return 1;});
        }
        assert(!remaining && current==&scope);
        assert(scope.Bind(f.get(),&target,&b,dynamic,second));
        assert(!scope.Bind(f.get(),&target,&b,dynamic,second));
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
    for (const auto& item:f->entries) assert(!item.Query_Next);
    assert(!f->owner.Results);
    {
        Tape translated;
        assert(translated.Init(4096));
        translated.serial=122;
        translated.controls=_mm_getcsr();
        translated.Start_World(.25f);
        assert(translated.Push("Test",[](IDirect3DDevice9*){return S_OK;}));
        translated.Close_World();
        assert(Snapshot::Publish(translated,&f->owner,n,&dynamic,0,camera,f.get(),4,9,2));
        assert(previous.Matches(translated,f.get(),4,9,2));
        assert(!previous.Matches(translated,f.get(),4,10,2));
        assert(!previous.Matches(source,f.get(),4,9,2));
        target.view_source=&translated;
        worker.Submit(translated);
        worker.Join_Frame();
        auto check=[&]{
            Cull_Dispatch first,second;
            Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
            if (!scope.Bind(f.get(),&target,&a,f->owner,first)) return false;
            unsigned left=n;
            first.Run([&](void* p){assert(left && p==list[--left]);return 1;});
            assert(!left && scope.Bind(f.get(),&target,&b,dynamic,second));
            return true;
        };
        ticks.verify=true;
        assert(check());
        auto& packet=*const_cast<Snapshot*>(static_cast<const Snapshot*>(translated.visibility));
        packet.execution_controls^=0x2000;
        assert(!check());
        packet.execution_controls^=0x2000;
        ++Cull_Mutation;
        previous.local[0].entries[0]=nullptr;
        assert(check());
        ++f->entries[0].Bounds[0];
        assert(!check());
        --f->entries[0].Bounds[0];
        target.view_source=nullptr;
        translated.Clear();
    }
    target.view_open=false;
    target.view_source=nullptr;
    target.offer=true;
    ticks.verify=true;
    auto publish_tick=[&](unsigned count) {
        return ticks.Publish(f.get(),4,target.frame,f->owner,count,dynamic,0,camera,9,2);
    };
    assert(publish_tick(n));
    const auto until=GetTickCount64()+2000;
    while (!ticks.lease->Poll() && GetTickCount64()<until) Sleep(1);
    assert(ticks.lease->Poll());
    target.offer=false;
    target.source=&source;
    {
        Collection blocked(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
        assert(!current);
    }
    target.source=nullptr;
    // Only a proven drain can bridge membership revisions. Keep the
    // original paid ordinals, poison the former directory and remove a
    // middle entry. The callback list must contain only live objects.
    {
        auto retired=[&](unsigned long long seq,unsigned long long revision,unsigned removed) {
            return ticks.After_Drain(f.get(),4,2,seq,9,revision,removed,source);
        };
        assert(!retired(ticks.sequence-1,10,1));
        assert(!retired(ticks.sequence,9,0));
        assert(!retired(ticks.sequence,11,1));
        assert(!ticks.After_Drain(f.get(),4,3,ticks.sequence,9,10,1,source));
        assert(!ticks.After_Drain(f.get(),5,2,ticks.sequence,9,10,1,source));
        assert(retired(ticks.sequence,10,1));
        auto misses=[&](unsigned revision) {
            Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,revision,2);
            assert(!current);
        };
        misses(11);
        ++target.serial;
        misses(10);
        --target.serial;
        ++target.generation;
        misses(10);
        --target.generation;
        target.offer=true;
        misses(10);
        target.offer=false;
        auto& entries=f->nodes[0].Entries;
        auto* removed=entries.First[1];
        entries.First[1]=entries.First[2];
        --entries.Last;
        auto* directory=ticks.local[0].entries[0];
        ticks.local[0].entries[0]=nullptr;
        ticks.verify=false;
        {
            Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,10,2);
            Cull_Dispatch live;
            assert(current && scope.after_drain && scope.Bind(f.get(),&target,&a,f->owner,live));
            unsigned seen=0;
            live.Run([&](void* p){assert(p && p!=removed);++seen;return 1;});
            assert(seen==n-1);
        }
        misses(10);
        ticks.verify=true;
        ticks.local[0].entries[0]=directory;
        entries.First[1]=removed;
        ++entries.Last;
    }
    for (auto key:{3,4,5}) {
        Collection scope(f.get(),&target,&f->owner,&dynamic,&target,key,9,2);
        assert(bool(current)==(key==4));
    }
    for (unsigned i=0;i<2;++i) {
        Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,9+i,3-i);
        assert(!current);
    }
    {
        Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
        Cull_Dispatch first,second;
        assert(current && scope.Bind(f.get(),&target,&a,f->owner,first));
        unsigned left=n;
        first.Run([&](void* p){assert(left && p==list[--left]);return 1;});
        assert(!left);
        ++Cull_Mutation;
        // A changed tree must ignore even a poisoned former ACT directory.
        ticks.local[0].entries[0]=nullptr;
        {
            Collection changed(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
            Cull_Dispatch dispatch;
            assert(changed.Bind(f.get(),&target,&a,f->owner,dispatch));
            dispatch.Run([&](void* p){assert(p);++left;return 1;});
            assert(left==n);
        }
        assert(!target.offer && !target.world.before && !target.count && !target.view_source);
        ticks.Reset();
        assert(!scope.Bind(f.get(),&target,&b,dynamic,second));
    }
    assert(!publish_tick(n-1) && !ticks.lease);
    assert(ticks.Owns(f.get(),4,target.frame,2));
    assert(!ticks.Matches(f.get(),4,target.frame));
    assert(!ticks.Owns(f.get(),4,target.frame+1,2));
    assert(!ticks.Owns(f.get(),5,target.frame,2));
    assert(!ticks.Owns(f.get(),4,target.frame,3));
    assert(!ticks.Owns(&target,4,target.frame,2));
    {
        Collection no_job(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
        assert(!current);
    }
    ticks.Invalidate();
    assert(!ticks.Owns(f.get(),4,target.frame,2));
    assert(publish_tick(n));
    ticks.Invalidate();
    f.reset();
    ticks.Reset();
    frames::capturing=nullptr;
    target.Clear();
    source.Clear();
    assert(!source.visibility && !source.optional_used);
    std::puts("4096 visibility comparisons, source destruction, binding and rollback passed");
}
