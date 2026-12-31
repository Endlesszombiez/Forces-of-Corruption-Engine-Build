#pragma once
#include "device.hpp"
#include <chrono>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <wrl/client.h>
#include <xmmintrin.h>

namespace engine::graphics::submission {
// The owner resolves materials and updates the legacy caches. A draw holds
// only COM references and copied values. No task survives its callback.
struct Bindings {
    Microsoft::WRL::ComPtr<IDirect3DIndexBuffer9> indices;
    Microsoft::WRL::ComPtr<IDirect3DVertexBuffer9> stream;
    Microsoft::WRL::ComPtr<IDirect3DVertexDeclaration9> declaration;
    bool change_indices=false,change_stream=false;
    bool external=false; // A full-scene command already owns its bindings.
    unsigned stride;
};

// ACT-only views of the two physical cache writes. The native flush
// resets dirty ranges but leaves these values intact. No further cache
// calls or resource acquisitions may intervene before copying into the
// tape, even on the fallback after a failed skin or compact allocation.
struct Frame_Bindings : Bindings {
    const float *low=nullptr,*high=nullptr;
    void Upload(unsigned first,const float* data,unsigned) noexcept {
        (first ? high : low)=data;
    }
    void Pack(std::byte* destination,unsigned prefix,unsigned suffix) const noexcept {
        if (prefix) std::memcpy(destination,low,16*prefix);
        if (suffix) std::memcpy(destination+16*prefix,high,16*suffix);
    }
};

struct Draw : Bindings {
    unsigned vertices, triangles;
    unsigned low, high_first, high_count;
    float constants[255*4];

    void Begin() noexcept {
        external=change_indices=change_stream=false;
        low=high_count=0;
    }
    void Upload(unsigned first,const float* data,unsigned count) noexcept {
        if (first==0) low=count;
        else { high_first=first; high_count=count; }
        std::memcpy(constants+4*first,data,16*count);
    }
    template<class DeviceType>
    unsigned Execute(DeviceType* device) const noexcept {
        unsigned errors=0;
        if (change_indices) errors+=FAILED(device->SetIndices(indices.Get()));
        if (change_stream) errors+=FAILED(device->SetStreamSource(0,stream.Get(),0,stride));
        errors+=FAILED(device->SetVertexDeclaration(declaration.Get()));
        if (low) errors+=FAILED(device->SetVertexShaderConstantF(0,constants,low));
        if (high_count) errors+=FAILED(device->SetVertexShaderConstantF(high_first,constants+4*high_first,high_count));
        errors+=FAILED(device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,vertices,0,triangles));
        return errors;
    }
    void Retire() noexcept {
        declaration.Reset();
        stream.Reset();
        indices.Reset();
    }
};

using Clock=std::chrono::steady_clock;
inline long long Ns(Clock::duration time) noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(time).count();
}
enum class Barrier { Device, Binding, Pixel, Pass, Count };
struct Metrics {
    unsigned reasons[unsigned(Barrier::Count)]{}, bypassed=0, reclaimed=0;
    unsigned draws=0, worker_draws=0, batches=0, fences=0, errors=0;
    long long worker=0, wait=0, overlap=0;
};
enum class Mode { Off, Inline, Worker };
inline thread_local Mode mode=Mode::Off;
inline thread_local Metrics metrics;
inline thread_local Draw* recording=nullptr;
inline thread_local Frame_Bindings* frame=nullptr;
inline Bindings* Recording() noexcept { return frame ? static_cast<Bindings*>(frame) : recording; }
inline bool Capture_Upload(unsigned first,const float* data,unsigned count) noexcept {
    if (frame) frame->Upload(first,data,count);
    else if (recording) recording->Upload(first,data,count);
    else return false;
    return true;
}
inline thread_local bool has_next=false;

// A shader which requires immediate device state on every item cannot
// accumulate a batch. Abandon capture for that pass after four such drains.
// Never share this decision across passes, materials or scenes.
struct Pass_Budget {
    unsigned first_fence=metrics.fences;
    unsigned first_draw=metrics.draws;
    bool Exhausted() const noexcept {
        const unsigned fences=metrics.fences-first_fence;
        return fences>=4 && metrics.draws-first_draw==fences;
    }
};

// Only one batch can execute at once. While it runs the owner can record
// the following batch. Never cancel a submitted draw, including on unwind.
template<class DeviceType, unsigned Size=8, bool Reclaim=true>
class Stream {
    enum class Phase { Idle, Offered, Running, Complete };
    struct Batch {
        std::atomic<bool> scheduled{false};
        std::atomic<Phase> phase{Phase::Idle};
        Draw commands[Size];
        unsigned count=0, controls=0, errors=0;
        DeviceType* target=nullptr;
        Clock::time_point start{}, end{};
        void Execute() noexcept {
            errors=0;
            for (unsigned i=0;i<count;++i) errors+=commands[i].Execute(target);
        }
        void Retire(Metrics& m) noexcept {
            m.draws+=count;
            m.errors+=errors;
            for (unsigned i=0;i<count;++i) commands[i].Retire();
            count=0;
            target=nullptr;
        }
    } batches[2];
    unsigned next=0;
    bool busy=false;
    PTP_WORK work=nullptr;
    static void CALLBACK Run(PTP_CALLBACK_INSTANCE,void* p,PTP_WORK) noexcept {
        auto& batch=*static_cast<Batch*>(p);
        // A late callback can claim a newer offer. It must perform the
        // claim before reading any payload, including the device pointer.
        batch.scheduled.exchange(false,std::memory_order_acq_rel);
        auto expected=Phase::Offered;
        if (!batch.phase.compare_exchange_strong(expected,Phase::Running,std::memory_order_acquire)) return;
        auto saved=_mm_getcsr();
        _mm_setcsr(batch.controls);
        batch.start=Clock::now();
        batch.Execute();
        batch.end=Clock::now();
        _mm_setcsr(saved);
        batch.phase.store(Phase::Complete,std::memory_order_release);
    }
    void Join() noexcept {
        if (!busy) return;
        auto& batch=batches[1-next];
        busy=false;
        if constexpr (Reclaim) {
            // There is no useful overlap left at a fence. Exactly one
            // caller wins this transition, so no draw is skipped or retried.
            auto expected=Phase::Offered;
            if (batch.phase.compare_exchange_strong(expected,Phase::Idle,std::memory_order_acquire)) {
                ++metrics.reclaimed;
                Local(batch);
                return;
            }
        }
        const auto start=Clock::now();
        if (batch.phase.load(std::memory_order_acquire)!=Phase::Complete) {
            WaitForThreadpoolWorkCallbacks(work,FALSE);
            metrics.wait+=Ns(Clock::now()-start);
        }
        metrics.worker+=Ns(batch.end-batch.start);
        if (start>batch.start) metrics.overlap+=Ns((start<batch.end ? start : batch.end)-batch.start);
        ++metrics.batches;
        metrics.worker_draws+=batch.count;
        batch.Retire(metrics);
    }
    void Local(Batch& batch) noexcept {
        batch.Execute();
        batch.Retire(metrics);
    }
public:
    Stream()=default;
    Stream(const Stream&)=delete;
    ~Stream() { Close(); }
    Draw& Begin(DeviceType* device) noexcept {
        auto& batch=batches[next];
        batch.target=device;
        auto& draw=batch.commands[batch.count];
        draw.Begin();
        return draw;
    }
    void Commit(bool allow_worker=true) noexcept {
        auto& batch=batches[next];
        if (++batch.count<Size) return;
        Join();
        batch.controls=_mm_getcsr();
        if (allow_worker && mode==Mode::Worker && !metrics.errors && (batch.controls&_MM_MASK_MASK)==_MM_MASK_MASK) {
            auto& handle=handles[next];
            if (!handle) handle=CreateThreadpoolWork(Run,&batch,nullptr);
            if (handle) {
                work=handle;
                next=1-next;
                busy=true;
                batch.phase.store(Phase::Offered,std::memory_order_release);
                // Keep at most one unclaimed wakeup for this slot. If the
                // old one has already cleared scheduled it can race the new
                // callback, but only one can change Offered to Running.
                if (!batch.scheduled.exchange(true,std::memory_order_acq_rel))
                    SubmitThreadpoolWork(work);
                return;
            }
        }
        Local(batch);
    }
    void Fence(Barrier cause=Barrier::Device) noexcept {
        auto& batch=batches[next];
        if (!busy && !batch.count) return;
        ++metrics.fences;
        ++metrics.reasons[unsigned(cause)];
        Join();
        if (batch.count) Local(batch);
    }
    void Close() noexcept {
        Fence();
        // Fence retired every command. An unclaimed wakeup can still
        // touch the two atomics, so drain callbacks before freeing storage.
        for (unsigned i=0;i<2;++i) {
            auto& handle=handles[i];
            if (!handle) continue;
            WaitForThreadpoolWorkCallbacks(handle,TRUE);
            CloseThreadpoolWork(handle);
            handle=nullptr;
            batches[i].scheduled.store(false,std::memory_order_relaxed);
        }
    }
private:
    PTP_WORK handles[2]{};
};

using Queue=Stream<IDirect3DDevice9>;
inline thread_local Queue* active=nullptr;
inline thread_local unsigned generation=0;
inline std::unique_ptr<Queue>& Storage() noexcept {
    static thread_local std::unique_ptr<Queue> queue;
    return queue;
}
inline thread_local IDirect3DDevice9* target=nullptr;
inline void Fence(Barrier cause=Barrier::Device) noexcept {
    if (!active) return;
    active->Fence(cause);
}
inline void Stop() noexcept {
    ++generation;
    if (active) active->Fence();
    active=nullptr;
    target=nullptr;
    Storage().reset();
}
inline void Report() noexcept {
    if (mode==Mode::Off) return;
    auto& m=metrics;
    if (m.draws) std::fprintf(stderr,
        "Fork mesh fences device=%u binding=%u pixel=%u pass=%u bypassed=%u reclaimed=%u\n",
        m.reasons[0],m.reasons[1],m.reasons[2],m.reasons[3],m.bypassed,m.reclaimed);
    if (m.draws) std::fprintf(stderr,
        "Fork submission draws=%u worker_draws=%u batches=%u fences=%u errors=%u work=%lld overlap=%lld wait=%lld\n",
        m.draws,m.worker_draws,m.batches,m.fences,m.errors,m.worker,m.overlap,m.wait);
    // The immediate path discarded these HRESULTs. Do not retry or
    // duplicate failed work. Retire this experiment on the first failure.
    if (m.errors) mode=Mode::Off;
    m={};
}
}
