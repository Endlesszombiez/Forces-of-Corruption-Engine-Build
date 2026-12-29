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
    assert(!views.Identity());
    for (unsigned frame=1;frame<=32;++frame)
        for (unsigned i=1;i<=16;++i) {
            assert(views.Cut(i*256,1,frame,translate(float(i*1000)).row)==(frame==1));
            assert(views.Identity()==i);
        }
    assert(views.Cut(256,2,33,translate(1000).row));
    assert(views.Cut(256,2,33,translate(1000).row));
    const auto reborn=views.Identity();
    assert(reborn>16);
    assert(!views.Cut(256,2,34,translate(1001).row));
    assert(views.Identity()==reborn);
    assert(views.Cut(256,2,35,translate(2000).row));
    assert(views.Cut(256,2,37,translate(2000).row));
    Matrix out{};
    Views pan;
    float lens[16]{};
    assert(pan.Cut(1,2,42,translate(20).row,lens));
    assert(!pan.Translate(.5f,out));
    assert(!pan.Cut(1,2,43,translate(30).row,lens));
    assert(pan.Translate(.25f,out) && out==translate(22.5f));
    assert(!pan.Cut(1,2,43,translate(30).row,lens));
    assert(pan.Translate(.75f,out) && out==translate(27.5f));
    assert(pan.Cut(1,2,43,translate(31).row,lens));
    assert(!pan.Translate(.75f,out));
    lens[0]=1;
    assert(pan.Cut(1,2,44,translate(40).row,lens));
    assert(!pan.Translate(.25f,out));
    assert(pan.Cut(1,3,45,translate(42).row,lens));
    assert(!pan.Translate(.75f,out));
    assert(pan.Cut(1,3,47,translate(50).row,lens));
    assert(!pan.Translate(.75f,out));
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

    engine::graphics::Camera_Geometry camera{};
    camera.Near=1;
    camera.Far=100;
    camera.Orthographic=1;
    camera.Left=camera.Bottom=-1;
    camera.Right=camera.Top=1;
    for (unsigned i=0;i<3;++i) camera.Transform[i*5]=camera.Inverse[i*5]=1;
    for (unsigned i=0;i<4;++i) camera.Projection[i*5]=1;
    const auto view=engine::graphics::lasers::View::Copy(camera);
    engine::graphics::lasers::Geometry geometry;
    engine::graphics::lasers::Shape beam={{0,-1,0},{0,1,0},.5f,2,0,false};
    assert(geometry.Build(beam,view,translate(4).row));
    assert(geometry.xyz[0][1]==-1.5f && geometry.xyz[5][1]==1.5f);
    assert(geometry.xyz[1][0]==3.5f && geometry.xyz[2][0]==4.5f);
    auto kite=beam;
    kite.kite=true;
    assert(geometry.Build(kite,view,translate(4).row));
    assert(geometry.xyz[1][1]==1.f && geometry.xyz[3][1]==-.5f);
    kite.length=0;
    assert(!geometry.Build(kite,view,translate(4).row));
    kite.length=2;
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
        p->view=view;
        p->laser_count=Packet::laser_limit;
        for (unsigned i=0;i<p->laser_count;++i) {
            p->data->poses[i].laser=i+1;
            p->data->shapes[i]=(i&1)?beam:kite;
        }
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
            if (i<Packet::laser_limit) {
                assert(result->data->built[i]);
                assert(result->data->vertices[i].xyz[1][0]==float(i+3)-((i&1)?.5f:0.f));
            }
            ++checked;
        }
    }
    jobs.Reset();
    assert(checked>2000000);
    std::printf("Verified %u rigid transforms, saturation, late retirement and reset\n",checked);
}
