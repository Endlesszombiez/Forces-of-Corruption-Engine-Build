#define TRANSFORM_REDUCTION_TEST
#include "game/render/tick_transforms.hpp"
#include <cassert>
#include <chrono>
#include <thread>
#include <vector>

using namespace engine::graphics;
using namespace tick_transforms;

namespace {
struct Object {
    std::byte pad[0x38]{};
    float rows[12]{1,0,0,0,0,1,0,0,0,0,1,0};
};
struct Fixture {
    int a{},b{};
    Object layer,model,child,fixed;
    std::vector<Object> objects=std::vector<Object>(Table::limit+1);
    void Restart() {
        Reset();
        next_id=0;
        // Replay the same lifetime stream in both serial and worker passes.
        for (auto& birth:motion::generations) birth.store(0,std::memory_order_relaxed);
        for (auto& cell:motion::transform_births.entries)
            cell.version.store(0,std::memory_order_relaxed);
    }
    void Set(Tick& tick,unsigned i,float x) {
        auto* rows=objects[i].rows;
        rows[3]=x;
        tick.Write(rows,&layer);
        // The reducer must own the value as of the setter call.
        rows[3]=-999.f;
    }
};
struct Entry {
    Key key;
    Value value;
    bool paired;
};
struct Expected {
    std::vector<Entry> entries;
    Id last;
    unsigned rewrites,dropped;
    void Check(const Table& table,bool parallel) {
        if (!parallel) {
            last=next_id;
            rewrites=table.rewrites;
            dropped=table.dropped;
            entries.reserve(table.count);
            for (unsigned i=0;i<table.count;++i)
                entries.push_back({table.keys[i],table.values[i],table.paired[i]});
            return;
        }
        assert(next_id==last && table.count==entries.size());
        assert(table.rewrites==rewrites && table.dropped==dropped);
        for (const auto& item:entries) {
            // Serial keys use addresses. Intern those same identities on
            // ACT without rereading stamps which may have since changed.
            auto key=Key::Make(item.key.matrix,item.key.parent,item.key.birth,item.key.parent_birth);
            key.root=item.key.root;
            key.bone=item.key.bone;
            const auto* value=table.Find(key);
            assert(value && value->id==item.value.id);
            assert(table.paired[value-table.values]==item.paired);
            assert(!std::memcmp(value->previous,item.value.previous,sizeof value->previous));
            assert(!std::memcmp(value->current,item.value.current,sizeof value->current));
        }
    }
};
void Await(const Tick& tick) {
    assert(tick.Submitted());
    const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
    while (!tick.Ready() && std::chrono::steady_clock::now()<until)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    assert(tick.Ready());
}

// Repeat the same ordered calls on the same storage. Each pass has its own
// journal, including a wrap, a missed sync, mode and epoch discontinuities.
void Sequence(Fixture& f,bool parallel,Expected* expected) {
    f.Restart();
    Id root=0;
    for (unsigned n=0;n<8;++n) {
        auto* mode=n<5 ? &f.a : &f.b;
        const auto owner=reinterpret_cast<std::uintptr_t>(mode);
        const unsigned sync=0xffffffffu+n+unsigned(n>=4);
        const Id epoch=n<6 ? 5 : 6;
        const unsigned before=50+n;
        Tick tick(mode,epoch,sync,before,parallel);
        assert(writer==&tick);
        f.model.rows[3]=float(n);
        f.child.rows[3]=float(10+n);
        tick.Write(f.model.rows,&f.layer);
        tick.Write(f.child.rows,&f.model);
        float computed[12]{};
        computed[3]=float(20+n);
        tick.Attachment(f.fixed.rows,&f.model,computed);
        computed[3]=-1.f;
        for (unsigned i=0;i<512;++i) f.Set(tick,n%2 ? 511-i : i,float(i+n));
        f.Set(tick,7,71.f);
        f.Set(tick,7,72.f);
        if (n==2) {
            motion::Created(f.objects[7].rows);
            f.Set(tick,7,73.f);
        }
        if (parallel) tick.Submit();
        assert(!Published(owner,epoch,sync));
        // Change both birth stamps after Submit. The prefix key for an
        // untouched entry must retain the earlier pair of stamps.
        if (n==3) {
            motion::Created(f.objects[9].rows);
            motion::Created(f.layer.rows);
        }
        f.Set(tick,7,80.f+n);
        f.Set(tick,512,90.f+n);
        computed[3]=100.f+n;
        tick.Attachment(f.fixed.rows,&f.model,computed);
        computed[3]=-2.f;
        if (parallel) {
            Await(tick);
            if (n==2) tick.Finish(true);
            if (n==3) tick.Finish();
        }
        if (n==1) {
            // A child qualification can be the first reader of the result.
            tick.Child(f.child.rows,&f.model,root,2);
        } else if (n!=3 && n!=7) {
            root=tick.Root(f.model.rows,&f.layer);
            assert(root);
            tick.Child(f.child.rows,&f.model,root,n<2 ? 2 : 3);
        }
        if (n==2) f.Set(tick,511,999.f);
        const bool ok=tick.Publish(mode,epoch,sync,before+1);
        const auto* table=Published(owner,epoch,sync);
        assert(ok && table && !writer);
        const auto* fixed=table->Find(Key::Read(f.fixed.rows,&f.model));
        assert(fixed && fixed->current[3]==100.f+n);
        if (n==1) {
            auto key=Key::Read(f.child.rows,&f.model);
            key.root=root;
            key.bone=2;
            const auto* child=table->Find(key);
            assert(child && child->previous[3]==10 && child->current[3]==11);
        }
        expected[n].Check(*table,parallel);
    }
}

// Exercise all three limits independently. An overflow of the input queue
// must preserve later overwrites, even when the output table is full.
void Capacity(Fixture& f,unsigned prefix,unsigned tail) {
    Expected expected;
    for (bool parallel:{false,true}) {
        f.Restart();
        Tick tick(&f.a,7,10,9,parallel);
        for (unsigned i=0;i<prefix;++i) f.Set(tick,i,float(i));
        if (parallel) {
            tick.Submit();
            if (prefix>=128 && prefix<=Table::limit) Await(tick);
            else assert(!tick.Submitted());
        }
        for (unsigned i=0;i<tail;++i) f.Set(tick,i,40000.f+i);
        const bool ok=tick.Publish(&f.a,7,10,10);
        const auto* table=Published(reinterpret_cast<std::uintptr_t>(&f.a),7,10);
        assert(ok && table && table->count==(prefix>Table::limit ? Table::limit : prefix));
        assert(table->rewrites==tail && table->dropped==unsigned(prefix>Table::limit));
        expected.Check(*table,parallel);
    }
}

// A non-reduction publisher can claim an ID before Finish. Replaying the
// input must preserve the new floor, even if a worker result is available.
void IdConflict(Fixture& f) {
    f.Restart();
    Tick tick(&f.a,7,10,9,true);
    for (unsigned j=0;j<512;++j) f.Set(tick,j,float(j));
    tick.Submit();
    Await(tick);
    ++next_id;
    f.Set(tick,512,512.f);
    const bool ok=tick.Publish(&f.a,7,10,10);
    const auto* table=Published(reinterpret_cast<std::uintptr_t>(&f.a),7,10);
    assert(ok && table && table->count==513 && next_id==514);
    for (unsigned j=0;j<513;++j) {
        const auto* v=table->Find(Key::Read(f.objects[j].rows,&f.layer));
        assert(v && v->id==(tag|(j+2)) && v->current[3]==float(j));
    }
}

void Delayed(Fixture& f) {
    f.Restart();
    Reduction::entered=false;
    Reduction::stall=true;
    const auto owner=reinterpret_cast<std::uintptr_t>(&f.a);
    {
        Tick t(&f.a,5,10,9,true);
        for (unsigned j=0;j<1024;++j) f.Set(t,j,float(j));
        t.Submit();
        const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
        while (!Reduction::entered.load() && std::chrono::steady_clock::now()<until) SwitchToThread();
        assert(t.Submitted() && Reduction::entered.load() && !t.Ready());
        f.Set(t,3,123.f);
        assert(t.Publish(&f.a,5,10,10) && !t.Ready());
    }
    const auto key=Key::Read(f.objects[3].rows,&f.layer);
    const auto* old=Published(owner,5,10)->Find(key);
    assert(old && old->current[3]==123.f);
    const auto id=old->id;
    // The slot is no longer leased. Its worker is still writing and must
    // be excluded from acquisition by subsequent frames.
    for (unsigned frame=11;frame<16;++frame) {
        Tick t(&f.a,5,frame,frame-1,true);
        f.Set(t,3,float(frame));
        assert(t.Publish(&f.a,5,frame,frame));
        const auto* latest=Published(owner,5,frame)->Find(key);
        assert(latest && latest->id==id && latest->current[3]==float(frame));
        assert(latest->previous[3]==(frame==11 ? 123.f : float(frame-1)));
    }
    Reduction::stall=false;
    queue.Reset();
    assert(Published(owner,5,15)->Find(key)->current[3]==15.f);
    Drain();
}

void Invalidation(Fixture& f) {
    f.Restart();
    for (unsigned i=0;i<6;++i) {
        Tick tick(&f.a,7,10,9,true);
        for (unsigned j=0;j<512;++j) f.Set(tick,j,float(j));
        tick.Submit();
        assert(tick.Submitted());
        if (i==0) Reset();
        if (i==1) {
            Tick nested(&f.b,7,10,9,true);
            assert(!writer && !nested.Publish(&f.b,7,10,10));
        }
        const bool ok=tick.Publish(i==2 ? &f.b : &f.a,i==3 ? 8 : 7,i==4 ? 11 : 10,i==5 ? 9 : 10);
        assert(!ok && !writer && !Published(reinterpret_cast<std::uintptr_t>(&f.a),7,10));
        Await(tick);
        Reset();
    }
    // Leave a submitted lease in scope across cancellation and a real new
    // publication. Late cleanup may not erase the replacement's journal.
    {
        Tick old(&f.a,8,11,10,true);
        for (unsigned j=0;j<512;++j) f.Set(old,j,float(j));
        old.Submit();
        assert(old.Submitted());
        Reset();
        Tick second(&f.a,8,11,10,true);
        for (unsigned j=0;j<512;++j) f.Set(second,j,10000.f+j);
        second.Submit();
        assert(second.Submitted());
        Reset();
        // Both slots remain leased even if the workers finished already.
        Tick replacement(&f.b,8,12,11,true);
        for (unsigned j=0;j<512;++j) f.Set(replacement,j,20000.f+j);
        replacement.Submit();
        assert(!replacement.Submitted());
        const bool ok=replacement.Publish(&f.b,8,12,12);
        assert(ok && !old.Publish(&f.a,8,11,11) && !second.Publish(&f.a,8,11,11));
        Await(old);
        Await(second);
    }
    const auto* table=Published(reinterpret_cast<std::uintptr_t>(&f.b),8,12);
    assert(table && table->count==512 && !table->rewrites && !table->dropped);
    for (unsigned j=0;j<512;++j) {
        auto* value=table->Find(Key::Read(f.objects[j].rows,&f.layer));
        assert(value && value->current[3]==20000.f+j);
    }
    Reset();
}
}

int main() {
    Fixture f;
    Expected expected[8];
    Sequence(f,false,expected);
    Sequence(f,true,expected);
    Capacity(f,64,1);
    Capacity(f,32768,2048);
    Capacity(f,32769,1);
    Capacity(f,4096,2049);
    IdConflict(f);
    Delayed(f);
    Invalidation(f);
    std::puts("Verified transform reduction, ordered tails, identity cuts, overflow and cancellation");
}
