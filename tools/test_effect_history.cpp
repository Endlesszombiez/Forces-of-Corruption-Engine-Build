#ifdef NDEBUG
#undef NDEBUG
#endif
#include "game/render/effect_history.hpp"
#include <cassert>
#include <thread>
#include <limits>
using namespace engine::graphics::effects;

static void Check_Filter() {
    Packet packet;
    assert(packet.Open(8,9));
    // Choose IDs that share both a bucket and a tag. Only the full
    // identity distinguishes them. A third colliding ID is absent.
    constexpr unsigned mask=15|Packet::TagMask;
    constexpr Id a=17;
    auto collision=[](Id id) {
        do {++id;} while ((Packet::Hash(id)&mask)!=(Packet::Hash(a)&mask));
        return id;
    };
    const auto b=collision(a), c=collision(b);
    assert(packet.Append(a,{{0,1,2}}));
    assert(packet.Append(b,{{3,4,5}}));
    assert(packet.Append(a,{{0,1,3}}));
    assert(packet.Append(~Id{},{{7,8,9}}));
    assert(packet.Append(b,{{3,4,5}}));
    packet.Prepare();
    assert(packet.mask==15 && packet.largest==~Id{});
    assert(!packet.Find<true>(a) && !packet.Find<true>(c));
    assert(packet.Find<true>(b)==&packet.data->At(1).point);
    assert(packet.Find<true>(~Id{})==&packet.data->At(3).point);

    // Independently scan all samples, including conflicting duplicates.
    // Exercise reuse and shrinking of the worker-owned storage.
    for (unsigned pass=1;pass<=24;++pass) {
        assert(packet.Open(pass,1));
        assert(!packet.Find<true>(a) && !packet.largest);
        for (unsigned i=0;i<400;++i) {
            const auto id=Id((i*127+pass)%331+1)+(Id(pass)<<40);
            assert(packet.Append(id,{{float(id%31),float(i%3==0),5}}));
        }
        packet.Prepare();
        for (unsigned k=0;k<512;++k) {
            const Id id=(Id(pass)<<40)+k;
            const Point* expected=nullptr;
            for (unsigned j=0;j<packet.count;++j) {
                const auto& row=packet.data->At(j);
                if (row.id!=id) continue;
                if (!expected) expected=&row.point;
                else if (!(*expected==row.point)) {expected=nullptr;break;}
            }
            assert(packet.Find(id)==expected && packet.Find<true>(id)==expected);
        }
    }
}

static void Check_Hints() {
    static_assert(Packet::Buckets==Identity::Size && sizeof(Packet::Sample)==24);
    Packet packet;
    constexpr Id a=23,b=a+(Id{1}<<48),maximum=~Id{};
    constexpr unsigned last=Packet::Buckets-1;
    const auto check=[&](Id id,unsigned bucket,bool expected_hit,const Point* expected) {
        bool hit=!expected_hit;
        packet.Prefetch_Hint(bucket);
        assert(packet.Find_Hinted(id,bucket,hit)==expected && hit==expected_hit);
        assert(packet.Find<true>(id)==expected && packet.Find(id)==expected);
    };
    check(a,0,false,nullptr);
    assert(packet.Open(7,1) && !packet.hints);
    packet.hints=true;
    // A/B/A all share a direct bucket and the low 48 token bits.
    // The last A must still return the first sample, not the last one.
    assert(packet.Append(a,{{1,2,3}},last));
    assert(packet.Append(b,{{4,5,6}},last));
    assert(packet.Append(a,{{1,2,3}},last));
    assert(packet.Append(maximum,{{7,8,9}},0));
    packet.Prepare();
    assert(packet.Ready() && packet.data->direct);
    check(a,last,true,&packet.data->At(0).point);
    check(b,last,false,&packet.data->At(1).point);
    check(a,1,false,&packet.data->At(0).point);
    check(a+(Id{2}<<48),last,false,nullptr);
    check(maximum,0,true,&packet.data->At(3).point);

    // Reopening immediately hides all old entries. Shrinking must also
    // clear buckets that receive no writes in the new frame.
    assert(packet.Open(7,2) && !packet.hints);
    packet.hints=true;
    check(maximum,0,false,nullptr);
    assert(packet.Append(maximum,{},last));
    packet.Prepare();
    check(maximum,last,true,&packet.data->At(0).point);
    check(maximum,0,false,&packet.data->At(0).point);
    assert(!packet.data->direct[0]);

    assert(packet.Open(7,3));
    packet.hints=true;
    assert(packet.Append(a,{},1) && packet.Append(b,{},1));
    assert(packet.Append(a,{{1,0,0}},1) && packet.Append(a,{},1));
    packet.Prepare();
    check(a,1,true,nullptr);
    check(b,1,false,&packet.data->At(1).point);
    check(b+1,1,false,nullptr);
    // Simulate unavailable optional storage without failing the actual index.
    packet.data->direct.reset();
    check(a,1,false,nullptr);
    check(b,1,false,&packet.data->At(1).point);

    assert(packet.Open(7,4));
    packet.hints=true;
    assert(packet.Append(a,{},1) && packet.Append(a,{{1,0,0}},2));
    packet.Prepare();
    check(a,1,false,nullptr);
    check(a,2,false,nullptr);
    assert(packet.Open(7,5) && !packet.hints && packet.Append(a,{},1));
    packet.Prepare();
    check(a,1,false,&packet.data->At(0).point);
}

static void Check_Pages() {
    // TR72 drew 141765 centers at sync 709. Use distinct full-width IDs so
    // that no truncation or deduplication can make the index fit by accident.
    constexpr unsigned peak=141765;
    constexpr Id base=Id{1}<<40;
    Packet packet;
    assert(packet.Open(7,709) && !packet.Ready() && !packet.data->pages[0]);
    for (unsigned i=1;i<=peak;++i)
        assert(packet.Append(base+i,{{float(i),2,3}}));
    assert(packet.count==peak && !packet.overflow);
    assert(packet.data->pages[(peak-1)/Packet::PageSize] &&
           !packet.data->pages[(peak-1)/Packet::PageSize+1]);
    packet.Prepare();
    assert(packet.Ready() && packet.mask==Packet::Slots-1);
    for (unsigned i=1;i<=peak;++i) {
        const auto* point=packet.Find(base+i);
        assert(point && point->xyz[0]==float(i) && point==packet.Find<true>(base+i));
    }
    assert(!packet.Find(1) && !packet.Find(base+peak+1));
    const auto* first=packet.data->pages[0].get();
    const auto* second=packet.data->pages[1].get();
    const auto* index=packet.data->indices.get();

    // Shrink the active table, retain storage, and deliberately wrap a
    // probe chain across slot zero. Conflicting duplicates stay ambiguous.
    assert(packet.Open(7,710) && !packet.Ready() && !packet.Find(base+1));
    Id a=1;
    while ((Packet::Hash(a)&15)!=15) ++a;
    Id b=a+1;
    while ((Packet::Hash(b)&15)!=15) ++b;
    assert(packet.Append(a,{}));
    assert(packet.Append(b,{{3,4,5}}));
    assert(packet.Append(a,{{1,2,3}}));
    assert(packet.Append(b,{{3,4,5}}));
    assert(packet.Append(a,{}));
    packet.Prepare();
    assert(packet.mask==15 && packet.data->indices.get()==index);
    assert(!packet.Find(a) && packet.Find(b) && packet.Find(b)->xyz[0]==3);
    assert(!packet.Find(base+peak));

    // Grow again across a page boundary. A new generation must not
    // inherit an ambiguous ID or a stale link from either prior table.
    assert(packet.Open(8,710));
    for (unsigned i=0;i<Packet::PageSize;++i) assert(packet.Append(base+i,{}));
    assert(packet.Append(a,{{7,8,9}}));
    packet.Prepare();
    assert(packet.data->pages[0].get()==first && packet.data->pages[1].get()==second);
    assert(packet.data->indices.get()==index && packet.Find(a) && packet.Find(a)->xyz[0]==7);
    assert(!packet.Find(b) && !packet.Find(base+peak));

    assert(packet.Open(8,711));
    packet.hints=true;
    for (unsigned i=1;i<=Packet::Limit;++i) assert(packet.Append(i,{},i%Packet::Buckets));
    packet.Prepare();
    bool hit=false;
    assert(packet.Find_Hinted(Packet::Limit,0,hit)==&packet.data->At(Packet::Limit-1).point && hit);
    assert(packet.Find_Hinted(Packet::Buckets,0,hit)==&packet.data->At(Packet::Buckets-1).point && !hit);
    assert(packet.Find<true>(Packet::Limit)==&packet.data->At(Packet::Limit-1).point);
    assert(!packet.Find<true>(Packet::Limit+1));
    assert(!packet.Append(1,{}) && !packet.Append(2,{}) && packet.overflow==2);
    packet.Prepare();
    assert(!packet.Ready() && !packet.Find(1));
    assert(!packet.Find_Hinted(Packet::Limit,0,hit) && !hit);
    assert(packet.Open(8,712) && packet.Append(9,{}));
    assert(!packet.Append(0,{}) && !packet.Append(10,{}));
    packet.Prepare();
    assert(!packet.Ready() && !packet.Find(9));
    assert(packet.Open(8,713) && packet.Append(10,{}));
    packet.Prepare();
    assert(packet.Ready() && packet.mask==1 && packet.Find(10) && !packet.Find(9));
}

int main() {
    Check_Filter();
    Check_Hints();
    Check_Pages();
    auto ids=std::make_unique<Identity>();
    int record,emitter;
    const auto a=ids->Get(&record,1,&emitter,0);
    assert(a && a==ids->Get(&record,1,&emitter,0));
    const auto b=ids->Get(&record,1,&emitter,1);
    assert(a!=b && b!=ids->Get(&record,2,&emitter,1));
    ids->next=~Id{};
    assert(!ids->Get(&record,1,&emitter,3));
    Point zero{};
    float point[]={2,4,-2};
    assert(zero.Blend(point,.5f) && point[0]==1 && point[1]==2 && point[2]==-1);
    point[0]=65;
    assert(!zero.Blend(point,.5f) && point[0]==65);
    point[0]=std::numeric_limits<float>::quiet_NaN();
    assert(!zero.Blend(point,.5f));

    Timeline history;
    auto* p=history.Begin(1,0xffffffffu);
    assert(p && !history.Read());
    for (unsigned i=1;i<=Packet::Limit;++i) assert(p->Append(i,{{float(i),2,3}}));
    assert(history.Finish());
    // A second presentation of this tick must not overwrite its packet.
    assert(!history.Begin(1,0xffffffffu) && !history.Read());
    auto deadline=Clock::now()+std::chrono::seconds(3);
    do {
        p=history.Begin(1,0);
        assert(Clock::now()<deadline);
        std::this_thread::yield();
    } while (!history.Read());
    assert(p);
    for (unsigned i=1;i<=Packet::Limit;++i)
        assert(history.Read()->Find(i) && history.Read()->Find(i)->xyz[0]==float(i));
    assert(!history.Read()->Find(Packet::Limit+1));
    assert(p->Append(1,zero) && p->Append(1,{{1,2,3}}));
    assert(history.Finish());
    do {
        p=history.Begin(1,1);
        assert(Clock::now()<deadline);
        std::this_thread::yield();
    } while (!history.Read());
    assert(!history.Read()->Find(1));
    assert(p && !p->Append(0,zero) && !history.Finish());
    assert(history.Begin(2,1) && !history.Read());
    for (unsigned i=0;i<300;++i) {
        if (auto* write=history.Begin(2,i)) {
            // Stress both small jobs and peak-sized jobs across drains.
            const unsigned n=i%30<2 ? Packet::Limit : 32768u;
            for (unsigned j=1;j<=n;++j) assert(write->Append(j,zero));
            if (i%2) assert(!write->Append(n==Packet::Limit ? 3 : 0,zero));
            assert(history.Finish()==(i%2==0));
        }
        if (i%5==0) history.Reset();
    }
    {
        Frame outer(true,1,55);
        Frame nested(true,1,55);
        Reset();
    }
    assert(!active && !stream);
    std::puts("Effect pages, peak, shrink, generation, tick wrap, collision, cut, overflow, asynchronous retirement and reset passed");
}
