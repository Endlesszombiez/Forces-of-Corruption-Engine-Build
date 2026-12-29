#include "game/render/rigid_snapshot.hpp"
#include <cassert>
#include <cstdio>
#include <limits>
#include <thread>

using namespace engine::graphics::rigid;

static Matrix translate(float x) {
    return {{1,0,0,x, 0,1,0,0, 0,0,1,0}};
}

struct Delayed {
    static inline std::atomic<bool> gate=false;
    static inline std::atomic<unsigned> runs=0;
    unsigned value=0;
    void Prepare() noexcept {
        ++runs;
        while (!gate.load()) std::this_thread::yield();
        ++value;
    }
};

int main() {
    Views views;
    for (unsigned frame=1;frame<=32;++frame)
        for (unsigned i=1;i<=16;++i)
            assert(views.Cut(i*256,1,frame,translate(float(i*1000)).row)==(frame==1));
    assert(views.Cut(256,2,33,translate(1000).row));
    assert(views.Cut(256,2,33,translate(1000).row));
    assert(!views.Cut(256,2,34,translate(1001).row));
    assert(views.Cut(256,2,35,translate(2000).row));
    assert(views.Cut(256,2,37,translate(2000).row));
    Matrix out{};
    Pose a{1, translate(10),translate(50)};
    assert(a.Interpolate(.5f,out) && out==translate(30));
    assert(!a.Interpolate(1.f,out) && !a.Interpolate(-1.f,out));
    a.current={{0.8660254f,-.5f,0,50, .5f,0.8660254f,0,0, 0,0,1,0}};
    assert(a.Interpolate(.5f,out));
    assert(std::fabs(out.row[0]-.9659258f)<1e-5f && std::fabs(out.row[4]-.258819f)<1e-5f);
    assert(out.row[3]==30);
    a.current.row[1]=-.75f;
    assert(!a.Interpolate(.5f,out));
    a.current=translate(50);
    a.previous.row[0]=-1;
    assert(!a.Interpolate(.5f,out));
    a.previous=translate(200);
    assert(!a.Interpolate(.5f,out));
    a.previous=translate(std::numeric_limits<float>::infinity());
    assert(!a.Interpolate(.5f,out));
    a.previous=translate(std::numeric_limits<float>::quiet_NaN());
    assert(!a.Interpolate(.5f,out));

    using Delays=engine::jobs::Snapshot_Queue<Delayed,2>;
    Delays q;
    {
        Delays::Lease first, second, overflow;
        auto* packet=first.Acquire(q);
        assert(packet);
        packet->value=41;
        assert(first.Submit());
        assert(!first.Submit() && !first.Poll());
        assert(second.Acquire(q) && second.Submit() && !overflow.Acquire(q));
        Delayed::gate=true;
        const auto end=Clock::now()+std::chrono::seconds(5);
        while (!first.Poll() && Clock::now()<end) std::this_thread::yield();
        assert(first.Poll() && first.Poll()->value==42);
        q.Reset();
        assert(!first.Poll() && !second.Poll() && !overflow.Acquire(q));
    }

    Jobs jobs;
    unsigned checked=0;
    for (unsigned epoch=1; epoch<=500; ++epoch) {
        Jobs::Lease lease;
        auto* p=lease.Acquire(jobs);
        if (!p) { jobs.Reset(); continue; }
        assert(p->Open(epoch,epoch-1,.75f));
        p->count=Packet::limit;
        for (unsigned i=0; i<p->count; ++i)
            p->data->poses[i]={i,translate(float(i)),translate(float(i+4))};
        assert(lease.Submit());
        if (epoch%5==0) continue; // retire while in flight
        if (epoch%7==0) { jobs.Reset(); assert(!lease.Poll()); continue; }
        const auto end=Clock::now()+std::chrono::seconds(5);
        while (!lease.Poll() && Clock::now()<end) std::this_thread::yield();
        const auto* result=lease.Poll();
        assert(result && result->epoch==epoch && result->tick==epoch-1);
        for (unsigned i=0; i<result->count; ++i) {
            const auto& sample=result->data->output[i];
            assert(sample.changed && sample.world==translate(float(i+3)));
            ++checked;
        }
    }
    jobs.Reset();
    assert(checked>2000000);
    std::printf("Verified %u rigid transforms, saturation, late retirement and reset\n",checked);
}
