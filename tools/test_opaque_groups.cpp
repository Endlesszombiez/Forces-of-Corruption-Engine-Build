// Standalone x64 C++20. Link src/game/render/task_sort.cpp with /O2 /Ob1.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/opaque_groups.hpp"
#include "game/render/effect_order.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <random>
#include <utility>
#include <vector>

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }

namespace {
using engine::graphics::opaque::Packet;
using namespace engine::graphics::effect_order;
using Queue=engine::jobs::Snapshot_Queue<Packet,2>;
static_assert(Packet::capacity==2048 && Packet::group_limit==128 && Packet::phases==12);
static_assert(Page::limit==256);

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Opaque groups check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

struct Row { unsigned phase,tag,key; };
using Rows=std::vector<Row>;
struct Expected {
    std::vector<unsigned> members,order;
};
struct Phase {
    std::map<unsigned,Expected> groups;
    std::vector<unsigned> tags;
    unsigned first=0,count=0;
};
using Reference=std::array<Phase,Packet::phases>;

// Group independently by full tag. Sort real ABI scratch objects with the
// native comparator so even permutations of equal keys are observable.
Reference Native(const Rows& input) {
    Reference result{};
    for (unsigned i=0;i<input.size();++i) {
        const auto& row=input[i];
        auto& phase=result[row.phase];
        if (!phase.count++) phase.first=i;
        auto& members=phase.groups[row.tag].members;
        if (members.empty()) phase.tags.push_back(row.tag);
        members.push_back(i);
    }
    for (auto& phase:result) for (auto& item:phase.groups) {
        auto& group=item.second;
        const auto n=group.members.size();
        std::vector<SortKey> keys(n);
        std::vector<SortObject> nodes(n);
        std::vector<void*> order(n);
        for (unsigned i=0;i<n;++i) {
            keys[i].Key=input[group.members[i]].key;
            nodes[i].Type=&keys[i];
            order[i]=&nodes[i];
        }
        engine::graphics::Sort_Object_Keys(order.data(),order.data()+n,n,0);
        for (void* node:order)
            group.order.push_back(unsigned(static_cast<SortObject*>(node)-nodes.data()));
    }
    return result;
}

void Verify(const Packet& p,const Reference& expected) {
    CHECK(p.thread);
    unsigned start=0;
    bool slots[Packet::capacity]{},groups[Packet::group_limit]{},inputs[Packet::capacity]{};
    for (unsigned i=0;i<Packet::phases;++i) {
        const auto& s=p.sections[i];
        const auto& ref=expected[i];
        CHECK(s.count==ref.count);
        if (!s.count) { CHECK(!s.valid); continue; }
        CHECK(s.start==start);
        start+=s.groups;
        CHECK(s.valid && s.first==ref.first && s.groups==ref.groups.size());
        CHECK(s.start<Packet::group_limit && s.groups<=Packet::group_limit-s.start);
        unsigned rows=0;
        for (unsigned j=0;j<s.groups;++j) {
            const unsigned at=s.start+j;
            CHECK(!groups[at]);
            groups[at]=true;
            const auto& group=p.groups[at];
            CHECK(group.tag==ref.tags[j] && group.first==s.first+rows);
            const auto match=ref.groups.find(group.tag);
            CHECK(match!=ref.groups.end());
            const auto& native=match->second;
            CHECK(group.count==native.members.size());
            CHECK(group.first<Packet::capacity && group.count<=Packet::capacity-group.first);
            for (unsigned k=0;k<group.count;++k) {
                const unsigned pos=group.first+k,ordinal=p.members[pos];
                CHECK(!slots[pos] && ordinal==native.members[k]);
                CHECK(!inputs[ordinal] && (!p.sort || p.order[pos]==native.order[k]));
                slots[pos]=inputs[ordinal]=true;
            }
            rows+=group.count;
        }
        CHECK(rows==s.count);
    }
}

void Fill(Packet& p,const Rows& input) {
    p.Clear();
    for (const auto& row:input) CHECK(p.Add(row.phase,row.tag,row.key));
}

void Compare(Packet& p,const Rows& input) {
    Fill(p,input);
    p.Prepare();
    Verify(p,Native(input));
}

Rows Mixed(unsigned seed) {
    Rows rows;
    std::mt19937 rng(seed);
    for (unsigned phase:{0u,2u,3u,6u,9u,10u}) {
        for (unsigned i=0;i<280;++i) {
            const unsigned tag=1+(rng()%7)*0x10000u;
            const unsigned key=i%3 ? rng()%5 : rng();
            rows.push_back({phase,tag,key});
        }
    }
    return rows;
}

void Cases(Packet& p) {
    Compare(p,{});
    p.Clear();
    CHECK(!p.Add(Packet::phases,7,1) && !p.Add(~0u,7,1));
    CHECK(p.Add(3,0,~0u) && !p.Add(2,1,2) && p.Add(3,0,0));
    p.Prepare();
    Verify(p,Native({{3,0,~0u},{3,0,0}}));
    Compare(p,{{3,1,~0u}});
    Compare(p,{{1,1,0},{1,2,~0u},{1,1,0x80000000u},{1,2,0x7fffffffu},
               {1,1,0},{2,1,0x80000000u},{2,1,1},{10,1,0}});
    std::mt19937 rng(731);
    for (unsigned n:{2u,3u,31u,32u,33u,40u,41u,42u,63u,128u,255u,256u}) {
        for (unsigned mode=0;mode<5;++mode) {
            Rows rows;
            for (unsigned i=0;i<n;++i) {
                const unsigned key=mode==0 ? i : mode==1 ? n-i : mode==2 ? ~0u :
                                   mode==3 ? rng()%4 : rng();
                rows.push_back({3,0x80000001u,key});
            }
            Compare(p,rows);
        }
    }
    for (unsigned i=0;i<20;++i) Compare(p,Mixed(i));

    // All tags probe from the same final bucket, forcing wraparound.
    Rows colliding;
    for (unsigned tag=0;colliding.size()<Packet::group_limit;++tag)
        if (((tag*2654435769u)>>24)==255) colliding.push_back({4,tag,tag});
    Compare(p,colliding);

    Rows full;
    for (unsigned i=0;i<Packet::capacity;++i)
        full.push_back({i/1024,1+i%4,unsigned(rng()%11)});
    Compare(p,full);
    Fill(p,full);
    CHECK(!p.Add(2,1,0));
    p.Prepare();
    Verify(p,Native(full));

    Rows limit;
    for (unsigned i=0;i<Packet::group_limit;++i)
        limit.push_back({i/64,i%64+1,unsigned(rng())});
    Compare(p,limit);
    limit.push_back({4,1,0});
    Fill(p,limit);
    p.Prepare();
    CHECK(p.sections[0].valid && p.sections[1].valid && !p.sections[4].valid);

    // Reject a whole phase, even if an earlier group in that phase fits.
    Rows overflow{{1,1,0},{2,1,0}};
    for (unsigned i=0;i<=Page::limit;++i) overflow.push_back({2,2,i});
    overflow.push_back({4,0,0});
    Fill(p,overflow);
    p.Prepare();
    CHECK(p.sections[1].valid && !p.sections[2].valid);
    CHECK(p.sections[4].valid && p.sections[4].groups==1);
    const auto& last=p.groups[p.sections[4].start];
    CHECK(last.tag==0 && last.count==1 && p.members[last.first]==overflow.size()-1);
    Compare(p,{{2,2,8},{2,2,1}});
    Compare(p,{});
}

void Rebind(Packet& p) {
    Rows rows{{1,3,~0u},{1,1,5},{1,3,0},{1,3,0},{1,3,7}};
    SortKey keys[4]{};
    SortObject tasks[4]{};
    void* live[4]{};
    for (unsigned i=0;i<4;++i) {
        keys[i].Key=rows[i ? i+1 : 0].key;
        tasks[i].Type=keys+i;
        live[i]=tasks+i;
    }
    for (bool translated:{false,true}) {
        Fill(p,rows);
        CHECK(p.sort && !p.thread);
        p.sort=!translated;
        p.Prepare();
        Verify(p,Native(rows));
        const auto& group=p.groups[0];
        CHECK(!p.Permutation(p.groups[1],live,1));
        CHECK(!p.Permutation(group,live,3) && !p.Permutation(group,live,5));
        if (translated) {
            CHECK(!p.Permutation(group,live,4));
            continue;
        }
        CHECK(p.Permutation(group,live,4)==p.order+group.first);
        for (auto& key:keys) {
            key.Key^=0x80000000u;
            CHECK(!p.Permutation(group,live,4));
            key.Key^=0x80000000u;
        }
        std::swap(live[0],live[3]);
        CHECK(!p.Permutation(group,live,4));
        std::swap(live[0],live[3]);
        CHECK(p.Permutation(group,live,4)==p.order+group.first);
        void* translated_tasks[4];
        std::memcpy(translated_tasks,live,sizeof live);
        Page page;
        CHECK(page.Save_And_Sort(live,4,p.Permutation(group,live,4)));
        CHECK(page.Reuse(translated_tasks,4)==Page::Result::Changed);
        CHECK(!std::memcmp(translated_tasks,live,sizeof live));
        for (unsigned i=0;i<4;++i) CHECK(live[i]==tasks+p.order[group.first+i]);
        for (unsigned i=0;i<4;++i) live[i]=tasks+i;
    }
}

Reference Capture(Queue& queue,Queue::Lease& lease,unsigned seed) {
    auto* input=lease.Acquire(queue);
    CHECK(input && !lease.Poll() && !lease.Acquire(queue));
    auto rows=Mixed(seed);
    auto expected=Native(rows);
    Fill(*input,rows);
    for (auto& row:rows) row={};
    return expected; // destroy producer storage before submitting the worker
}

void Workers() {
    auto queue=std::make_unique<Queue>();
    for (unsigned i=0;i<8;++i) {
        Queue::Lease a,b,extra;
        const auto first=Capture(*queue,a,i);
        const auto second=Capture(*queue,b,i+81);
        CHECK(a.Submit() && b.Submit() && !a.Submit() && !b.Submit());
        CHECK(!extra.Acquire(*queue));
        const auto deadline=GetTickCount64()+5000;
        while ((!a.Poll() || !b.Poll()) && GetTickCount64()<deadline) Sleep(1);
        const auto* x=a.Poll();
        const auto* y=b.Poll();
        CHECK(x && y && x!=y);
        CHECK(x->thread!=GetCurrentThreadId() && y->thread!=GetCurrentThreadId());
        Verify(*x,first);
        Verify(*y,second);
        // Published rows stay pinned until both leases retire. Reset
        // invalidates results but cannot reissue an outstanding lease.
        CHECK(!extra.Acquire(*queue));
        if (i%2) {
            queue->Reset();
            CHECK(!a.Poll() && !b.Poll() && !extra.Acquire(*queue));
        }
    }
}
}

int main() {
    auto packet=std::make_unique<Packet>();
    Cases(*packet);
    Rebind(*packet);
    Workers();
    std::puts("Opaque group native order, bounds, recycling and worker checks passed");
    return 0;
}
