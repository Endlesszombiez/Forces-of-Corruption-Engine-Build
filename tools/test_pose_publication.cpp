// Standalone MSVC x64 C++20. Exercise the real pose queue and paid tick scopes.
// Fixture arrays are stack-owned, so the game allocator must never be involved.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/anim/pose_publication.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <initializer_list>

std::uint32_t RefCountClass::AddRef() { std::abort(); }
std::uint32_t RefCountClass::Release() { std::abort(); }
RefCountClass::~RefCountClass()=default;
void RefCountClass::Destroy() { std::abort(); }
namespace engine::animation {
Skeleton_Constants::~Skeleton_Constants()=default;
void Skeleton_Constants::operator delete(void*) noexcept { std::abort(); }
Skeleton::~Skeleton()=default;
}

namespace {
using namespace engine::animation;
using namespace engine::graphics::tick_transforms;
using poses::publication;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Pose publication check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

Bone_Matrix At(float x) { return {{{1,0,0,x},{0,1,0,0},{0,0,1,0}}}; }
bool Same(const Bone_Matrix& m,float x) {
    const auto expected=At(x);
    return !std::memcmp(&m,&expected,sizeof m);
}
struct Rig {
    std::uint16_t parents[3]{0xffff,0,1};
    Bone_Matrix local[3]{At(99),At(4),At(7)};
    Bone_Matrix inverse[3]{At(98),At(-2),At(-10)};
    Skeleton_Constants constants;
    Rig() {
        constants.Parents={parents,parents+3,parents+3};
        constants.Local={local,local+3,local+3};
        constants.Inverse_Bind={inverse,inverse+3,inverse+3};
    }
};
struct Model {
    Bone_Matrix root;
    Bone_Matrix world[3]{},palette[3]{At(123),{},{}};
    std::uint8_t flags[3]{0x82,0x81,0x84};
    Skeleton s;
    Model(Rig& rig,float x) : root(At(x)) {
        s.Constants=&rig.constants;
        s.Count=3;
        s.Flags={flags,flags+3,flags+3};
        s.Matrices[0]={world,world+3,world+3};
        s.Matrices[1]={palette,palette+3,palette+3};
    }
    float* Rows() { return root.Row[0]; }
    void CheckPose(float x) const {
        CHECK(Same(world[0],x) && Same(world[1],x+4) && Same(world[2],x+11));
        CHECK(Same(palette[0],123) && Same(palette[1],x+2) && Same(palette[2],x+1));
        CHECK(flags[0]==0x82 && flags[1]==0x85 && flags[2]==0x80);
    }
};
struct Scene {
    int mode{};
    std::byte layer[128]{};
    Rig rig;
    Model a{rig,10},b{rig,20},unsupported{rig,30};
    static constexpr unsigned epoch=9;
    void Publish(unsigned sync,bool verify=false,bool capture=true) {
        Tick tick(&mode,epoch,sync,sync-1,true);
        if (capture) publication.Begin(sync,verify);
        unsupported.flags[1]|=2;
        for (auto* model:{&a,&b,&unsupported}) {
            auto* rows=model->Rows();
            tick.Write(rows,layer);
            const auto id=tick.Root(rows,layer);
            CHECK(id);
            if (capture) publication.Capture(id,&model->s,rows);
        }
        CHECK(tick.Publish(&mode,epoch,sync,sync));
        if (capture) publication.Publish();
        unsupported.flags[1]&=std::uint8_t(~2u);
    }
};
poses::Result Await(const Skeleton& s,const float* paid) {
    const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
    while (std::chrono::steady_clock::now()<until) {
        if (auto result=publication.Lookup(s,paid)) return result;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    std::fprintf(stderr,"Timed out waiting for a valid paid pose\n");
    std::abort();
}
void Adoption(Scene& scene) {
    auto& a=scene.a;
    auto& b=scene.b;
    scene.Publish(1);
    Render render(&scene.mode,scene.epoch,1);
    CHECK(render.Current());
    const float* paid=nullptr;
    {
        Evaluation first(a.Rows(),scene.layer);
        CHECK(!publication.Lookup(a.s,a.Rows()));
        paid=Evaluation::Select(a.Rows());
        CHECK(paid!=a.Rows() && Evaluation::Selected(paid));
        const auto result=Await(a.s,paid);
        CHECK(!result.verify);
        result.Commit(a.s);
        a.CheckPose(10);
        CHECK(!publication.Lookup(b.s,paid));
        CHECK(!publication.Lookup(a.s,a.Rows()));
        {
            Evaluation nested(b.Rows(),scene.layer);
            CHECK(!publication.Lookup(a.s,paid));
            const auto* other=Evaluation::Select(b.Rows());
            auto second=publication.Lookup(b.s,other);
            CHECK(second);
            second.Commit(b.s);
            b.CheckPose(20);
        }
        {
            Render nested(&scene.mode,scene.epoch,1);
            CHECK(!publication.Lookup(a.s,paid));
        }
        CHECK(publication.Lookup(a.s,paid));
    }
    CHECK(!publication.Lookup(a.s,paid));
    Evaluation unsupported(scene.unsupported.Rows(),scene.layer);
    CHECK(!publication.Lookup(scene.unsupported.s,Evaluation::Select(scene.unsupported.Rows())));
}

void Revalidation(Scene& scene) {
    auto& a=scene.a;
    auto& rig=scene.rig;
    scene.Publish(2);
    Render render(&scene.mode,scene.epoch,2);
    Evaluation eval(a.Rows(),scene.layer);
    const auto* paid=Evaluation::Select(a.Rows());
    Await(a.s,paid);
    const auto lookup=[&] { return publication.Lookup(a.s,paid); };
    rig.parents[2]=0;
    CHECK(!lookup());
    rig.parents[2]=1;
    rig.local[1].Row[1][0]=-0.f;
    CHECK(!lookup());
    rig.local[1].Row[1][0]=0.f;
    rig.inverse[2]=At(-11);
    CHECK(!lookup());
    rig.inverse[2]=At(-10);
    Rig copy;
    a.s.Constants=&copy.constants;
    CHECK(!lookup());
    a.s.Constants=&rig.constants;
    a.flags[2]|=2;
    CHECK(!lookup());
    a.flags[2]&=std::uint8_t(~2u);
    a.s.Animation=&rig.constants;
    CHECK(!lookup());
    a.s.Animation=nullptr;
    --a.s.Matrices[1].Last;
    CHECK(!lookup());
    ++a.s.Matrices[1].Last;
    const auto controls=_mm_getcsr();
    _mm_setcsr(controls^_MM_ROUND_DOWN);
    CHECK(!lookup());
    _mm_setcsr(controls);
    CHECK(lookup());
    publication.Invalidate();
    CHECK(!lookup());
}

void Verification(Scene& scene) {
    auto& a=scene.a;
    scene.Publish(3,true);
    Render render(&scene.mode,scene.epoch,3);
    Evaluation eval(a.Rows(),scene.layer);
    auto result=Await(a.s,Evaluation::Select(a.Rows()));
    CHECK(result.verify);
    a.CheckPose(10);
    result.Commit(a.s);
    auto mismatch=[&] {
        try { result.Commit(a.s); }
        catch (const std::runtime_error&) { return true; }
        return false;
    };
    a.world[1]=At(77);
    CHECK(mismatch());
    a.world[1]=At(14);
    a.palette[1]=At(77);
    CHECK(mismatch());
    a.palette[1]=At(12);
    a.flags[1]^=4;
    CHECK(mismatch());
    a.flags[1]^=4;
    result.Commit(a.s);
    a.CheckPose(10);
}

void Lifetime(Scene& scene) {
    auto& a=scene.a;
    scene.Publish(4);
    {
        Render render(&scene.mode,scene.epoch,4);
        Evaluation eval(a.Rows(),scene.layer);
        a.root=At(11);
        CHECK(Evaluation::Select(a.Rows())==a.Rows() && !publication.Lookup(a.s,a.Rows()));
        a.root=At(10);
        Await(a.s,Evaluation::Select(a.Rows()));
    }
    {
        Render render(&scene.mode,scene.epoch,4);
        Evaluation eval(a.Rows(),scene.layer);
        engine::graphics::motion::Created(a.Rows());
        CHECK(Evaluation::Select(a.Rows())==a.Rows() && !publication.Lookup(a.s,a.Rows()));
    }
    scene.Publish(5);
    {
        Render outer(&scene.mode,scene.epoch,5);
        Evaluation eval(a.Rows(),scene.layer);
        const auto* paid=Evaluation::Select(a.Rows());
        Await(a.s,paid);
        const auto id=Evaluation::Selected(paid);
        // A new tick may have the same root ID, skeleton and bytes.
        // An old batch still cannot be used under the new serial.
        scene.Publish(6,false,false);
        CHECK(!outer.Current());
        Render current(&scene.mode,scene.epoch,6);
        Evaluation now(a.Rows(),scene.layer);
        const auto* next=Evaluation::Select(a.Rows());
        CHECK(id && Evaluation::Selected(next)==id && !publication.Lookup(a.s,next));
    }
    scene.Publish(7);
    {
        Render old(&scene.mode,scene.epoch,7);
        Evaluation eval(a.Rows(),scene.layer);
        Await(a.s,Evaluation::Select(a.Rows()));
        scene.Publish(7);
        CHECK(!old.Current() && Evaluation::Select(a.Rows())==a.Rows());
        Render current(&scene.mode,scene.epoch,7);
        Evaluation now(a.Rows(),scene.layer);
        const auto* paid=Evaluation::Select(a.Rows());
        Await(a.s,paid);
        publication.Reset();
        CHECK(!publication.Lookup(a.s,paid));
        Reset();
        CHECK(!current.Current() && Evaluation::Select(a.Rows())==a.Rows());
    }
    // Cancellation may run while the worker still owns the packet.
    scene.Publish(8);
    publication.Reset();
    Reset();
    scene.Publish(9);
    Render current(&scene.mode,scene.epoch,9);
    Evaluation now(a.Rows(),scene.layer);
    auto result=Await(a.s,Evaluation::Select(a.Rows()));
    result.Commit(a.s);
    a.CheckPose(10);
}
}

int main() {
    Scene scene;
    Adoption(scene);
    Revalidation(scene);
    Verification(scene);
    Lifetime(scene);
    publication.Reset();
    Drain();
    CHECK(!writer && !rendering && !evaluation);
    std::puts("Verified static pose adoption, visibility, rig changes, lifetime, reentry and reset");
}
