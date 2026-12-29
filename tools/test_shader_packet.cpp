// MSVC x64 /O2 /Ob1 /Gy /link /OPT:REF with matrix_math.cpp and irradiance.cpp.
#include "game/render/mesh_packet.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <cstdlib>
// Any accidental lookup of the live graphics state fails the standalone test.
namespace engine::graphics {
struct Transform_State;
Transform_State& Transforms() { std::abort(); }
std::byte* Lighting_Storage() noexcept { std::abort(); }
std::uint8_t* Inverse_Basis_Dirty_Field() noexcept { std::abort(); }
bool Enhanced_Lighting() { std::abort(); }
unsigned Reduced_Graphics() { std::abort(); }
}
namespace leaf { void* Get_Lazy_Inverse_Matrix() { std::abort(); } }
#include <random>
namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }
namespace {
using namespace engine;
using namespace engine::graphics;
using namespace shader_jobs;

const Packet* Wait(Pipeline& pipeline) {
    const auto deadline=GetTickCount64()+3000;
    while (!pipeline.Result() && GetTickCount64()<deadline) SwitchToThread();
    return pipeline.Result();
}
int Check() {
    Pipeline pipeline;
    std::mt19937 random(2347);
    unsigned checked=0;
    for (unsigned controls : {0u,0x8040u,0x2000u,0x4000u,0x6000u}) {
        _mm_setcsr((_mm_getcsr() & ~0xe040u) | controls);
        for (unsigned tick=1;tick<=200;++tick) {
            auto* p=pipeline.Begin(tick);
            if (!p) return 1;
            float x[34], y[16];
            for (float& v:x) v=(int(random()%2001)-1000)*0.012f;
            for (float& v:y) v=(int(random()%2001)-1000)*0.001f;
            const Request requests[]={{Op::Inverse,x},{Op::Product,x,y},
                {Op::Irradiance,x},{Op::Combined,x}};
            for (auto r:requests) {
                p->Add(r,r.Hash());
                p->Add(r,r.Hash());
            }
            if (p->count!=4) return 2;
            pipeline.Seal();
            if (!pipeline.Dispatch() || pipeline.Dispatch()) return 3;
            auto* done=Wait(pipeline);
            if (!done || done->source!=tick || done->controls!=Controls()) return 4;
            for (auto r:requests) {
                float expected[75]{};
                bool valid=true;
                _mm_setcsr(done->controls);
                switch(r.op) {
                case Op::Inverse: valid=math::Matrix_Inverse(expected,nullptr,x)!=nullptr; break;
                case Op::Product: math::Matrix_Multiply(expected,x,y); break;
                case Op::Irradiance: Store_Matrices(x,expected); break;
                case Op::Combined:
                    std::memcpy(expected,x,27*sizeof(float));
                    Accumulate_SH_Irradiance(expected,x+27,x+30,x[33]);
                    Store_Matrices(expected,expected+27);
                    break;
                default: return 5;
                }
                const unsigned flags=_mm_getcsr()&_MM_EXCEPT_MASK;
                const Record* answer=done->Find(r,r.Hash());
                if (!answer || answer->valid!=valid || answer->exceptions!=flags ||
                    (valid && std::memcmp(answer->output,expected,r.Output_Size()))) return 6;
                ++checked;
            }
            // Deliberate hash collisions in a nonsampled element of either input.
            y[3]+=1.f;
            if (done->Find(requests[1],requests[1].Hash())) return 7;
            x[2]*=-1.f;
            for (auto r:requests) if (done->Find(r,r.Hash())) return 8;
            if (tick%25==0) {
                pipeline.Reset();
                if (pipeline.Result() || pipeline.Dispatch()) return 9;
            }
        }
    }
    for (unsigned i=0;i<1000;++i) {
        jobs::Snapshot_Work<Mesh_Packet> job;
        auto* mesh=job.Input();
        float rows[12]={1,0,0,float(i),0,1,0,-2,0,0,1,7};
        float world[16],view[16],projection[16],wv[16],clip[16],inverse[16];
        math::Matrix_Translation(world,float(i),-2,7);
        math::Matrix_Translation(view,3,1,-5);
        math::Matrix_Perspective_Fov_LH(projection,0.82f,1.6f,1,1000);
        math::Matrix_Multiply(wv,world,view);
        math::Matrix_Multiply(clip,wv,projection);
        math::Matrix_Inverse(inverse,nullptr,world);
        mesh->Capture(rows);
        mesh->Capture(rows);
        mesh->Camera(view,projection);
        rows[3]+=15; // The producer no longer owns the renderable.
        if (mesh->count!=1 || !job.Submit()) return 18;
        const auto deadline=GetTickCount64()+3000;
        while (!job.Poll() && GetTickCount64()<deadline) SwitchToThread();
        if (!job.Poll()) return 19;
        const auto* done=job.Poll();
        unsigned flags=0;
        auto same=[](const void* a,const void* b){return a && !std::memcmp(a,b,64);};
        if (!same(done->Lookup({Op::Inverse,world},flags),inverse) ||
            !same(done->Lookup({Op::Product,world,view},flags),wv) ||
            !same(done->Lookup({Op::Product,wv,projection},flags),clip)) return 20;
        world[3]=1;
        projection[2]=1;
        if (done->Lookup({Op::Inverse,world},flags) ||
            done->Lookup({Op::Product,world,view},flags) ||
            done->Lookup({Op::Product,wv,projection},flags)) return 21;
        const unsigned original=_mm_getcsr();
        _mm_setcsr(original^0x2000u);
        if (done->Lookup({Op::Product,done->data->poses[0].world,view},flags)) return 22;
        _mm_setcsr(original);
        checked+=3;
    }
    // A failed inverse cannot replace the original untouched destination.
    float singular[16]{};
    Request zero{Op::Inverse,singular};
    auto* p=pipeline.Begin(99);
    if (!p) return 10;
    p->Add(zero,zero.Hash());
    pipeline.Seal();
    if (!pipeline.Dispatch() || !Wait(pipeline)) return 11;
    auto* invalid=pipeline.Result()->Find(zero,zero.Hash());
    if (!invalid || invalid->valid) return 12;
    // More input than the bounded speculative table can accept. Recycle
    // only after publication and drain outstanding callbacks on reset.
    for (unsigned n=0;n<40;++n) {
        auto* full=pipeline.Begin(n);
        if (!full) return 13;
        for (unsigned i=0;i<16384;++i) {
            singular[0]=float(i);
            full->Add(zero,zero.Hash());
        }
        if (full->count!=Packet::Limit) return 14;
        pipeline.Seal();
        if (!pipeline.Dispatch()) return 15;
        if (!pipeline.Begin(n+1)) return 16;
        pipeline.Reset();
        if (pipeline.Result()) return 17;
    }
    std::printf("Passed %u exact results, singular inverse, collisions and 40 saturated resets\n",checked);
    return 0;
}
}
int main(){
    const auto saved=_mm_getcsr();
    const int result=Check();
    _mm_setcsr(saved);
    return result;
}
