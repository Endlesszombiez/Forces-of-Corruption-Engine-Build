// Standalone Win64. Compile with memory.cpp and REIMPL_ALLOCATION_FAULT_TESTING.
#include "game/render/mesh_links.hpp"
#include <cstdlib>
#include <cstdio>
using namespace engine::graphics;
using mesh_batch::Arena;
#define CHECK(x) do { if (!(x)) {std::fprintf(stderr,"bucket line %d\n",__LINE__);std::abort();} } while(0)

void Test() {
    auto owner=std::make_unique<Render_Task_Context>();
    auto ix=std::make_shared<mesh_batch::Index>();
    int order[]={0,4,1,4,2};
    CHECK(!ix->Find_Order(order,5,5));
    CHECK(!ix->Capture_Order(order,5,4));
    CHECK(!ix->Capture_Order(nullptr,5,5));
    CHECK(ix->Capture_Order(order,5,5));
    const auto* stored=ix->Find_Order(order,5,5);
    CHECK(stored && stored!=order && !std::memcmp(stored,order,sizeof order));
    order[1]=1;
    CHECK(!ix->Find_Order(order,5,5) && stored[1]==4);
    CHECK(ix->Capture_Order(order,5,5));
    CHECK(ix->Find_Order(order,5,5)!=stored);
    order[1]=4;
    CHECK(ix->Capture_Order(order,5,5) && ix->Find_Order(order,5,5)==stored);
    CHECK(!ix->Find_Order(order,4,5) && !ix->Find_Order(order,5,4));
    float matrix[12]{};
    auto* part=ix->Reserve(matrix,1,{0,1,0});
    CHECK(part);
    ix->Set(*part,{1,1},3);
    auto& list=owner->Lists[3];
    auto& head=list.Sentinel;
    head.Next=head.Prev=&head;
    mesh_batch::Free_Links pool;
    int native=1,other=2;
    unsigned calls=0,retired=0;
    auto invalidate=[&](void* p) noexcept {CHECK(p==&list); ++calls;};
    auto destroy=[&](Mesh_Render_Task* p) noexcept {
        CHECK(!p->Base.Link && p->Base.VTable==&native);
        p->Base.VTable=&other;
        ++retired;
    };
    for (unsigned round=0;round<3;++round) {
        Arena work;
        work.Begin(owner.get(),7,ix);
        if (round) foundation::testing::Fail_Allocation_After(0);
        for (unsigned i=0;i<2048;++i) {
            const bool indexed=i%2==0;
            auto* row=static_cast<Mesh_Render_Task*>(Arena::Allocate(owner.get(),indexed ? matrix : nullptr,
                                                                     0,1,true,indexed ? part : nullptr,true));
            CHECK(row);
            auto slots=Arena::Lookup(owner.get(),row,7,ix.get());
            CHECK(slots.geometry==unsigned(indexed) && slots.material==unsigned(indexed));
            row->Base.VTable=&native;
            row->Base.Flags=i;
            auto reused=pool.Attach(list,*row,invalidate);
            CHECK(reused==(round!=0));
            if (!reused) {
                auto* n=static_cast<Render_Context_Node*>(foundation::Allocate(sizeof(Render_Context_Node)));
                *n={head.Next,&head,{nullptr,row,&list}};
                head.Next=n;
                n->Next->Prev=n;
                row->Base.Link=reinterpret_cast<std::uintptr_t>(n);
                ++list.Count;
            }
            CHECK(!pool.Attach(list,*row,invalidate));
            Arena::Track(*owner,3,row,reused);
        }
        CHECK(!pool.Size() && list.Count==2048);
        auto ordered=[&]{return Arena::Ordered(owner.get(),3,Arena::Use::Seal,7,ix.get());};
        auto b=ordered();
        CHECK(b && b.size==2048);
        auto* first=head.Prev;
        auto* last=head.Next;
        for (unsigned i=0;i<b.size;++i) {
            CHECK(first->Links[1]==&b[i] && last->Links[1]==&b[b.size-i-1]);
            first=first->Prev;
            last=last->Next;
        }
        CHECK(first==&head && last==&head);
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Seal,6,ix.get()));
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Seal,7,nullptr));
        CHECK(!Arena::Ordered(owner.get(),8,Arena::Use::Effect));
        b[10].Base.Pending=1;
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Geometry));
        b[10].Base.Pending=0;
        b[10].Base.Status=1;
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Geometry));
        b[10].Base.Status=0;
        CHECK(Arena::Ordered(owner.get(),3,Arena::Use::Geometry));
        auto* mid=reinterpret_cast<Render_Context_Node*>(b[100].Base.Link);
        auto* next=mid->Prev;
        auto swap_adjacent=[](Render_Context_Node* a,Render_Context_Node* b) {
            a->Next->Prev=b;
            b->Prev->Next=a;
            b->Next=a->Next;
            a->Prev=b->Prev;
            b->Prev=a;
            a->Next=b;
        };
        swap_adjacent(mid,next);
        CHECK(!ordered());
        swap_adjacent(next,mid);
        CHECK(ordered());
        mid->Links[0]=mid;
        CHECK(!ordered());
        mid->Links[0]=nullptr;
        std::uintptr_t result=42;
        b[12].Base.VTable=&other;
        CHECK(!pool.Drain(owner.get(),3,result,invalidate,destroy));
        CHECK(result==42 && !pool.Size() && list.Count==2048 && ordered().size==0);
        b[12].Base.VTable=&native;
        CHECK(ordered());
        if (round==2) {
            // Native callbacks can delete links before Clear_Render_Tasks.
            CHECK(Arena::Retire(&b[100]));
            while (head.Prev!=&head) {
                auto* n=head.Prev;
                head.Prev=n->Prev;
                auto* row=static_cast<Mesh_Render_Task*>(n->Links[1]);
                row->Base.Link=0;
                CHECK(Arena::Retire(row));
                foundation::Deallocate(n);
            }
            CHECK(!ordered());
        } else {
            CHECK(pool.Drain(owner.get(),3,result,invalidate,destroy));
            CHECK(result==reinterpret_cast<std::uintptr_t>(&b[2047]));
            CHECK(head.Next==&head && head.Prev==&head && !list.Count && list.Tag==-999);
            CHECK(pool.Size()==2048 && !ordered());
        }
        foundation::testing::Disable_Allocation_Failure();
    }
    CHECK(calls==4098 && retired==4096);
}
void Test_Pages() {
    auto owner=std::make_unique<Render_Task_Context>();
    auto ix=std::make_shared<mesh_batch::Index>();
    auto& list=owner->Lists[3];
    auto& head=list.Sentinel;
    head.Next=head.Prev=&head;
    int table=1;
    mesh_batch::Free_Links pool;
    for (unsigned count:{4437u,8192u,2048u,2049u}) {
        Arena work;
        work.Begin(owner.get(),10,ix,count!=2048);
        auto add=[&] { return static_cast<Mesh_Render_Task*>(
            Arena::Allocate(owner.get(),nullptr,0,1,true,nullptr,true)); };
        auto noop=[](void*) noexcept {};
        Mesh_Render_Task* first=nullptr;
        for (unsigned i=0;i<count;++i) {
            auto* row=add();
            CHECK(row);
            if (!i) first=row;
            row->Base.VTable=&table;
            row->Base.Flags=i;
            const bool recycled=pool.Attach(list,*row,noop);
            if (!recycled) {
                auto* n=static_cast<Render_Context_Node*>(foundation::Allocate(sizeof(Render_Context_Node)));
                *n={head.Next,&head,{nullptr,row,&list}};
                head.Next=n;
                n->Next->Prev=n;
                row->Base.Link=reinterpret_cast<std::uintptr_t>(n);
                ++list.Count;
            }
            Arena::Track(*owner,3,row,recycled);
        }
        if (count==8192 || count==2048) CHECK(!add());
        auto b=Arena::Ordered(owner.get(),3,Arena::Use::Seal,10,ix.get());
        CHECK(b.size==count && &b[0]==first);
        for (unsigned i=0;i<count;++i) CHECK(b[i].Base.Flags==i);
        CHECK(!Arena::Retire(reinterpret_cast<const char*>(&b[count-1])+1));
        auto& tail=b[count-1].Base;
        tail.Pending=1;
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Geometry));
        tail.Pending=0;
        unsigned removed=0;
        std::uintptr_t result=0;
        CHECK(pool.Drain(owner.get(),3,result,noop,[&](Mesh_Render_Task* task) noexcept {
            CHECK(!task->Base.Link && task->Base.Flags==removed++);
        }));
        CHECK(removed==count && pool.Size()==2048 && !list.Count);
        CHECK(!Arena::Ordered(owner.get(),3,Arena::Use::Effect));
    }
}
void Test_Sky_Routes() {
    auto owner=std::make_unique<Render_Task_Context>();
    auto index=std::make_shared<mesh_batch::Index>();
    auto world=std::make_shared<mesh_batch::Index>();
    float rows[12]{};
    const mesh_batch::Attachment link{1,2,4};
    auto* parts=index->Reserve(rows,2,link);
    CHECK(parts);
    index->Set(parts[0],{1,11},3);
    index->Set(parts[1],{2,12},8);
    Arena arena;
    arena.Begin(owner.get(),9,index,false,true);
    auto valid=[](unsigned n,const auto& part) { return part.Matches(n ? 8 : 3); };
    CHECK(!Arena::Route(owner.get(),rows,2,{1,2,5},true,valid));
    CHECK(!Arena::Route(owner.get(),rows,2,link,false,valid));
    CHECK(!Arena::Route(owner.get(),rows,2,link,true,[](unsigned,const auto& part){return part.Matches(3);}));
    const auto* route=Arena::Route(owner.get(),rows,2,link,true,valid);
    CHECK(route==parts);
    auto* primary=Arena::Allocate(owner.get(),rows,1,2,true,route+1);
    auto* extra=Arena::Allocate(owner.get(),rows,0,2,false,route);
    CHECK(primary && extra && primary!=extra);
    CHECK(!Arena::Lookup(owner.get(),primary,9,world.get()).geometry);
    CHECK(!Arena::Lookup(owner.get(),primary,10,index.get()).geometry);
    CHECK(Arena::Lookup(owner.get(),primary,9,index.get()).material==12);
    CHECK(!Arena::Lookup(owner.get(),extra,9,index.get()).material);
    CHECK(Arena::Retire(primary) && Arena::Retire(extra));
    CHECK(!Arena::Lookup(owner.get(),primary,9,index.get()).geometry);
}

int main() {
    Test_Sky_Routes();
    Test();
    Test_Pages();
    CHECK(!foundation::testing::Outstanding_Allocations());
    std::puts("Verified dense queue, forward/reverse order, mutation, native early frees and bounded reuse");
}
