// Standalone x64 differential test. Link the production camera, polygon,
// transform, animation math and allocation-fault test implementations.
#include "game/render/camera_fitting.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/render_state.hpp"
#include "game/threading/snapshot_work.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <span>
#include <thread>

#ifdef NDEBUG
#error This standalone test requires assertions
#endif

namespace {
DWORD owner;
float live_distance;
unsigned outlines, distance_reads;
}

// Camera application would otherwise pull in the device and window owners.
// Only its pure determinant check may be reached in this target.
namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }
namespace leaf {
bool Has_Negative_Basis_Determinant(void* self) {
    const auto* a = static_cast<const float*>(self);
    const auto* b = a+4;
    const auto* c = a+8;
    const float first = (b[1]*c[2]-c[1]*b[2])*a[0]+0.f;
    const float second = (b[0]*c[2]-c[0]*b[2])*a[1];
    const float third = (b[0]*c[1]-c[0]*b[1])*a[2];
    return third+(first-second)<0;
}
std::uintptr_t Apply_Camera_State_QN(void*) { std::abort(); }
std::uint64_t Forward_Two_Args_To_Global_Slot44(std::uint32_t,std::uint64_t) { std::abort(); }
std::uint64_t Count_And_Forward_Three_To_Global_Slot67(std::uint32_t,std::uint32_t,std::uint32_t) { std::abort(); }
}
namespace engine::graphics {
std::byte* Lighting_Storage() noexcept { std::abort(); }
std::uint8_t* Basis_Dirty_Storage() noexcept { std::abort(); }
float Shadow_Distance() noexcept {
    assert(GetCurrentThreadId()==owner);
    ++distance_reads;
    return live_distance;
}
void Draw_Polygon_Outlines(void* p,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t final) {
    assert(GetCurrentThreadId()==owner);
    const unsigned pass=outlines++%3;
    assert(static_cast<Polygon_List*>(p)->size()==(pass==2 ? 4 : 6));
    assert(r==(pass==2 ? 255 : 0) && g==(pass==0 ? 255 : 0));
    assert(b==(pass==1 ? 255 : 0) && final==(pass==2));
}
}

namespace {
using namespace engine::graphics;
using namespace foundation::testing;

void Refresh(Camera_Geometry& c) {
    leaf::Invert_Affine_Matrix_RC(c.Transform,c.Inverse);
    Update_Camera_Projection(c);
    leaf::Update_Camera_Frusta_QP(&c);
}

Shadow_Fit Fixture() {
    Shadow_Fit fit;
    leaf::Construct_Float_Defaults_KJ(&fit.initial);
    fit.view=fit.initial;
    fit.view.Transform[11]=600;
    fit.view.Far=5000;
    Refresh(fit.view);
    fit.bounds[3]=fit.bounds[4]=180;
    fit.bounds[5]=100;
    fit.direction[2]=-1;
    fit.distance=200;
    return fit;
}

struct Result { Camera_Geometry camera; bool fits; };
Result Serial(const Shadow_Fit& fit,bool debug=false) {
    Result r{fit.initial,false};
    const auto draws=outlines,reads=distance_reads;
    live_distance=fit.distance;
    r.fits=Fit_Camera_To_Box(&r.camera,fit.direction,fit.bounds,&fit.view,debug);
    assert(distance_reads==reads+1 && outlines==draws+(debug ? 3 : 0));
    return r;
}

void Prepare_Without_Allocation(Shadow_Fit& fit) {
    Fail_Allocation_After(0);
    fit.Prepare();
    Disable_Allocation_Failure();
}

bool Compare(Shadow_Fit& fit,bool debug=false) {
    const auto serial=Serial(fit,debug);
    live_distance=-12345;
    Prepare_Without_Allocation(fit);
    assert(fit.Matches(serial.fits,serial.camera));
    assert(!fit.Matches(!serial.fits,serial.camera));
    Destroy_Camera_Fit_Workspace();
    assert(!fit.Matches(serial.fits,serial.camera));
    fit.Publish();
    assert(fit.Matches(serial.fits,serial.camera));
    return serial.fits;
}

void Differential() {
    auto fit=Fixture();
    assert(Compare(fit,true));
    fit.distance=-5000;
    assert(!Compare(fit,true));
    fit=Fixture();
    fit.bounds[0]=100000;
    Compare(fit);
    for(const auto& face : std::span(Camera_Fit_Workspace().First,4))
        assert(face.Points.First==face.Points.Last);
    fit.bounds[0]=0;
    fit.bounds[4]=25000;
    Compare(fit);
    fit=Fixture();
    for(float x : {.32f,.34f}) {
        fit.direction[0]=x;
        Compare(fit);
    }
    std::mt19937 rng(0x56b6);
    std::uniform_real_distribution<float> unit(-1,1);
    // Reuse the same packet across changing inputs and empty and clipped faces.
    for(unsigned i=0;i<512;++i) {
        auto& view=fit.view;
        view.Transform[0]=(i&1) ? -1.f : 1.f;
        view.Transform[3]=unit(rng)*150;
        view.Transform[7]=unit(rng)*200;
        view.Transform[11]=500+unit(rng)*300;
        view.Orthographic=(i>>1)&1;
        view.Left=view.Bottom=-300;
        view.Right=view.Top=300;
        view.HasClip=(i>>2)&1;
        const float clip[]={1,0,0,unit(rng)*120};
        std::memcpy(view.Clip,clip,sizeof clip);
        view.Reserved40=i%3==0 ? -1.f : i%3==1 ? 500.f : std::numeric_limits<float>::quiet_NaN();
        Refresh(view);
        for(unsigned j=0;j<3;++j) {
            fit.bounds[j]=unit(rng)*400;
            fit.bounds[3+j]=300+unit(rng)*300;
            fit.direction[j]=unit(rng);
        }
        fit.initial.NearScale=unit(rng)*.1f;
        fit.distance=unit(rng)*1000;
        Compare(fit);
    }
}

void Rejection_And_Rollback() {
    auto fit=Fixture();
    auto r=Serial(fit);
    Prepare_Without_Allocation(fit);
    auto* bytes=reinterpret_cast<unsigned char*>(&r.camera);
    for(std::size_t i=0;i<sizeof r.camera;++i) {
        const bool padding=(i>=offsetof(Camera_Geometry,Reserved61) && i<offsetof(Camera_Geometry,Clip))
                        || i>=offsetof(Camera_Geometry,Reserved305);
        bytes[i]^=1;
        assert(fit.Matches(r.fits,r.camera)==padding);
        bytes[i]^=1;
    }
    auto& work=Camera_Fit_Workspace();
    auto& points=work.First->Points;
    assert(points.size()==4);
    --points.Last;
    assert(!fit.Matches(r.fits,r.camera));
    ++points.Last;
    const float saved=points.First->X;
    points.First->X+=1;
    assert(!fit.Matches(r.fits,r.camera));
    points.First->X=saved;
    --work.Last;
    assert(!fit.Matches(r.fits,r.camera));
    ++work.Last;
    unsigned allocations=1; // record storage plus each non-empty point array
    for(auto* face=work.First;face!=work.Last;++face)
        allocations+=face->Points.First!=face->Points.Last;

    auto other=Fixture();
    other.bounds[3]=70;
    const auto before=Serial(other);
    Prepare_Without_Allocation(other);
    const auto blocks=Outstanding_Allocations();
    auto* original=work.First;
    assert(!fit.Matches(r.fits,r.camera));
    for(unsigned n=0;n<allocations;++n) {
        bool failed=false;
        Fail_Allocation_After(n);
        try { fit.Publish(); }
        catch(const std::bad_alloc&) { failed=true; }
        Disable_Allocation_Failure();
        assert(failed && blocks==Outstanding_Allocations() && work.First==original);
        assert(other.Matches(before.fits,before.camera));
    }
    fit.Publish();
    assert(fit.Matches(r.fits,r.camera));
}

struct Gated {
    Shadow_Fit fit;
    HANDLE entered{},proceed{},finished{};
    DWORD thread{};
    void Prepare() noexcept {
        thread=GetCurrentThreadId();
        assert(SetEvent(entered));
        assert(WaitForSingleObject(proceed,10000)==WAIT_OBJECT_0);
        Prepare_Without_Allocation(fit);
        assert(SetEvent(finished));
    }
};

void Delayed_Worker() {
    using Queue=engine::jobs::Snapshot_Queue<Gated,2>;
    HANDLE entered=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    HANDLE proceed=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    HANDLE finished=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    assert(entered && proceed && finished);
    Queue queue;
    auto start=[&](Queue::Lease& lease,const Shadow_Fit& fit) {
        auto* packet=lease.Acquire(queue);
        assert(packet);
        *packet={fit,entered,proceed,finished};
        assert(lease.Submit() && !lease.Submit());
        assert(WaitForSingleObject(entered,5000)==WAIT_OBJECT_0 && !lease.Poll());
    };
    auto source=Fixture();
    const auto expected=Serial(source);
    {
        Queue::Lease first;
        start(first,source);
        source.bounds[3]=20;
        source.distance=-4000;
        source.view.Transform[3]=100;
        Refresh(source.view);
        const auto changed=Serial(source);
        Prepare_Without_Allocation(source);
        assert(SetEvent(proceed));
        const auto deadline=GetTickCount64()+5000;
        while(!first.Poll() && GetTickCount64()<deadline) Sleep(1);
        const auto* done=first.Poll();
        assert(done && done->thread!=owner);
        assert(source.Matches(changed.fits,changed.camera));
        assert(!done->fit.Matches(expected.fits,expected.camera));
        done->fit.Publish();
        assert(done->fit.Matches(expected.fits,expected.camera));
        queue.Reset();
        assert(!first.Poll());
    }
    assert(ResetEvent(entered) && ResetEvent(proceed) && ResetEvent(finished));
    {
        Queue::Lease abandoned;
        start(abandoned,source);
    }
    {
        Queue::Lease spare,overflow;
        assert(spare.Acquire(queue) && !overflow.Acquire(queue));
        // The retired lease must stay reserved until its callback finishes.
        std::thread release([&] {
            Sleep(25);
            assert(SetEvent(proceed));
        });
        queue.Reset();
        assert(WaitForSingleObject(finished,0)==WAIT_OBJECT_0);
        release.join();
        auto* recycled=overflow.Acquire(queue);
        assert(recycled && !recycled->entered && !recycled->thread && !overflow.Poll());
    }
    queue.Reset();
    assert(CloseHandle(entered) && CloseHandle(proceed) && CloseHandle(finished));
}
}

int main() {
    owner=GetCurrentThreadId();
    Differential();
    Rejection_And_Rollback();
    Delayed_Worker();
    Destroy_Camera_Fit_Workspace();
    Destroy_Clip_Workspace();
    assert(Outstanding_Allocations()==0);
    std::puts("shadow fit: differential, rejection, publication rollback, delay and teardown passed");
}
