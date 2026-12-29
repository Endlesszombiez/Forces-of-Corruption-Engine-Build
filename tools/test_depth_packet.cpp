// Standalone x64 differential test. Link render/task_sort.cpp with /O2 /Ob1.
#include "game/render/depth_packet.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <random>
#include <vector>

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }

namespace {
using namespace engine::graphics;
using engine::jobs::Snapshot_Work;
struct Entry { unsigned char pad[0x28]; float Distance; };
static_assert(offsetof(Entry,Distance)==0x28);
struct Gated {
    HANDLE started, release;
    DWORD worker;
    void Prepare() noexcept {
        worker = GetCurrentThreadId();
        SetEvent(started);
        WaitForSingleObject(release, 3000);
    }
};

int Run() {
    // The owner must not block on Poll, resubmit or modify in-flight input.
    HANDLE started = CreateEventW(nullptr,TRUE,FALSE,nullptr);
    HANDLE release = CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if (!started || !release) return 1;
    {
        Snapshot_Work<Gated> work;
        *work.Input() = {started,release,0};
        if (!work.Submit() || work.Input() || work.Submit() ||
            WaitForSingleObject(started,3000) || work.Poll()) return 2;
        SetEvent(release);
        const auto deadline = GetTickCount64()+3000;
        while (!work.Poll() && GetTickCount64()<deadline) Sleep(1);
        if (!work.Poll() || work.Poll()->worker == GetCurrentThreadId()) return 3;
    }
    {
        using Queue = engine::jobs::Snapshot_Queue<Gated,2>;
        Queue queue;
        ResetEvent(started);
        ResetEvent(release);
        {
            Queue::Lease slow;
            auto* p = slow.Acquire(queue);
            if (!p || slow.Acquire(queue)) return 14;
            *p = {started,release,0};
            if (!slow.Submit() || WaitForSingleObject(started,3000)) return 15;
        }
        // An abandoned packet stays isolated. The second slot is usable.
        Queue::Lease other, nested;
        if (!other.Acquire(queue) || nested.Acquire(queue)) return 16;
        SetEvent(release);
        queue.Reset();
        if (other.Poll() || !nested.Acquire(queue)) return 17;
        Queue::Lease full;
        if (full.Acquire(queue)) return 18;
    }
    {
        using Queue = engine::jobs::Snapshot_Queue<Depth_Packet,2>;
        Queue queue;
        for (int i=1;i<=2000;++i) {
            Queue::Lease lease;
            auto* packet=lease.Acquire(queue);
            if (!packet || lease.Poll()) return 19;
            auto& batch=packet->batches[i%2];
            if (!batch.Allocate(256+i%201) || packet->batches[1-i%2].Allocate(0)) return 20;
            for (unsigned j=0;j<batch.count;++j) batch.points[j] = {float(i),0,0};
            if (!lease.Submit()) return 21;
            const auto deadline=GetTickCount64()+3000;
            while (!lease.Poll() && GetTickCount64()<deadline) SwitchToThread();
            const auto* result=lease.Poll();
            if (!result || !result->batches[i%2].valid || result->batches[1-i%2].valid ||
                result->batches[i%2].keys[0].Key!=float(i*i)) return 22;
            if (i%37==0) {
                queue.Reset();
                if (lease.Poll()) return 23;
            }
        }
    }
    CloseHandle(started);
    CloseHandle(release);
    std::mt19937 random(411);
    unsigned cases=0, tasks=0;
    for (unsigned fp : {0u,0x8040u,0x2000u,0x4000u,0x6000u}) {
        _mm_setcsr((_mm_getcsr() & ~0xe040u) | fp);
        for (bool projected : {false,true}) {
            for (unsigned n : {1u,31u,32u,33u,40u,41u,63u,64u,129u,1024u,65536u}) {
                Snapshot_Work<Depth_Packet> work;
                auto& packet = *work.Input();
                packet.view = {3.2f, -8.31f, 1.5f, projected, {0.3f,1.2f,-0.75f,0.01f}};
                struct Reference {
                    std::vector<Entry> entries;
                    std::vector<Entry*> live, expected;
                    std::vector<void*> result;
                } refs[2];
                for (int j=0;j<2;++j) {
                    auto& batch = packet.batches[j];
                    auto& ref = refs[j];
                    if (batch.Allocate(0) || batch.Allocate(65537) || !batch.Allocate(n)) return 4;
                    ref.entries.resize(n);
                    ref.result.resize(n);
                    for (unsigned i=0;i<n;++i) {
                        float* p = batch.points[i].xyz;
                        for (unsigned k=0;k<3;++k) p[k]=j ? float(random()%7) : 5.5f;
                        const auto& v=packet.view;
                        const float dx=p[0]-v.x,dy=p[1]-v.y,dz=p[2]-v.z;
                        ref.entries[i].Distance = projected ?
                            -((p[1]*v.plane[1]+v.plane[0]*p[0])+(p[2]*v.plane[2]+v.plane[3])) :
                            (dy*dy+dx*dx)+dz*dz;
                        ref.live.push_back(&ref.entries[i]);
                    }
                    ref.expected = ref.live;
                }
                if (!work.Submit()) return 5;
                for (auto& ref: refs)
                    Sort_Descending_Objects(ref.expected.data(),ref.expected.data()+n,n);
                const auto deadline = GetTickCount64()+3000;
                while (!work.Poll() && GetTickCount64()<deadline) Sleep(1);
                if (!work.Poll()) return 6;
                for (int j=0;j<2;++j) {
                    const auto& batch=work.Poll()->batches[j];
                    auto& ref=refs[j];
                    if (!batch.Resolve(ref.live.data(),n,ref.result.data()) ||
                        std::memcmp(ref.result.data(),ref.expected.data(),n*sizeof(void*))) return 7;
                    if (batch.Resolve(ref.live.data(),n-1,ref.result.data())) return 8;
                    ref.entries.back().Distance+=1.f;
                    ref.result[0]=nullptr;
                    if (batch.Resolve(ref.live.data(),n,ref.result.data()) || ref.result[0]) return 9;
                    ++cases;
                    tasks+=n;
                }
            }
        }
    }
    for (int i=0;i<1000;++i) {
        Snapshot_Work<Depth_Packet> work;
        auto& batch=work.Input()->batches[0];
        if (!batch.Allocate(128)) return 10;
        std::memset(batch.points.get(),0,128*sizeof(*batch.points.get()));
        if (!work.Submit()) return 11;
        // Leave scope immediately with outstanding work.
    }
    Depth_Packet bad{};
    if (!bad.batches[0].Allocate(1)) return 12;
    bad.batches[0].points[0]={NAN,0,0};
    bad.Prepare();
    if (bad.batches[0].valid) return 13;
    std::printf("Passed %u batches, %u entries, 1000 early exits, 2000 queue reuses\n",cases,tasks);
    return 0;
}
}
int main() {
    const auto original = _mm_getcsr();
    const int result = Run();
    _mm_setcsr(original);
    return result;
}
