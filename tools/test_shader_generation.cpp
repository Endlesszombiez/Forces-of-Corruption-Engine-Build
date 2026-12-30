// MSVC x64 /std:c++20 /O2 /EHsc /DNOMINMAX /Isrc with matrix_math.cpp.
// Include the implementation in this standalone fixture to inspect the
// private queue without exposing a production hook or timing a missed job.
#include "game/render/shader_packet.cpp"
#include <cstdlib>

namespace engine::graphics {
bool Is_Render_Thread() noexcept { return true; }
// Only matrix operations are submitted by this fixture.
void Store_Matrices(const float*,float*) { std::abort(); }
void Accumulate_SH_Irradiance(float*,const float*,const float*,float) { std::abort(); }
}

namespace {
namespace jobs=engine::graphics::shader_jobs;
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Shader generation failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check((x),__LINE__)

void Exercise() {
    constexpr unsigned sync=74;
    float world[16],view[16],expected[16],out[16]{};
    engine::math::Matrix_Translation(world,1,2,3);
    engine::math::Matrix_Translation(view,7,8,9);
    engine::math::Matrix_Multiply(expected,world,view);
    const jobs::Request product{jobs::Op::Product,world,view};
    auto unexpected=[] { std::abort(); };
    auto capture=[&] {
        jobs::Frame frame(sync);
        CHECK(jobs::active==&frame && !frame.Resolve(product,out,unexpected));
    };
    auto empty=[] {
        CHECK(!jobs::Queue().Result() && !jobs::Queue().Dispatch());
    };

    // A mode pop can occur between frame extraction and the next update.
    capture();
    jobs::Reset();
    empty();

    // A mode change inside the dispatched update must invalidate its
    // result and allow the old Update destructor to run after the drain.
    capture();
    {
        jobs::Update update;
        jobs::Reset();
        empty();
    }
    empty();

    // Prove the setting is active. Poll the published job before reading
    // its result so a slow machine cannot turn a cache hit into a miss.
    capture();
    {
        jobs::Update update;
        const auto deadline=GetTickCount64()+3000;
        while (!jobs::Queue().Result() && GetTickCount64()<deadline) SwitchToThread();
        CHECK(jobs::Queue().Result() && jobs::Queue().Result()->source==sync);
    }
    {
        jobs::Frame outer(sync);
        CHECK(outer.Resolve(product,out,unexpected) && !std::memcmp(out,expected,sizeof out));
        jobs::Scene submitted(&outer);
        float rows[12]={1,0,0,0,0,1,0,2,0,0,1,3};
        for (unsigned i=0;i<32;++i) {
            rows[3]=float(i);
            submitted.Capture(&outer,rows);
        }
        submitted.Submit(&outer,view,world);
        {
            jobs::Frame nested(sync);
            jobs::Scene writing(&nested);
            writing.Capture(&nested,rows);
            jobs::Reset();
            CHECK(jobs::active==&nested && jobs::scene==&writing);
            CHECK(!nested.Resolve(product,out,unexpected));
            writing.Capture(&nested,rows);
            writing.Submit(&nested,view,world);
            // A reset cannot recycle either outer scope's live lease.
            jobs::Mesh_Queue::Lease third;
            CHECK(!third.Acquire(jobs::Mesh_Jobs()));
            empty();
        }
        CHECK(jobs::active==&outer && jobs::scene==&submitted);
        CHECK(!outer.Resolve(product,out,unexpected));
        CHECK(!submitted.Resolve(product,out,unexpected));
    }
    CHECK(!jobs::active && !jobs::scene);
    empty();
    // The cancelled Frame destructor must not reseal its inputs. Even an
    // identical sync and matrix pair in the next mode starts with no hit.
    capture();
    CHECK(jobs::Queue().Dispatch());
    jobs::Reset();
    empty();
    jobs::Mesh_Queue::Lease a,b;
    auto* first=a.Acquire(jobs::Mesh_Jobs());
    auto* second=b.Acquire(jobs::Mesh_Jobs());
    CHECK(first && second && !first->count && !second->count && !first->data && !second->data);
}
}

int main() {
    auto& session=engine::development::Current();
    session.Enabled=session.Background=true;
    CHECK(SetEnvironmentVariableA("EAW_FORK_WORKERS","1"));
    CHECK(SetEnvironmentVariableA("EAW_FORK_SHADER_PACKETS","1"));
    Exercise();
    std::puts("Passed shader generation cancellation, nested scene leases and fresh reuse");
}
