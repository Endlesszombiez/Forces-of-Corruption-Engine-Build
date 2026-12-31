// Standalone differential test against the production tree traversal.
#include "game/render/scene_lights.hpp"
#include "game/render/shadow_bounds.hpp"
#include "game/render/view_visibility.hpp"
#include "game/render/frustum_walk.hpp"
#include "game/render/frame_consumer.hpp"
#include <cassert>
#include <limits>
#include <random>
#include <thread>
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
void Requested_Views() {
    Tick_Packet t{};
    t.data.reset(new std::byte[t.capacity]);
    std::memset(t.data.get(),0xa5,4096);
    Cull_Query_Node nodes[5]{};
    Cull_Query_Entry entries[3]{};
    Cull_Query_Entry* slots[]{entries,entries+1,entries+2};
    // The root passes four inherited plane bits. Each side has a hidden
    // grandchild when viewed from the opposite side of the scene.
    nodes[0].Bounds[3]=60;
    nodes[0].Left=nodes+1;
    nodes[0].Right=nodes+3;
    for (unsigned i=0;i<2;++i) {
        const float x=i ? 40.f : -40.f;
        auto* parent=nodes+1+2*i;
        parent->Right=parent+1;
        parent->Bounds[0]=parent[1].Bounds[0]=entries[i].Bounds[0]=x;
        parent[1].Entries={slots+i,slots+i+1,slots+i+1};
    }
    auto a=Frustum(-40),b=Frustum(40);
    Tree tree{};
    assert(tree.Copy(t,nodes,2,&a));
    tree.Classify(true);
    assert(tree.marks[0].output==0x36 && tree.marks[4].state==0 && tree.accepted==1);
    std::vector<std::byte> before(t.data.get(),t.data.get()+t.used);
    const auto& frozen=tree;
    unsigned result[3]{0,77,99};
    Tree::Selection stats{};
    assert(frozen.Requested(&a,result,1,stats) && stats.count==1 && !result[0] && !stats.moved);
    assert(frozen.Requested(&b,result,1,stats) && stats.count==1 && result[0]==1 && stats.moved);
    assert(stats.updated && !stats.reused && !stats.branches && result[1]==77);
    assert(frozen.Requested(&a,result,1,stats) && stats.count==1 && !result[0]);
    assert(!std::memcmp(before.data(),t.data.get(),t.used));
    assert(!frozen.Requested(nullptr,result,1,stats) && !frozen.Requested(&a,nullptr,1,stats));
    assert(!frozen.Requested(&b,result,0,stats) && !stats.count && !result[0]);
    // A partial parent leaves two planes to test. Its left child
    // finishes the mask but reports partial, and the right child stays
    // outside. The fast span must stop exactly at that sibling.
    tree.Classify(false);
    assert(tree.marks[1].state==8 && tree.marks[1].output==0x3f && !tree.marks[2].state);
    assert(tree.accepted==1 && tree.visible[0]==1 && !tree.visible[1]);
    nodes[1].Bounds[3]=60;
    nodes[2].Bounds[0]=40;
    Cull_Query_Owner live{nullptr,nullptr,nodes};
    Cull_Query_Entry* selected[2]{};
    assert(tree.Select(live,&a,selected,stats) && stats.updated && !stats.count);
    b.Planes[5][0]=std::numeric_limits<float>::quiet_NaN();
    assert(!frozen.Requested(&b,result,2,stats));
    b.Planes[5][0]=std::numeric_limits<float>::infinity();
    assert(!frozen.Requested(&b,result,2,stats));
    tree.boxes[0].values[4]=-1;
    assert(!frozen.Requested(&a,result,2,stats));
    tree.boxes[0].values[4]=0;
    tree.nodes[0].bounds[0]=std::numeric_limits<float>::quiet_NaN();
    assert(!frozen.Requested(&a,result,2,stats));

    // Stable partial root and one certified rejection. Two accepted entries
    // exercise bounded writes and a second query after a rejected request.
    t.used=0;
    nodes[0]={};
    for (unsigned i=3;i<6;++i) nodes[0].Bounds[i]=180;
    entries[0].Bounds[0]=100;
    entries[1].Bounds[0]=0;
    nodes[0].Entries={slots,slots+3,slots+3};
    a=Frustum(0);
    b=Frustum(1);
    assert(tree.Copy(t,nodes,3,&a));
    tree.Classify(true);
    assert(!frozen.Requested(&b,result,1,stats) && !stats.count && result[1]==77 && result[2]==99);
    assert(frozen.Requested(&b,result,2,stats) && stats.count==2 && stats.branches && stats.reused);
    assert(result[0]==1 && result[1]==2 && result[2]==99);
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
        Cull_Query_Entry* directory[3*f.size]{};
        assert(tree.Copy(t,f.nodes,3*f.size,&view,directory));
        tree.Classify(true);
        // Compare ordinals against native pointer order before moving any
        // entries. The immutable walk cannot consult this owner-side directory.
        auto compare_request=[&](const Camera_Frustum& requested) {
            unsigned ordinals[3*f.size];
            Tree::Selection result{};
            assert(tree.Requested(&requested,ordinals,3*f.size,result));
            unsigned n=0;
            Visit_Frustum(*f.nodes,&requested,0,false,[&](auto* entry) {
                assert(n<result.count && ordinals[n]<tree.count && directory[ordinals[n]]==entry);
                ++n;
            });
            assert(n==result.count);
        };
        compare_request(view);
        auto moving=view;
        for (unsigned i=0;i<6;++i) for (unsigned j=0;j<4;++j) {
            const float lo=tree.range.low[i][j],hi=tree.range.high[i][j];
            moving.Planes[i][j]=lo+(hi-lo)*(float((step+7*i+17*j)%100)/100.f);
        }
        compare_request(moving);
        compare_request(Frustum(float(int(step%120)-60)));
        compare_request(view);
        Cull_Query_Entry* selected[3*f.size]{};
        assert(tree.Resolve(f.owner,&view,selected));
        std::vector<Cull_Query_Entry*> native;
        Visit_Frustum(*f.nodes,&view,0,false,[&](auto e){native.push_back(e);});
        assert(native.size()==tree.accepted);
        for (unsigned i=0;i<tree.accepted;++i) assert(selected[i]==native[i]);
        // A closed light shares immutable topology and box ordinals. Poison
        // all private results before each comparison, including skipped nodes.
        Tree light=tree;
        Tree::Mark scratch[f.size];
        unsigned visible[3*f.size],order[3*f.size];
        std::memset(scratch,0xa5,sizeof scratch);
        std::memset(visible,0xa5,sizeof visible);
        light.marks=scratch;
        light.visible=visible;
        light.order=order;
        light.Classify(false);
        assert(light.accepted==native.size() && !light.range.valid);
        assert(light.Resolve(f.owner,&view,selected));
        for (unsigned i=0;i<light.accepted;++i)
            assert(order[i]<light.count && directory[order[i]]==native[i] && selected[i]==native[i]);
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
        assert(light.Select(f.owner,&view,selected,stats) && stats.count==native.size());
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
void Submitted_Bounds() {
    using Sample=shadow_bounds::Collection;
    using shadow_bounds::Limits;
    int owner=0,other=0;
    Limits prefix;
    Sample collect(&owner);
    float center[]={8,0,-4},extent[]={2,1,1};
    float distant[]={100,100,100};
    Sample::Submit(&other,distant,extent);
    assert(!collect.Cut(prefix));
    {
        Sample nested(&other);
        Sample::Submit(&owner,distant,extent);
        Sample::Submit(&other,distant,extent);
        Limits inside;
        assert(nested.Cut(inside) && inside.high[0]==102);
    }
    Sample::Submit(&owner,center,extent);
    center[0]=100; // submission's borrowed input is no longer the same
    assert(collect.Cut(prefix) && prefix.low[0]==6 && prefix.high[0]==10);
    Sample::Submit(&owner,distant,extent);
    assert(!collect.Cut(prefix));
    {
        Sample closed(&owner);
        Limits batch;
        assert(!closed.Close(batch) && !closed.Cut(batch,true));
        Sample::Submit(&owner,center,extent);
        assert(closed.Cut(batch,true) && !closed.Cut(batch,true));
        Sample::Submit(&owner,distant,extent);
        assert(closed.Close(batch) && batch.low[0]==98 && batch.high[1]==101);
        assert(!closed.Close(batch));
    }
    {
        // Each half owns three faces. Dropping either half must fail.
        const float boxes[][6]={{-10,20,-30,1,2,3},{0,0,0,1,1,1},{40,-50,60,4,5,6},{2,2,2,1,1,1}};
        Sample closed(&owner);
        Limits batch,all;
        for (unsigned i=0;i<4;++i) {
            if (i==2) {
                assert(closed.Cut(batch,true));
                assert(std::memcmp(&batch,&all,sizeof all)==0);
            }
            Sample::Submit(&owner,boxes[i],boxes[i]+3);
            all.Add(boxes[i],boxes[i]+3);
        }
        const auto before=batch;
        assert(closed.Close(batch));
        for (unsigned i=0;i<3;++i) {
            assert(batch.low[i]==all.low[i] && batch.high[i]==all.high[i]);
            assert((all.low[i]==before.low[i])!=(all.high[i]==before.high[i]));
        }
    }
    {
        Sample cancelled(&owner);
        Limits batch;
        Sample::Submit(&owner,center,extent);
        assert(cancelled.Cut(batch,true) && !cancelled.Close(batch));
        Sample::Submit(&owner,distant,extent);
        assert(!cancelled.Close(batch));
    }
    Limits final_box=prefix;
    float late[]={6,12,-4};
    final_box.Add(late,extent);
    const auto missing=final_box.Missing(prefix);
    const auto same=prefix.Predict(missing);
    assert(!std::memcmp(&same,&final_box,sizeof same));
    Limits next;
    center[0]=7;
    next.Add(center,extent);
    const auto predicted=next.Predict(missing);
    float result[6];
    predicted.Write(result,result+3);
    assert(result[0]==6.5f && result[1]==6 && result[2]==-4);
    assert(result[3]==2.5f && result[4]==7 && result[5]==1);
    // A disappeared task must fail the final comparison. It cannot keep
    // contributing values after the next unmodified observation.
    assert(predicted.high[1]!=next.high[1]);
    const auto cleared=next.Predict(next.Missing(next));
    assert(!std::memcmp(&cleared,&next,sizeof next));
    std::mt19937 random(417);
    for (unsigned run=0;run<4096;++run) {
        Limits first,all,batch;
        Sample closed(&owner);
        for (unsigned n=0;n<16;++n) {
            float values[6];
            for (float& f:values) f=float(int(random()%20001)-10000)*.01f;
            all.Add(values,values+3);
            Sample::Submit(&owner,values,values+3);
            if (n==13) {
                first=all;
                assert(closed.Cut(batch,true));
            }
        }
        assert(closed.Close(batch) && !std::memcmp(&batch,&all,sizeof all));
        const auto repaired=first.Predict(all.Missing(first));
        assert(!std::memcmp(&all,&repaired,sizeof all));
    }
}
void Prefix_Ordering() {
    for (unsigned n:{7u,8u,16u,511u,512u,4096u}) for (unsigned cancel:{0u,1u,2u}) {
        Cull_Dispatch dispatch;
        auto entries=std::make_unique<Cull_Query_Entry[]>(n);
        auto** list=dispatch.Reserve(n);
        assert(list);
        for (unsigned i=0;i<n;++i) {
            list[i]=&entries[i];
            list[i]->Object=list[i];
        }
        dispatch.Seal(n);
        unsigned next=n,cuts=0;
        auto unlink=[&] {
            Cull_Dispatch::Unlink(entries.get());
            entries[0]={};
            entries[0].Object=entries.get();
        };
        const auto result=dispatch.Run_Split([&](void* object){
            assert(next);
            --next;
            assert(object==&entries[next]);
            if (cancel==1 && next==n-1) unlink();
            return next+10;
        },[&](unsigned left){
            assert(!cuts && !dispatch.Removed() && left==n/8 && left==next);
            ++cuts;
            if (cancel==2) unlink();
        });
        const bool removed=cancel==1 || (n>=8 && cancel==2);
        assert(cuts==unsigned(n>=8 && cancel!=1));
        assert(dispatch.Removed()==removed && next==unsigned(removed) && result==10+next);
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
    {
        // A paid step may skip publication during teardown or a pause.
        ticks.sky.geometry=std::make_shared<mesh_inputs::Sky_Page>();
        std::weak_ptr<const void> page=ticks.sky.geometry;
        ticks.Advance();
        assert(!ticks.sky.geometry && !page.expired());
        ticks.Drop_Priors();
        assert(page.expired());
    }
    Requested_Views();
    Full_Trees();
    Reentrancy();
    Submitted_Bounds();
    Prefix_Ordering();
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
    worker.Submit(source.Commands());
    worker.Join_Frame();
    auto& result=*static_cast<const Snapshot*>(source.visibility);
    assert(result.trees[0].accepted==n && !result.trees[1].accepted);
    unsigned ordinals[n];
    Tree::Selection requested{};
    assert(result.trees[0].Requested(&a,ordinals,n,requested) && requested.count==n);
    assert(result.trees[0].Requested(&b,ordinals,n,requested) && !requested.count);
    assert(result.trees[1].Requested(&a,ordinals,0,requested) && !requested.count);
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
        Observed_Order observed[2];
        observed[0].Read(f->owner,list,n);
        observed[1].Read(dynamic,nullptr,0);
        assert(Snapshot::Publish(translated,&f->owner,n,&dynamic,0,camera,f.get(),4,9,2,observed));
        observed[0].entries.reset();
        assert(previous.Matches(translated,f.get(),4,9,2));
        assert(!previous.Matches(translated,f.get(),4,10,2));
        assert(!previous.Matches(source,f.get(),4,9,2));
        target.view_source=&translated;
        worker.Submit(translated.Commands());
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
        const auto& tree=packet.trees[0];
        assert(packet.observed[0].Same(tree.order,n));
        assert(packet.observed[1].Same(nullptr,0));
        Cull_Query_Entry* invalid[2]{};
        unsigned repeated[]={0,0};
        assert(!previous.local[0].Bind(tree,f->owner,invalid,repeated,2));
        unsigned swapped[]={1,0};
        assert(!previous.local[0].Bind(tree,f->owner,invalid,swapped,2));
        assert(!packet.observed[0].Same(swapped,2));
        auto moved=[&](float x,unsigned expected) {
            const auto shifted=Frustum(x);
            Cull_Dispatch first;
            Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
            if (!scope.Bind(f.get(),&target,&shifted,f->owner,first)) return false;
            unsigned left=expected;
            first.Run([&](void* p){assert(left && p==list[--left]);return 1;});
            assert(!left);
            return true;
        };
        auto request=camera;
        const auto shifted=Frustum(4);
        std::memcpy(request.Frustum,&shifted,sizeof shifted);
        assert(requests.Start(translated,target,request));
        const auto deadline=GetTickCount64()+5000;
        while (!requests.lease->Poll() && GetTickCount64()<deadline) Sleep(1);
        const auto* prepared=requests.Poll();
        assert(prepared && !prepared->snapshot && prepared->thread!=GetCurrentThreadId());
        assert(prepared->Match(translated,target,0,&shifted)->stats.count==n);
        assert(prepared->Match(translated,target,1,&b)->stats.count==0);
        assert(!prepared->Match(translated,target,0,&a));
        ++target.generation;
        assert(!prepared->Match(translated,target,0,&shifted));
        --target.generation;
        ++target.serial;
        assert(!prepared->Match(translated,target,0,&shifted));
        --target.serial;
        previous.requested.reset();
        assert(moved(4,n) && !previous.requested);
        assert(moved(100,0) && previous.requested);
        packet.execution_controls^=0x2000;
        assert(!check());
        packet.execution_controls^=0x2000;
        ++Cull_Mutation;
        assert(!moved(4,n));
        Source_Order stale;
        stale.Seal(translated,tree,previous.local[0],observed[0]);
        assert(!stale.known);
        previous.local[0].entries[0]=nullptr;
        assert(check());
        ++f->entries[0].Bounds[0];
        assert(!check());
        --f->entries[0].Bounds[0];
        target.view_source=nullptr;
        // Deliberately delay a reader until after Clear and overwrite the
        // whole replacement arena. Only the numeric input should survive.
        auto delayed=std::make_unique<View_Request>();
        delayed->snapshot=std::static_pointer_cast<const Snapshot>(translated.Pin_Visibility());
        std::weak_ptr<const Snapshot> token=delayed->snapshot;
        delayed->camera=request;
        requests.Reset();
        assert(!requests.lease);
        translated.Clear();
        auto* replacement=translated.Optional<std::byte>(1024*1024);
        assert(replacement && !token.expired() && !translated.Pin_Visibility());
        std::memset(replacement,0xee,1024*1024);
        delayed->Prepare();
        delayed->snapshot.reset();
        assert(token.expired() && delayed->lists[0].valid && delayed->lists[0].stats.count==n);
        for (unsigned i=0;i<n;++i) assert(delayed->lists[0].order[i]==i);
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
    {
        // A shadow reader must survive publication of the next tick even
        // when the original queue slot is reused and the directory expires.
        const auto* paid=ticks.lease->Poll();
        std::weak_ptr<std::byte[]> token=paid->data;
        Tick_Shadow delayed;
        assert(!delayed.Pin(*paid,0) && delayed.Pin(*paid,ticks.sequence));
        assert(publish_tick(n));
        const auto deadline=GetTickCount64()+3000;
        while (!ticks.lease->Poll() && GetTickCount64()<deadline) Sleep(1);
        assert(ticks.lease->Poll() && !token.expired() && paid==ticks.lease->Poll());
        assert(paid->data.get()!=delayed.storage.get());
        std::thread consumer([&] { delayed.Prepare(camera); });
        consumer.join();
        assert(delayed.trees[0].accepted==n && !delayed.trees[1].accepted);
        delayed.storage.reset();
        assert(token.expired());

        auto job=std::make_unique<Shadow_Request>();
        assert(job->tick.Pin(*paid,ticks.sequence));
        job->fit.fits=true;
        job->view.serial=target.serial;
        job->view.frame=target.frame;
        job->view.generation=target.generation;
        std::thread classify([&] {
            job->view.thread=GetCurrentThreadId();
            job->view.controls=_mm_getcsr();
            job->tick.Prepare(camera);
            job->view.end=frames::Stamp();
        });
        classify.join();
        auto bind_shadow=[&](const Camera_Frustum& planes) {
            Collection scope(f.get(),&target,&f->owner,&dynamic,&target,4,9,2);
            Cull_Dispatch first,second;
            scope.sun=job.get();
            if (!scope.Bind(f.get(),&target,&planes,f->owner,first)) return false;
            unsigned left=n;
            first.Run([&](void* p){assert(left && p==list[--left]);return 1;});
            assert(!left);
            // The second tree is empty. After mutation there is no
            // reusable branch and the owner must take its normal fallback.
            assert(scope.Bind(f.get(),&target,&b,dynamic,second)==(ticks.mutation==Cull_Mutation));
            return true;
        };
        assert(bind_shadow(a) && !bind_shadow(b) && !bind_shadow(Frustum(40)));
        assert(job->tick.Pin(*paid,ticks.sequence));
        std::thread closed([&] {
            job->view.thread=GetCurrentThreadId();
            job->tick.Prepare(camera,false);
            job->view.end=frames::Stamp();
        });
        closed.join();
        assert(bind_shadow(a) && !bind_shadow(Frustum(.01f)));
        assert(job->tick.trees[0].nodes==paid->trees[0].nodes &&
               job->tick.trees[0].marks!=paid->trees[0].marks &&
               job->tick.trees[0].visible!=paid->trees[0].visible &&
               job->tick.trees[0].order!=paid->trees[0].order);
        {
            // Leave more clearance than the envelope width. Only the exact
            // mode may reject this shift, and reused scratch must recover it.
            auto roomy=a;
            for (auto& plane:roomy.Planes) plane[3]+=100;
            auto shifted=roomy;
            shifted.Planes[0][3]+=1;
            auto wide=camera;
            std::memcpy(wide.Frustum,&roomy,sizeof roomy);
            for (bool moving:{true,false,true}) {
                assert(job->tick.Pin(*paid,ticks.sequence));
                job->tick.Prepare(wide,moving);
                assert(bind_shadow(roomy) && bind_shadow(shifted)==moving);
            }
        }
        assert(job->tick.Pin(*paid,ticks.sequence));
        job->tick.Prepare(camera);
        ticks.verify=false;
        assert(!bind_shadow(Frustum(.01f)));
        ticks.verify=true;
        ++job->tick.sequence;
        assert(!bind_shadow(a));
        --job->tick.sequence;
        ++job->view.generation;
        assert(!bind_shadow(a));
        --job->view.generation;
        ++Cull_Mutation;
        assert(bind_shadow(a));
        ticks.mutation=Cull_Mutation;
        job->tick.storage.reset();
        assert(!bind_shadow(a));
    }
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
        assert(ticks.Matches_Drain(target,10) && !ticks.Matches_Drain(target,11));
        engine::graphics::scene_lights::Layer light;
        light.scene=reinterpret_cast<std::uintptr_t>(f.get());
        light.birth=2;
        light.revision=9;
        auto verified=[&] {
            return light.After_Drain(f.get(),2,10,4,target.frame,ticks,target);
        };
        assert(verified());
        assert(!light.After_Drain(f.get(),2,11,4,target.frame,ticks,target));
        assert(!light.After_Drain(f.get(),2,10,5,target.frame,ticks,target));
        ++light.birth;
        assert(!verified());
        --light.birth;
        ++light.revision;
        assert(!verified());
        --light.revision;
        ++target.frame;
        assert(!ticks.Matches_Drain(target,10) && !verified());
        --target.frame;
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
            assert(!ticks.Matches_Drain(target,10) && !scope.Rebound(target,ticks.sequence));
            assert(!verified());
            Cull_Dispatch second;
            assert(!scope.Bind(f.get(),&target,&a,dynamic,second));
            assert(!scope.Rebound(target,ticks.sequence));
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
    {
        // With two populated trees, both live walks must succeed after
        // removing an entry. A replacement tick invalidates the receipt.
        assert(ticks.Publish(f.get(),4,target.frame,f->owner,n,f->owner,n,camera,9,2));
        const auto deadline=GetTickCount64()+3000;
        while (!ticks.lease->Poll() && GetTickCount64()<deadline) Sleep(1);
        assert(ticks.lease->Poll() && ticks.After_Drain(f.get(),4,2,ticks.sequence,9,10,1,source));
        auto& entries=f->nodes[0].Entries;
        --entries.Last;
        Collection scope(f.get(),&target,&f->owner,&f->owner,&target,4,10,2);
        Cull_Dispatch first,second;
        assert(scope.Bind(f.get(),&target,&a,f->owner,first));
        assert(!scope.Rebound(target,ticks.sequence));
        assert(scope.Bind(f.get(),&target,&b,f->owner,second));
        const auto sequence=ticks.sequence;
        assert(scope.Rebound(target,sequence) && !scope.Rebound(target,sequence-1) &&
               !scope.Rebound(source,sequence));
        ticks.Invalidate();
        assert(!scope.Rebound(target,sequence));
        ++entries.Last;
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
