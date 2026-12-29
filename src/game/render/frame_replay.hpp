#pragma once
// Included by device.cpp only. The owner drives the queue and reclaims
// resource references. One graphics thread consumes complete scenes.
#include "frame_consumer.hpp"
#include "frame_state.hpp"
#include "frame_handoff.hpp"
#include "frame_device.hpp"
#include "frame_upload.hpp"
#include "frame_time.hpp"
#include "frame_metrics.hpp"
#include <cstdio>
#include <exception>
#include "game/application/campaign_session.hpp"
#include <wrl/client.h>

namespace engine::graphics::frames {
namespace {
using Microsoft::WRL::ComPtr;
struct Slot {
    Tape tape;
    ComPtr<IDirect3DQuery9> done;
    bool busy=false,issued=false;
    HRESULT Poll(DWORD flags) noexcept {
        if (!busy) return S_OK;
        return issued ? done->GetData(nullptr,0,flags) : E_FAIL;
    }
};
struct Channel {
    IDirect3DDevice9* real=nullptr;
    bool worker=false,armed=false,failed=false,inside=false;
    // Remains set after a recording barrier until the outer ACQ producer
    // closes. A prefix flush can leave the native scene open.
    bool producing=false;
    unsigned frame=0,tick=0,owner=0;
    unsigned submitted=0,reclaimed=0,peak=0,cancelled=0;
    void Release(Slot& slot,bool lost=false) noexcept {
        if (slot.busy) {
            if (lost) ++cancelled;
            else ++reclaimed;
            slot.busy=false;
        }
        slot.tape.Clear();
    }
    HRESULT fault=S_OK;
    std::exception_ptr exception;
    void Fail(const Tape::Result& result) noexcept {
        failed=true;
        fault=FAILED(result.lost) ? result.lost : result.failure;
    }
    unsigned long long serial=0,generation=0;
    bool (*baseline)(Tape&,IDirect3DDevice9*) noexcept=Capture_State;
    long long tick_start=0,tick_fence=0,join_ns=0;
    bool joined=false;
    Slot slots[3];
    Consumer consumer;
    Slot* current=nullptr;
    void Retire(Slot& slot) noexcept {
        slot.busy=true;
        ++submitted;
        const auto outstanding=submitted-reclaimed-cancelled;
        if (outstanding>peak) peak=outstanding;
        const auto issue=slot.done->Issue(D3DISSUE_END);
        slot.issued=issue==S_OK;
        if (issue==D3DERR_DEVICELOST || issue==D3DERR_DEVICENOTRESET) fault=issue;
        if (!slot.issued) {
            failed=true;
            std::fprintf(stderr,"Fork fallback sync=%u reason=gpu_fence_failed\n",slot.tape.frame);
        }
    }
    void Stop() noexcept {
        consumer.Stop();
        Clear_Shadow();
        for (auto& s:slots) {
            if (s.busy && s.done) {
                // An unissued query can still report an old S_OK. Reissue
                // before polling, quarantine the slot on unproven completion.
                if (!s.issued) s.issued=s.done->Issue(D3DISSUE_END)==S_OK;
                const auto until=GetTickCount64()+2000;
                auto hr=s.Poll(D3DGETDATA_FLUSH);
                while (hr==S_FALSE && GetTickCount64()<until) {
                    Sleep(1);
                    hr=s.Poll(D3DGETDATA_FLUSH);
                }
                if (hr!=S_OK) {
                    failed=true;
                    const bool lost=hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET;
                    std::fprintf(stderr,"Fork fallback sync=%u reason=%s\n",s.tape.frame,
                        lost ? "gpu_drain_device_lost" : hr==S_FALSE ? "gpu_drain_timeout" : "gpu_drain_error");
                    if (!lost) continue;
                    Release(s,true);
                }
            }
            Release(s);
            s.done.Reset();
        }
        if (submitted) {
            const auto unresolved=submitted-reclaimed-cancelled;
            std::fprintf(stderr,"Fork retirement generation=%llu submitted=%u reclaimed=%u cancelled=%u peak=%u unresolved=%u owner=%u\n",
                generation,submitted,reclaimed,cancelled,peak,unresolved,owner);
            if (!unresolved) submitted=reclaimed=cancelled=peak=0;
        }
        ++generation;
        armed=false;
        current=nullptr;
        capturing=nullptr;
        awaiting=false;
    }
};
Channel channel;
}
bool Enabled() noexcept { return channel.real && channel.owner==GetCurrentThreadId(); }
HRESULT Consume_Failure() noexcept { return std::exchange(channel.fault,S_OK); }
HRESULT Check_Submission(HRESULT status) noexcept {
    // A capacity or API barrier may have executed a staged upload on the
    // owner. Pooled unlock runs in a destructor that cannot propagate its
    // HRESULT. Latch the fault for the same recovery gate as worker errors.
    if (FAILED(status) && Enabled()) {
        auto& q=channel;
        q.failed=true;
        if (SUCCEEDED(q.fault) || status==D3DERR_DEVICELOST || status==D3DERR_DEVICENOTRESET)
            q.fault=status;
        std::fprintf(stderr,"Fork replay failure sync=%u submission=%ld\n",q.frame,static_cast<long>(status));
    }
    return status;
}
void Check_Completion() {
    if (channel.exception) std::rethrow_exception(std::exchange(channel.exception,{}));
}
IDirect3DDevice9* Native_Device() noexcept { return channel.real; }
IDirect3DDevice9* Attach(IDirect3DDevice9* real,bool worker) noexcept {
    auto& q=channel;
    for (auto& slot:q.slots) if (slot.busy) {
        std::fputs("Fork fallback sync=0 reason=gpu_drain_quarantine\n",stderr);
        return real;
    }
    auto* wrapped=Wrap(real);
    if (!wrapped) {
        std::fputs("Fork fallback sync=0 reason=proxy_allocation\n",stderr);
        return real;
    }
    q.real=real;
    q.producing=false;
    ++q.generation;
    q.owner=GetCurrentThreadId();
    q.fault=S_OK;
    q.worker=worker;
    q.failed=false;
    return wrapped;
}
bool Drain(const char* why) noexcept {
    auto& q=channel;
    if (!q.real) return true;
    if (!Enabled() || q.producing || capturing || Has_Open_Uploads()) return false;
    Complete(why);
    q.Stop();
    for (const auto& s:q.slots) if (s.busy) return false;
    return true;
}
void Detach() noexcept {
    if (!Enabled()) return;
    Drain("release");
    channel.real=nullptr;
}
// A legacy splash or loading draw can enter without Capture::Arm.
// Finish the previous backbuffer before any device test, bind or Clear.
// Do not allow a draw to reenter from a Present or recovery callback.
bool Before_Frame() noexcept {
    if (!Enabled()) return true;
    if (channel.inside || channel.producing || capturing || Has_Open_Uploads()) return false;
    if (awaiting) Complete("legacy_begin");
    return !channel.exception && !awaiting;
}
bool Before_Display_Change() noexcept {
    if (!channel.real) return true;
    if (!Enabled() || channel.inside || channel.producing || capturing || Has_Open_Uploads()) return false;
    if (awaiting) Complete("display_change");
    return !awaiting && !channel.exception;
}
void Arm(bool eligible,unsigned frame) noexcept {
    auto& q=channel;
    if (!Enabled()) return;
    if (!eligible) q.producing=false;
    Complete("next_frame");
    q.armed=eligible && !q.failed;
    q.frame=frame;
}
void Begin() noexcept {
    auto& q=channel;
    if (!q.armed || !Enabled()) return;
    q.armed=false;
    const auto fallback=[&](const char* reason) {
        std::fprintf(stderr,"Fork fallback sync=%u reason=%s\n",q.frame,reason);
    };
    if (capturing || awaiting || q.current || q.inside || Has_Open_Uploads()) return fallback("nested");
    if ((_mm_getcsr()&_MM_MASK_MASK)!=_MM_MASK_MASK) return fallback("fp_environment");
    if (q.worker && !q.consumer.Start()) return fallback("worker_creation");
    for (auto& slot:q.slots) {
        const auto poll=slot.Poll(0);
        if (poll==S_FALSE) continue;
        if (poll!=S_OK) {
            q.failed=true;
            return fallback("gpu_fence_poll");
        }
        q.Release(slot);
        if (!slot.done && FAILED(q.real->CreateQuery(D3DQUERYTYPE_EVENT,&slot.done))) return fallback("gpu_event");
        auto& tape=slot.tape;
        if (!tape.Init(16u*1024*1024)) return fallback("arena");
        tape.controls=_mm_getcsr();
        tape.serial=++q.serial;
        tape.producer=GetCurrentThreadId();
        tape.frame=q.frame;
        tape.device=q.real;
        tape.generation=q.generation;
        const auto started=Stamp();
        if (!q.baseline(tape,q.real)) {
            tape.Clear();
            return fallback("device_state");
        }
        tape.baseline=Stamp()-started;
        q.current=&slot;
        q.producing=true;
        capturing=&tape;
        return;
    }
    fallback("gpu_backpressure");
}
long long Publication_Time() noexcept {
    return awaiting ? channel.current->tape.queued : 0;
}
bool Ready(unsigned milliseconds) noexcept {
    // Only spend time that ACT would have slept. If a tick is due, SL
    // retains control and the packet continues independently.
    return awaiting && channel.consumer.Ready(milliseconds);
}
bool Seal() noexcept {
    auto& q=channel;
    q.armed=false;
    q.producing=false;
    if (!capturing) return false;
    if (Has_Open_Uploads() || !capturing->draws) {
        Barrier(Has_Open_Uploads() ? "open_dynamic_upload" : "empty");
        return false;
    }
    if (capturing->malformed || capturing->begins!=1 || capturing->ends!=1) {
        Barrier("unbalanced_scene");
        return false;
    }
    capturing->queued=Stamp();
    capturing=nullptr;
    Clear_Shadow();
    q.joined=false;
    q.tick_start=q.tick_fence=0;
    awaiting=true;
    if (q.worker) q.consumer.Submit(q.current->tape);
    else {
        q.current->tape.Execute();
        Complete("inline");
    }
    return true;
}
void Synchronize(const char* reason) noexcept {
    auto& q=channel;
    if (capturing) {
        auto* tape=std::exchange(capturing,nullptr);
        std::fprintf(stderr,"Fork fallback sync=%u reason=%s\n",tape->frame,reason);
        // Flush the already-recorded prefix exactly once in original order.
        // Remaining callbacks execute directly. Never publish a partial pass.
        tape->Execute();
        Clear_Shadow();
        if (tape->result.errors) {
            q.Fail(tape->result);
            std::fprintf(stderr,"Fork replay failure sync=%u status=%ld\n",tape->frame,tape->result.failure);
        }
        q.Retire(*q.current);
        q.current=nullptr;
        return;
    }
    if (!awaiting || q.joined) return;
    // An API caller may hold a borrowed engine resource or read the pending
    // backbuffer. Never Present, reset ranges, run callbacks or recover here.
    if (q.tick_start && !q.tick_fence) q.tick_fence=Stamp();
    const auto join=Stamp();
    if (q.worker) q.consumer.Join_Frame();
    q.join_ns=Stamp()-join;
    q.joined=true;
    q.Retire(*q.current);
    const auto& result=q.current->tape.result;
    if (result.errors) q.Fail(result);
}
HRESULT Readback() noexcept {
    Barrier("backbuffer_read");
    return channel.fault;
}
void Complete(const char* reason) noexcept {
    Barrier(reason);
    if (!awaiting) return;
    auto& q=channel;
    const auto waited=q.join_ns;
    awaiting=false;
    auto& slot=*std::exchange(q.current,nullptr);
    auto& t=slot.tape;
    const auto r=t.result;
    const auto sync=t.frame,draws=t.draws,commands=t.count,producer=t.producer;
    const auto adopted=t.adopted,optional_used=t.optional_used;
    const auto bytes=t.used+adopted+optional_used,serial=t.serial;
    const auto meshes=t.meshes,legacy_meshes=t.legacy_meshes;
    const auto queued=t.queued,baseline=t.baseline;
    const auto generation=t.generation;
    const auto present_id=frame_metrics::Current_Id();
    unsigned inside=0;
    long long sample=0;
    if (q.tick_start && q.tick==sync+1u) {
        for (unsigned i=0;i<r.samples;++i) {
            const auto at=t.completed[i];
            if (at>q.tick_start && at<q.tick_fence) {
                if (!inside++) sample=at;
            }
        }
    }
    q.inside=true;
    // Only the original window thread may capture, Present, recover, change
    // statistics, run reloads or release deferred engine resources.
    HRESULT status=E_FAIL;
    try {
        status=Advance_Render_Frame_Time();
        frame_metrics::Finish();
        if (q.worker && status==S_OK) engine::application::Trace_Fork_Campaign_Loop("RenderReturned",true);
    } catch (...) {
        std::fprintf(stderr,"Fork replay failure sync=%u reason=completion_exception\n",sync);
        q.failed=true;
        q.exception=std::current_exception();
        frame_metrics::Finish();
    }
    q.inside=false;
    std::fprintf(stderr,"Fork replay sync=%u serial=%llu mode=%s draws=%u commands=%u bytes=%zu queued=%lld start=%lld first_draw=%lld last_draw=%lld end=%lld wait=%lld status=%ld errors=%u producer=%u consumer=%u inside=%u sample=%lld cpu=%llu generation=%llu baseline=%lld present_id=%u quads=%u moved=%u meshes=%u other_meshes=%u adopted=%zu billboards=%u worlds=%u rejected_worlds=%u tick_worlds=%u optional=%zu derived_worlds=%u\n",
        sync,serial,q.worker ? "worker" : "inline",draws,commands,bytes,queued,r.start,r.first,r.final,r.end,
        waited,static_cast<long>(status),r.errors,producer,r.thread,inside,sample,r.cycles,generation,baseline,present_id,r.quads,r.interpolated,meshes,legacy_meshes,adopted,r.billboards,r.world_draws,r.world_rejected,r.tick_worlds,optional_used,r.derived_worlds);
    if (r.errors) std::fprintf(stderr,"Fork replay failure sync=%u status=%ld\n",sync,r.failure);
}
void Tick_Begin(unsigned frame) noexcept {
    auto& q=channel;
    if (awaiting && (q.tick_start || q.current->tape.frame+1!=frame)) Complete("discontinuity");
    q.tick=frame;
    q.tick_fence=0;
    q.tick_start=Stamp();
}
void Tick_End() noexcept {
    auto& q=channel;
    const auto end=q.tick_fence ? q.tick_fence : Stamp();
    std::fprintf(stderr,"Fork tick interval sync=%u start=%lld end=%lld\n",q.tick,q.tick_start,end);
    // Freeze the AAY interval even if presentation is deferred through
    // later phases. Never join a slow consumer from a Step destructor.
    q.tick_fence=end;
}
}
