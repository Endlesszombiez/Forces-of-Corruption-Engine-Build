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

void Wide_Orders(Packet& p) {
    std::mt19937 rng(571);
    for (unsigned n:{257u,511u,1024u,2048u}) for (unsigned mode=0;mode<5;++mode) {
        Rows rows;
        if (n<Packet::capacity) rows.push_back({0,5,99});
        std::vector<SortKey> keys(n);
        std::vector<SortObject> nodes(n);
        std::vector<void*> original(n);
        for (unsigned i=0;i<n;++i) {
            keys[i].Key=mode==0 ? n-i : mode==1 ? ~0u : mode==2 ? rng()%3 :
                        mode==3 ? (i|0x80000000u) : rng();
            rows.push_back({1,9,keys[i].Key});
            nodes[i].Type=&keys[i];
            original[i]=&nodes[i];
        }
        Fill(p,rows);
        CHECK(!p.endpoint);
        p.endpoint=true;
        p.Prepare();
        const auto& s=p.sections[1];
        CHECK(s.valid && s.groups==1 && p.wide);
        const auto& g=p.groups[s.start];
        auto live=original;
        CHECK(!p.Permutation(g,live.data(),n));
        keys.back().Key^=1;
        CHECK(!p.Apply_Wide(g,live.data(),n) && live==original);
        keys.back().Key^=1;
        auto& last=p.wide->order[g.first+n-1];
        const auto save=last;
        last=std::uint16_t(n);
        CHECK(!p.Apply_Wide(g,live.data(),n) && live==original);
        last=p.wide->order[g.first];
        CHECK(!p.Apply_Wide(g,live.data(),n) && live==original);
        last=save;
        CHECK(p.Apply_Wide(g,live.data(),n));
        const auto expected=Native(rows)[1].groups.at(9).order;
        for (unsigned i=0;i<n;++i) CHECK(live[i]==original[expected[i]]);
        Fill(p,rows);
        p.Prepare();
        CHECK(!p.sections[1].valid && !p.endpoint);
    }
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
        void* endpoint[4];
        std::memcpy(endpoint,live,sizeof live);
        CHECK(Page::Apply_Prepared(endpoint,4,p.Permutation(group,endpoint,4))==Page::Result::Changed);
        Page page;
        CHECK(page.Save_And_Sort(live,4,p.Permutation(group,live,4)));
        CHECK(!std::memcmp(endpoint,live,sizeof live));
        CHECK(page.Reuse(translated_tasks,4)==Page::Result::Changed);
        CHECK(!std::memcmp(translated_tasks,live,sizeof live));
        for (unsigned i=0;i<4;++i) CHECK(live[i]==tasks+p.order[group.first+i]);
        for (unsigned i=0;i<4;++i) live[i]=tasks+i;
    }
}

// The plan must outlive its producer. Compare every relocated member and
// permutation with fresh native sorting, including equal-key ties.
void Retained_Order(Packet& p) {
    constexpr unsigned middle=1u<<3,last=1u<<7;
    Rows rows{{0,1,9},{0,1,2},{3,7,~0u},{3,2,44},{3,7,0},{3,2,8},{3,7,0}};
    for (unsigned i=0;i<Page::limit;++i) rows.push_back({7,13,(i*17)%11});
    Fill(p,rows);
    p.output=std::make_shared<Packet::Plan>();
    p.sort=true;
    p.Prepare();
    Verify(p,Native(rows));
    std::shared_ptr<const Packet::Plan> plan=p.output;
    CHECK(plan && !p.sections[3].reused && !p.sections[7].reused);
    p.Clear();
    CHECK(!p.output && !p.prior && !p.allowed);

    auto check=[&](const Rows& current,unsigned allowed,unsigned reused,bool present=true) {
        Fill(p,current);
        CHECK(!p.prior && !p.allowed && !p.output);
        p.sort=false;
        if (present) p.prior=plan;
        p.allowed=allowed;
        std::memset(p.order,0xff,sizeof p.order);
        p.Prepare();
        const auto expected=Native(current);
        Verify(p,expected);
        for (unsigned phase=0;phase<Packet::phases;++phase) {
            const auto& section=p.sections[phase];
            const bool retained=(reused&(1u<<phase))!=0;
            CHECK(section.reused==retained);
            for (unsigned n=0;n<section.groups;++n) {
                const auto& group=p.groups[section.start+n];
                const auto& ref=expected[phase].groups.at(group.tag);
                SortKey keys[Page::limit]{};
                SortObject nodes[Page::limit]{};
                void* live[Page::limit]{};
                for (unsigned i=0;i<group.count;++i) {
                    keys[i].Key=current[ref.members[i]].key;
                    nodes[i].Type=keys+i;
                    live[i]=nodes+i;
                    if (retained) CHECK(p.order[group.first+i]==ref.order[i]);
                }
                const auto* order=p.Permutation(group,live,group.count);
                if (!retained || group.count<2) { CHECK(!order); continue; }
                CHECK(order==p.order+group.first);
                CHECK(!p.Permutation(group,live,group.count-1));
                for (unsigned i:{0u,group.count-1}) {
                    keys[i].Key^=0x80000000u;
                    CHECK(!p.Permutation(group,live,group.count));
                    keys[i].Key^=0x80000000u;
                }
                CHECK(p.Permutation(group,live,group.count)==order);
                Page page;
                CHECK(page.Save_And_Sort(live,group.count,order));
                for (unsigned i=0;i<group.count;++i) CHECK(live[i]==nodes+ref.order[i]);
            }
        }
    };
    check(rows,1|middle|last,1|middle|last);
    check(rows,1|middle|last,0,false);
    check(rows,last,last);
    check(rows,0,0);
    auto shifted=rows;
    shifted.insert(shifted.begin(),{{0,42,5},{0,43,6}});
    check(shifted,1|middle|last,middle|last);
    CHECK(p.sections[3].first==4 && p.sections[3].start==3);
    auto changed=rows;
    changed[6].key^=0x80000000u;
    check(changed,middle|last,last);
    changed=rows;
    changed[6].tag^=0x80000000u;
    check(changed,middle|last,last);
    changed=rows;
    std::swap(changed[2],changed[4]);
    check(changed,middle|last,last);
    changed=rows;
    changed.erase(changed.begin()+6);
    check(changed,middle|last,last);
    p.Clear();
    CHECK(!p.output && !p.prior && !p.allowed && !p.sections[7].reused);
}

void Retained_Palettes(Packet& p) {
    namespace skin=engine::graphics::skin_inputs;
    const skin::Range old_range{0,4,0,4,true},next_range{3,4,2,4,true};
    auto capture=[&](skin::Range range,unsigned base,bool complete) {
        p.Clear();
        auto pool=std::make_shared<skin::Pool>();
        for (unsigned i=0;i<4;++i) {
            pool->indices[range.offset+i]=(i+base)%4;
            for (unsigned k=0;k<12;++k)
                pool->matrices[range.first+i][k]=float(base*100+i*12+k);
        }
        engine::graphics::opaque::Writer writer{&p};
        CHECK(writer.Begin(2,4));
        for (unsigned i=4;i--;) {
            CHECK(writer.Put(i,i%2,17-i));
            if (complete || i!=3) p.Offer(i,pool,range);
        }
        return pool;
    };
    auto initial=capture(old_range,0,true);
    p.output=std::make_shared<Packet::Plan>();
    p.sort=true;
    p.Prepare();
    CHECK(p.groups[0].gathered && p.groups[1].gathered);
    auto plan=p.output;
    auto first=p.bank;
    CHECK(first && first->Lookup(2,initial.get(),old_range));
    auto next=capture(next_range,3,false);
    p.prior=plan;
    p.allowed=1u<<2;
    p.sort=false;
    p.Prepare();
    CHECK(p.sections[2].reused && !p.exhausted);
    CHECK(p.groups[0].gathered && !p.groups[1].gathered);
    CHECK(p.bank && p.bank!=first && p.bank->source==next);
    CHECK(!p.bank->Lookup(1,next.get(),next_range));
    CHECK(!p.bank->Lookup(2,initial.get(),old_range));
    for (unsigned id:{0u,2u}) {
        const auto view=p.bank->Lookup(id,next.get(),next_range);
        CHECK(view && view.program->count==4);
        for (unsigned i=0;i<4;++i) {
            const auto index=next->indices[next_range.offset+i];
            CHECK(!std::memcmp(view.expanded+i*12,next->matrices[next_range.first+index],48));
        }
    }
    CHECK(first->Lookup(2,initial.get(),old_range));
    p.Clear();
}

// Seal walks each native list backwards. The worker must see completed
// batches in forward queue order, with no residue from partial callbacks.
void Reverse_Capture(Packet& p) {
    using engine::graphics::opaque::Writer;
    Writer disabled{nullptr};
    CHECK(!disabled.Begin(1,2) && !disabled.Put(1,3,4));
    disabled.Cancel();
    CHECK(!disabled.mask);

    p.Clear();
    Writer writer{&p};
    Rows expected;
    auto append=[&](unsigned phase,unsigned count) {
        const unsigned before=p.used,mask=writer.mask;
        CHECK(writer.Begin(phase,count));
        for (unsigned i=0;i<count;++i)
            expected.push_back({phase,0x80000000u+(i%9),i%3 ? i%7 : ~i});
        for (unsigned i=count;i--;) {
            const auto& row=expected[before+i];
            CHECK(writer.Put(i,row.tag,row.key));
            if (i) CHECK(writer.mask==mask && !p.sections[phase].count);
        }
        CHECK(writer.mask==(mask|(1u<<phase)) && p.used==expected.size());
        CHECK(p.sections[phase].first==before && p.sections[phase].count==count);
        CHECK(!writer.Put(0,7,7));
    };
    CHECK(!writer.Put(0,1,1));
    for (unsigned phase:{8u,10u,11u,Packet::phases,~0u}) CHECK(!writer.Begin(phase,2));
    for (unsigned count:{0u,1u,Packet::capacity+1,~0u}) CHECK(!writer.Begin(0,count));
    CHECK(!writer.mask && !p.used);
    append(0,2);
    CHECK(!writer.Begin(0,2));

    CHECK(writer.Begin(1,4) && writer.Put(3,1,99));
    writer.Cancel();
    writer.Cancel();
    CHECK(!writer.Put(2,1,98) && p.used==2 && writer.mask==1);
    CHECK(writer.Begin(2,4) && writer.Put(3,2,1));
    CHECK(!writer.Put(3,2,1) && !writer.Put(2,2,2)); // duplicate
    CHECK(writer.Begin(3,4) && writer.Put(3,3,1));
    CHECK(!writer.Put(1,3,2) && !writer.Put(2,3,2)); // skipped ordinal
    CHECK(writer.Begin(4,3) && !writer.Put(0,4,1)); // forward order
    CHECK(!writer.Put(2,4,1));
    CHECK(writer.Begin(5,3) && !writer.Put(~0u,5,1));
    CHECK(writer.Begin(6,3) && writer.Put(2,6,1) && writer.Put(1,6,2));
    // Missing final ordinal. The next Begin must abandon phase 6.
    CHECK(p.used==2 && writer.mask==1);
    append(7,370);
    CHECK(!writer.Begin(7,2) && !writer.Begin(1,2));
    CHECK(!writer.Begin(8,2));
    append(9,45);
    writer.Cancel();
    CHECK(writer.mask==((1u<<9)|(1u<<7)|1u));
    for (unsigned i=0;i<expected.size();++i)
        CHECK(p.rows[i].tag==expected[i].tag && p.rows[i].key==expected[i].key);
    p.Prepare();
    Verify(p,Native(expected));
}

void Reverse_Capacity(Packet& p) {
    using engine::graphics::opaque::Writer;
    p.Clear();
    Writer writer{&p};
    Rows full;
    for (unsigned i=0;i<Packet::capacity;++i)
        full.push_back({i<Packet::capacity-2 ? 0u : 3u,i%8,i^0x80000000u});
    CHECK(writer.Begin(0,Packet::capacity-2));
    for (unsigned i=Packet::capacity-2;i--;) CHECK(writer.Put(i,full[i].tag,full[i].key));
    CHECK(!writer.Begin(1,3) && !writer.Put(2,0,0));
    CHECK(writer.Begin(2,2) && writer.Put(1,0,0));
    writer.Cancel();
    CHECK(p.used==Packet::capacity-2 && writer.mask==1);
    CHECK(writer.Begin(3,2));
    CHECK(writer.Put(1,full.back().tag,full.back().key));
    const auto& first=full[Packet::capacity-2];
    CHECK(writer.Put(0,first.tag,first.key));
    CHECK(!writer.Begin(4,2) && p.used==Packet::capacity && writer.mask==9);
    p.Prepare();
    Verify(p,Native(full));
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

void Gathered_Groups() {
    using namespace engine::graphics;
    auto queue=std::make_unique<Queue>();
    auto pool=std::make_shared<skin_inputs::Pool>();
    for (unsigned i=0;i<4;++i)
        for (unsigned k=0;k<12;++k) pool->matrices[i][k]=float(i*12+k);
    const int order[]={3,0,3,2};
    std::memcpy(pool->indices,order,sizeof order);
    const skin_inputs::Range range{0,4,0,4,true};
    for (bool sort:{false,true}) {
        Queue::Lease lease;
        auto* p=lease.Acquire(*queue);
        CHECK(p);
        p->Clear();
        p->sort=sort;
        opaque::Writer writer{p};
        CHECK(writer.Begin(0,4));
        for (unsigned i=4;i--;) {
            const auto id=p->used+i;
            CHECK(writer.Put(i,i%2,7-i));
            if (i!=3) p->Offer(id,pool,range);
        }
        CHECK(lease.Submit());
        const auto deadline=GetTickCount64()+5000;
        while (!lease.Poll() && GetTickCount64()<deadline) Sleep(1);
        const auto* ready=lease.Poll();
        CHECK(ready && ready->thread!=GetCurrentThreadId() && !ready->exhausted);
        CHECK(ready->groups[0].gathered && !ready->groups[1].gathered);
        auto bank=ready->bank;
        CHECK(bank && bank->source==pool);
        const auto view=bank->Lookup(2,pool.get(),range);
        CHECK(view && view.program->unique==3 && view.program->roots==1);
        CHECK(!bank->Lookup(1,pool.get(),range));
        auto changed=range;
        ++changed.offset;
        CHECK(!bank->Lookup(2,pool.get(),changed));
        CHECK(!bank->Lookup(2,nullptr,range));
        queue->Reset();
        CHECK(!lease.Poll());
        float restored[48]{};
        CHECK(view.program->Expand(view.packed,12,restored));
        CHECK(!std::memcmp(restored,view.expanded,sizeof restored));
        for (unsigned i=0;i<4;++i)
            CHECK(!std::memcmp(restored+i*12,pool->matrices[order[i]],48));

        skin_inputs::Source source{};
        skin_inputs::Indices indices{};
        Transform_State state{};
        state.Context=&source;
        unsigned reads=0;
        std::uint8_t bytes[256*48]{};
        int count=0;
        {
            skin_inputs::Binding draw(pool.get(),range,&source,&indices,&reads);
            draw.prepared=view;
            draw.Activate(state,&indices);
            CHECK(skin_inputs::Copy(state,&count,bytes,true)==bytes && count==4 && reads==1);
            CHECK(draw.gathered && !std::memcmp(bytes,restored,sizeof restored));
        }
        bank->Clear();
        bank->source=pool;
        CHECK(!bank->Lookup(2,pool.get(),range) && !bank->Prepare(2));
        changed=range;
        changed.offset=skin_inputs::Pool::index_limit;
        bank->Stage(0,changed);
        CHECK(!bank->Prepare(0));
        bank->Stage(0,range);
        pool->indices[0]=-1;
        CHECK(!bank->Prepare(0));
        pool->indices[0]=3;
        for (unsigned i=0;i<skin_runs::Bank::capacity/4;++i) CHECK(bank->Prepare(0));
        CHECK(!bank->Prepare(0) && !bank->Lookup(0,pool.get(),range));
    }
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
    Wide_Orders(*packet);
    Rebind(*packet);
    Retained_Order(*packet);
    Retained_Palettes(*packet);
    Reverse_Capture(*packet);
    Reverse_Capacity(*packet);
    Gathered_Groups();
    Workers();
    std::puts("Opaque group native order, bounds, recycling and worker checks passed");
    return 0;
}
