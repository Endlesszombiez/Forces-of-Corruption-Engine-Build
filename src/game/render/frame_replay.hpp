#pragma once
// Included by device.cpp only. The owner drives the queue and reclaims
// resource references. One graphics thread consumes complete scenes.
#include "frame_consumer.hpp"
#include "mesh_lifetime.hpp"
#include "core/vulkan_present.hpp"
#include "frame_state.hpp"
#include "frame_handoff.hpp"
#include "frame_device.hpp"
#include "frame_upload.hpp"
#include "frame_time.hpp"
#include "frame_metrics.hpp"
#include <cstdio>
#include <exception>
#include "game/application/campaign_session.hpp"
#include "game/application/development_session.hpp"
#include <wrl/client.h>

namespace engine::graphics::frames {
namespace {
using Microsoft::WRL::ComPtr;
// The captured bindings live in the source command arena. Slots retain
// only an owner-side lookup, valid through the last dependent GPU event.
struct Scene_Entry {
    frame_state_detail::Starting_State state;
    bool acquired=false;
    HRESULT operator()(IDirect3DDevice9* device) noexcept {
        const auto hr=state.Acquire(device);
        acquired=SUCCEEDED(hr);
        return hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET ? hr : S_OK;
    }
};
struct Scene_Sample {
    Tape::Slice slice;
    const frame_state_detail::Starting_State* entry;
    float alpha;
    HRESULT operator()(Tape::Playback& out,IDirect3DDevice9* d) const noexcept {
        if (!entry || !slice.first || !slice.last || slice.serial+1!=out.serial ||
            slice.generation!=out.generation || slice.frame!=out.frame ||
            slice.device!=d || d!=out.device) return D3DERR_INVALIDCALL;
        frame_state_detail::Starting_State return_to;
        auto hr=return_to.Acquire(d);
        if (FAILED(hr)) return hr;
        // A driver or unshadowed state change must not redirect this sample
        // into another window or detach an unrelated discardable depth buffer.
        if (!entry->Same_Output(return_to)) return D3DERR_INVALIDCALL;
        hr=entry->Apply(d);
        if (SUCCEEDED(hr)) hr=out.Resample(slice,alpha);
        if (slice.whole && SUCCEEDED(hr) && out.result.samples!=slice.draws) hr=D3DERR_INVALIDCALL;
        auto restored=return_to.Apply(d);
        if (SUCCEEDED(restored)) {
            frame_state_detail::Output_State actual;
            restored=actual.Read_Output(d,return_to.targets);
            if (SUCCEEDED(restored) && !return_to.Same_Output(actual)) restored=D3DERR_INVALIDCALL;
        }
        if (restored==D3DERR_DEVICELOST || restored==D3DERR_DEVICENOTRESET) return restored;
        out.result.body_applied=slice.whole && SUCCEEDED(hr) && SUCCEEDED(restored);
        return FAILED(hr) ? hr : restored;
    }
};
struct Slot {
    Tape tape;
    const Scene_Entry *entry=nullptr,*body_entry=nullptr;
    bool Saved() const noexcept { return entry && entry->acquired; }
    bool offscreen=false;
    ComPtr<IDirect3DQuery9> done;
    bool busy=false,issued=false;
    mesh_lifetime::Proof lifetime;
    bool Dependent() const noexcept { return tape.source || tape.view_source; }
    HRESULT Poll(DWORD flags) noexcept {
        if (!busy) return S_OK;
        const auto status=issued ? done->GetData(nullptr,0,flags) : E_FAIL;
        if (lifetime.id && status!=S_FALSE) {
            const auto retired=Stamp();
            if (status==S_OK && lifetime.Confirm(tape,GetCurrentThreadId(),retired))
                lifetime.Report(retired);
            lifetime={};
        }
        return status;
    }
};
struct Channel {
    IDirect3DDevice9* real=nullptr;
    bool worker=false,armed=false,failed=false,inside=false;
    // Lost event queries are cancelled only on confirmed device loss. They
    // suspend recording until the owner restores every registered resource.
    // Other failures remain sticky across reset.
    bool needs_restore=false;
    bool (*queue_lost)(IDirect3DDevice9*) noexcept=nullptr;
    bool terminal=false;
    bool Lost() noexcept {
        if (!terminal && real && queue_lost && queue_lost(real)) {
            terminal=failed=true;
            available=nullptr;
            fault=D3DERR_DEVICEREMOVED;
            std::fprintf(stderr,"Fork vk failure terminal generation=%llu owner=%u\n",generation,owner);
        }
        return terminal;
    }
    // Remains set after a recording barrier until the outer ACQ producer
    // closes. A prefix flush can leave the native scene open.
    bool producing=false;
    unsigned frame=0,tick=0,owner=0;
    unsigned submitted=0,reclaimed=0,peak=0,cancelled=0;
    Tape::Movie_Receipt movie;
    Slot* available=nullptr;
    void Pin_Available_View() noexcept {
        // Keep source data through GPU retirement, even if a later barrier
        // executes the captured prefix inline. Only proven ordered state runs may replay.
        current->tape.view_source=&available->tape;
        current->tape.view_open=true;
        available=nullptr;
    }
    bool Pinned(const Slot& candidate) const noexcept {
        for (const auto& s:slots)
            if (s.tape.source==&candidate.tape || s.tape.view_source==&candidate.tape) return true;
        return false;
    }
    void Release(Slot& slot,bool lost=false) noexcept {
        if (available==&slot) available=nullptr;
        slot.entry=slot.body_entry=nullptr;
        slot.offscreen=false;
        if (slot.busy) {
            if (lost) ++cancelled;
            else ++reclaimed;
            slot.busy=false;
        }
        slot.lifetime={};
        slot.tape.Clear();
    }
    HRESULT fault=S_OK;
    std::exception_ptr exception;
    void Fail(const Tape::Result& result) noexcept {
        failed=true;
        if (FAILED(result.lost)) fault=result.lost;
        else if (fault!=D3DERR_DEVICELOST && fault!=D3DERR_DEVICENOTRESET) fault=result.failure;
    }
    unsigned long long serial=0,generation=0;
    bool (*baseline)(Tape&,IDirect3DDevice9*) noexcept=Capture_State;
    long long tick_start=0,tick_fence=0,join_ns=0;
    bool joined=false;
    Slot slots[3];
    std::unique_ptr<mesh_lifetime::Ledger> lifetimes;
    Consumer consumer;
    Slot* current=nullptr;
    void Retire(Slot& slot) noexcept {
        slot.busy=true;
        ++submitted;
        const auto outstanding=submitted-reclaimed-cancelled;
        if (outstanding>peak) peak=outstanding;
        const auto issuing=mesh_lifetime::active ? Stamp() : 0;
        const auto issue=slot.done->Issue(D3DISSUE_END);
        slot.issued=issue==S_OK;
        if (auto* ledger=mesh_lifetime::active) {
            // Prefix flushes execute inline and have no AAY interval.
            if (slot.issued && awaiting && joined && worker && !failed &&
                generation==slot.tape.generation && owner==GetCurrentThreadId()) {
                slot.lifetime=ledger->Join(slot.tape,owner,tick,tick_start,tick_fence,issuing);
                if (tick_start && ledger->captured)
                    std::fprintf(stderr,"Fork mesh tracking sync=%u serial=%llu captured=%u dropped=%u candidate=%u\n",
                        slot.tape.frame,slot.tape.serial,ledger->captured,ledger->dropped,unsigned(slot.lifetime.id!=0));
            } else mesh_lifetime::Ledger::Cancel();
        }
        if (issue==D3DERR_DEVICELOST || issue==D3DERR_DEVICENOTRESET) fault=issue;
        if (!slot.issued) {
            failed=true;
            std::fprintf(stderr,"Fork fallback sync=%u reason=gpu_fence_failed\n",slot.tape.frame);
        }
    }
    void Stop() noexcept {
        mesh_lifetime::Ledger::Cancel();
        consumer.Stop();
        pending_display={};
        movie={};
        Clear_Shadow();
        available=nullptr;
        // Drain dependents first, including on the retry after quarantine.
        // Neither type of dependent may itself become a source.
        for (int pass=0;pass<2;++pass) for (auto& s:slots) {
            if ((pass==0)!=s.Dependent() || Pinned(s)) continue;
            if (s.busy && s.done) {
                // An unissued query can still report an old S_OK. Reissue
                // before polling, quarantine the slot on unproven completion.
                if (!Lost() && !s.issued) s.issued=s.done->Issue(D3DISSUE_END)==S_OK;
                const auto until=GetTickCount64()+2000;
                auto hr=Lost() ? D3DERR_DEVICEREMOVED : s.Poll(D3DGETDATA_FLUSH);
                while (hr==S_FALSE && !Lost() && GetTickCount64()<until) {
                    Sleep(1);
                    hr=s.Poll(D3DGETDATA_FLUSH);
                }
                // DXVK stops accepting GPU work permanently on confirmed
                // queue loss. A timeout or invalid event alone is insufficient.
                if (hr!=S_OK && Lost()) Release(s,true);
                else if (hr!=S_OK) {
                    s.lifetime={};
                    const bool lost=hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET;
                    if (lost) needs_restore=true;
                    else failed=true;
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
HRESULT Consume_Failure() noexcept {
    if (Enabled() && channel.Lost()) return D3DERR_DEVICEREMOVED;
    return std::exchange(channel.fault,S_OK);
}
std::int32_t Present_Window(std::int32_t (*present)()) {
    auto& q=channel;
    if (!Enabled() || !q.queue_lost || !q.inside) return present();
    if (q.Lost()) return D3DERR_DEVICEREMOVED;
    vk_receipts::Scope request(frame_metrics::Current_Id());
    const auto status=present();
    if (q.Lost()) return D3DERR_DEVICEREMOVED;
    if (status==S_OK && !request.Accepted()) {
        // A no-op D3D_OK must not advance motion history or seed a reused view.
        q.failed=true;
        q.available=nullptr;
        std::fprintf(stderr,"Fork vk failure id=%u offers=%u acquire=%d\n",request.id,request.offers,request.acquire);
        return E_FAIL;
    }
    return status;
}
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
unsigned long long Device_Generation() noexcept { return channel.generation; }
IDirect3DDevice9* Attach(IDirect3DDevice9* real,bool worker,
                        bool (*lost)(IDirect3DDevice9*) noexcept=nullptr) noexcept {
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
    q.queue_lost=lost;
    q.terminal=false;
    q.producing=false;
    ++q.generation;
    q.owner=GetCurrentThreadId();
    q.fault=S_OK;
    q.worker=worker;
    wchar_t trace[2]{};
    if (worker && GetEnvironmentVariableW(L"EAW_FORK_MESH_LIFETIME",trace,2)==1 && trace[0]==L'1')
        q.lifetimes.reset(new(std::nothrow) mesh_lifetime::Ledger);
    else q.lifetimes.reset();
    q.failed=q.needs_restore=false;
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
bool Ready_For_Load() noexcept {
    // End_Generation has already drained and delivered any exception.
    // Check even when there were no markers for Stop to poll. Keep the
    // failure sticky for the presentation owner and permit legacy devices.
    return !channel.real || (Enabled() && !channel.Lost() && !channel.needs_restore);
}
void Resources_Restored() noexcept {
    auto& q=channel;
    if (!Enabled() || !q.needs_restore || q.failed || q.exception || FAILED(q.fault) ||
        q.current || q.available || q.producing || capturing || awaiting || q.submitted ||
        Has_Open_Uploads()) return;
    for (const auto& slot:q.slots)
        if (slot.busy || slot.done || slot.Dependent()) return;
    q.needs_restore=false;
    std::fprintf(stderr,"Fork graphics resources restored generation=%llu owner=%u\n",q.generation,q.owner);
}
void Detach() noexcept {
    if (!Enabled()) return;
    Drain("release");
    channel.real=nullptr;
    channel.queue_lost=nullptr;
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
void Invalidate_Window_Output() noexcept {
    // Never release a slot here. A dependent submission may still pin it.
    if (Enabled()) { channel.available=nullptr; channel.movie={}; }
}
bool Before_Display_Change() noexcept {
    if (!channel.real) return true;
    if (!Enabled() || channel.inside || channel.producing || capturing || Has_Open_Uploads()) return false;
    if (awaiting) Complete("display_change");
    channel.movie={};
    channel.available=nullptr;
    return !awaiting && !channel.exception;
}
void Arm(bool eligible,unsigned frame) noexcept {
    auto& q=channel;
    if (!Enabled()) return;
    if (!eligible) q.producing=false;
    Complete("next_frame");
    if (!eligible || !scene_reuse || (q.available && q.available->tape.frame!=frame))
        q.available=nullptr;
    q.armed=eligible && !q.Lost() && !q.failed && !q.needs_restore;
    if (!q.armed || q.movie.frame!=frame) q.movie={};
    q.frame=frame;
}
void Begin() noexcept {
    auto& q=channel;
    if (!Enabled()) return;
    auto movie=std::exchange(q.movie,{});
    if (!q.armed) {
        q.available=nullptr;
        return;
    }
    q.armed=false;
    const auto fallback=[&](const char* reason) {
        q.available=nullptr;
        std::fprintf(stderr,"Fork fallback sync=%u reason=%s\n",q.frame,reason);
    };
    if (capturing || awaiting || q.current || q.inside || Has_Open_Uploads()) return fallback("nested");
    // Radar can hold a mapping across multiple owner callbacks. No
    // baseline or fresh frame may lend this texture to the graphics owner.
    if (!display_updates.Closed()) return fallback("unfinished_display_texture");
    if ((_mm_getcsr()&_MM_MASK_MASK)!=_MM_MASK_MASK) return fallback("fp_environment");
    if (q.worker && !q.consumer.Start()) return fallback("worker_creation");
    // Prefer reclaiming finished dependents. Skipping a pinned slot
    // leaves the prior tape and all its COM references untouched.
    for (int pass=0;pass<2;++pass) for (auto& slot:q.slots) {
        if ((pass==0)!=slot.Dependent() || &slot==q.available || q.Pinned(slot)) continue;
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
        tape.previous_movie=std::move(movie);
        if (independent_registers) Prepare_Camera_Order(q.available ? &q.available->tape : nullptr,tape);
        const auto started=Stamp();
        if (!q.baseline(tape,q.real)) {
            tape.Clear();
            return fallback("device_state");
        }
        tape.baseline=Stamp()-started;
        if (body_frames) tape.body.display.Publish(pending_display,display_updates.version,grid_selection);
        q.current=&slot;
        q.producing=true;
        capturing=&tape;
        if (q.lifetimes && scene_reuse) q.lifetimes->Begin(tape.serial,tape.generation,Stamp);
        return;
    }
    fallback("gpu_backpressure");
}
void Reject_World(const char* why) noexcept {
    if (scene_reuse && capturing)
        std::fprintf(stderr,"Fork scene miss sync=%u serial=%llu reason=%s\n",
            capturing->frame,capturing->serial,why);
}
void Open_Body() noexcept {
    auto* t=capturing;
    auto* slot=channel.current;
    if (!body_frames || !scene_reuse || !channel.worker || !slot || !t || slot->Dependent() ||
        t->begins!=1 || t->ends || t->draws || t->uploaded || t->body.range.before ||
        !display_updates.Closed() || Has_Open_Uploads()) return;
    slot->body_entry=t->Store_Primary("SaveBodyEntry",Scene_Entry{});
    if (!slot->body_entry) { Reject_World("body_capacity"); return; }
    t->Start_Body(input_revision);
}
bool Open_World(float alpha) noexcept {
    auto* t=capturing;
    auto* slot=channel.current;
    if (!scene_reuse || !channel.worker || !slot || !t || t->endpoint_only || t->world.before || slot->Dependent() ||
        t->begins!=1 || t->ends || !(alpha>=0 && alpha<1)) return false;
    if (!display_updates.Closed()) { Reject_World("display_mapping"); return false; }
    if (t->uploaded || Has_Open_Uploads()) { Reject_World("earlier_upload"); return false; }
    // Device-only cache. Captured in command order on the graphics thread,
    // with all bindings pinned by this slot until the last submission retires.
    slot->entry=t->Store_Primary("SaveSceneEntry",Scene_Entry{});
    if (!slot->entry) { Reject_World("entry_capacity"); return false; }
    t->Start_World(alpha);
    static const bool profile=[]() noexcept {
        try {
            return development::Background() && development::Environment("EAW_FORK_WORK_PROFILE")=="1" &&
                   development::Environment("EAW_FORK_BEHAVIORS")=="1";
        } catch (...) { return false; }
    }();
    if (profile) t->world_commands.emplace(t->result.overlay.recorded,t->result.overlay.draws);
    return true;
}
// The real device still holds the baseline until submission. Account for
// recorded changes in command order without issuing a readback barrier.
static bool Matches_Recorded_Output(const frame_state_detail::Starting_State& entry,
                                    IDirect3DDevice9* device) noexcept {
    frame_state_detail::Output_State predicted;
    if (FAILED(predicted.Read_Output(device,entry.targets))) return false;
    const auto& shadow=frame_device_detail::Current();
    for (DWORD i=0;i<predicted.targets;++i)
        if (shadow.colors[i].known) predicted.colors[i]=shadow.colors[i].object;
    if (shadow.depth.known) predicted.depth=shadow.depth.object;
    if (shadow.has_viewport) predicted.viewport=shadow.viewport;
    if (shadow.has_scissor) predicted.scissor=shadow.scissor;
    return entry.Same_Output(predicted);
}
// A successful Present remains mandatory on the normal path. In a
// private hidden test a completed offscreen range may instead be sampled
// once after its GPU marker signals. A translated camera always builds
// its own ordered pass and may borrow only verified immutable inputs.
static bool Offscreen_Candidate(const Slot& slot,HRESULT status) noexcept {
    const auto& t=slot.tape;
    return offscreen_worlds && scene_reuse && channel.worker && status==S_PRESENT_OCCLUDED &&
        channel.owner==GetCurrentThreadId() && !channel.needs_restore && !channel.failed &&
        slot.busy && slot.issued && slot.done && !slot.Dependent() && slot.Saved() &&
        t.result.thread && t.result.thread!=channel.owner && !t.result.errors &&
        t.draws && t.result.samples==t.draws && t.world.draws && t.world.meshes &&
        t.world.before && t.world.through && !t.rejected && display_updates.Closed() &&
        t.revision==resource_revision && t.generation==channel.generation && t.device==channel.real &&
        t.result.deferred_sources==t.result.source_draws && t.result.object_outputs==t.result.object_draws &&
        t.result.channels.Complete() && t.result.rigid_layouts.Complete() && t.result.independent_expected==t.result.independent_draws &&
        t.result.mapped_expected==t.result.mapped_draws;
}
// This never makes the old range available. Only an independent,
// successful primary with exactly one classified suffix write can
// authorize rechecking its paid descriptors on the next display.
static Tape::Movie_Receipt Completed_Movie(const Slot& slot,HRESULT status) noexcept {
    const auto& t=slot.tape;
    if (!t.movie_command || !t.result.movie_written || status!=S_OK || !channel.worker ||
        !channel.joined || channel.failed || channel.needs_restore || channel.owner!=GetCurrentThreadId() ||
        !slot.busy || !slot.done || !slot.issued || !slot.Saved() || slot.Dependent() ||
        t.device!=channel.real || t.generation!=channel.generation || !t.serial || !t.paid_sequence ||
        t.producer!=channel.owner || !t.result.thread || t.result.thread==t.producer || t.result.errors ||
        t.begins!=1 || t.ends!=1 || t.malformed || t.offer || t.rejected || t.endpoint_only ||
        !t.world.through || !t.world.meshes || !t.tick_geometry || !t.tick_material ||
        !resource_revision || t.revision+1!=resource_revision || !display_updates.Closed() ||
        Has_Open_Uploads()) return {};
    return {t.tick_geometry,t.tick_material,t.device,t.generation,t.serial,resource_revision,t.paid_sequence,t.frame,t.sky_geometry,t.movie_sky_values};
}
const char* Repeat_Source_Veto(unsigned frame,long long publication,unsigned long long* serial) noexcept {
    const auto& q=channel;
    const auto* slot=q.available;
    if (!Enabled() || !scene_reuse || !q.worker || q.failed || q.needs_restore || q.inside ||
        q.producing || q.current || awaiting || capturing || !slot || slot->offscreen ||
        slot->Dependent() || !slot->Saved() || !slot->busy || !slot->issued) return "source";
    const auto& t=slot->tape;
    if (publication<=0 || t.frame!=frame || t.queued!=publication || t.serial!=q.serial || t.generation!=q.generation ||
        t.device!=q.real || t.endpoint_only || t.rejected || !t.world.through || !t.world.meshes ||
        !(t.world.alpha>0 && t.world.alpha<1)) return "range";
    if (t.revision!=resource_revision || !display_updates.Closed() || Has_Open_Uploads() ||
        ((t.controls^_mm_getcsr())&~63u)) return "resources";
    if (serial) *serial=t.serial;
    return nullptr;
}
static Slot* World_Source(unsigned long long serial,float alpha,bool translated,bool whole=false) noexcept {
    auto& q=channel;
    auto* slot=q.available;
    auto* t=capturing;
    if (!scene_reuse || !q.worker || !t || !q.current || t!=&q.current->tape || q.current->Dependent() ||
        t->endpoint_only || t->world.before || !slot || slot->tape.endpoint_only || slot->Dependent() || slot==q.current) {
        Reject_World("not_available");
        return nullptr;
    }
    const auto& old=slot->tape;
    const auto& range=old.world;
    if (old.serial!=serial || old.serial+1!=t->serial || old.frame!=t->frame ||
        old.generation!=t->generation || old.device!=t->device || !slot->Saved() ||
        !display_updates.Closed() || old.revision!=resource_revision || !(alpha>range.alpha && alpha<=1) ||
        t->uploaded || Has_Open_Uploads() || t->begins!=1 || t->ends) {
        Reject_World(old.revision!=resource_revision ? "resource_revision" : "invalid_source");
        return nullptr;
    }
    if ((old.controls^t->controls)&~63u) {
        Reject_World("fp_controls");
        return nullptr;
    }
    if (whole) {
        const auto& body=old.body;
        const char* veto=slot->offscreen ? "body_offscreen" : (!slot->body_entry || !slot->body_entry->acquired) ? "body_entry" :
            body.veto ? body.veto : body.open || !body.range.before || !body.range.through ||
            body.range.draws!=old.draws || old.draws!=old.result.samples || !body.suffix ||
            old.result.errors || old.rejected || t->draws || t->body.open ? "body_incomplete" :
            body.input!=input_revision ? "body_input" : body.resources!=resource_revision ? "body_resources" :
            body.buffers!=body_revision ? "body_buffers" :
            t->body.display.Check(body.display,display_updates.version,grid_selection);
        if (veto) { Reject_World(veto); return nullptr; }
    }
    if (slot->offscreen) {
        if (!offscreen_worlds || (translated && !offscreen_views)) {
            Reject_World("offscreen_view");
            return nullptr;
        }
        // Never wait or flush to make a sample eligible. Leave the
        // reference pinned until the consumer's own fence also retires.
        const auto ready=slot->Poll(0);
        if (ready!=S_OK) {
            q.available=nullptr;
            if (ready!=S_FALSE) {
                q.failed=true;
                q.fault=FAILED(ready) ? ready : E_FAIL;
            }
            Reject_World(ready==S_FALSE ? "offscreen_pending" : "offscreen_fence");
            return nullptr;
        }
    }
    if (!Matches_Recorded_Output((whole ? slot->body_entry : slot->entry)->state,t->device)) {
        if (whole) { Reject_World("body_output"); return nullptr; }
        q.available=nullptr;
        Reject_World("output_change");
        return nullptr;
    }
    return slot;
}
bool Pin_View(unsigned long long serial,float alpha) noexcept {
    auto* slot=World_Source(serial,alpha,true);
    if (!slot) return false;
    if (slot->offscreen) std::fprintf(stderr,
        "Fork offscreen view sync=%u source=%llu serial=%llu generation=%llu fence=1\n",
        capturing->frame,serial,capturing->serial,capturing->generation);
    channel.Pin_Available_View();
    return true;
}
static bool Sample(unsigned long long serial,float alpha,bool whole) noexcept {
    auto* slot=World_Source(serial,alpha,false,whole);
    if (!slot) return false;
    auto* t=capturing;
    const auto& range=whole ? slot->tape.body.range : slot->tape.world;
    const auto slice=slot->tape.Freeze(whole);
    if (!slice.first || !slice.last) { Reject_World("incomplete_range"); return false; }
    const auto* saved=whole ? slot->body_entry : slot->entry;
    if (!t->Push("SampleScene",Scene_Sample{slice,&saved->state,alpha})) {
        Reject_World("sample_capacity");
        return false;
    }
    if (slot->offscreen) std::fprintf(stderr,
        "Fork offscreen sample sync=%u source=%llu serial=%llu generation=%llu draws=%u mapped=%u fence=1\n",
        t->frame,serial,t->serial,t->generation,range.draws,slot->tape.result.mapped_draws);
    t->source=&slot->tape;
    t->sampled_serial=serial;
    t->body.sampled=whole;
    t->draws+=range.draws;
    t->meshes+=range.meshes;
    t->legacy_meshes+=range.other;
    t->count+=range.count;
    t->packed.Include(range.packed);
    channel.available=nullptr;
    return true;
}
bool Reuse_World(unsigned long long serial,float alpha) noexcept {
    return Sample(serial,alpha,false);
}
bool Reuse_Body(unsigned long long serial,float alpha) noexcept {
    return body_frames && Sample(serial,alpha,true);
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
    if (capturing->view_open || capturing->endpoint_open) {
        Barrier(capturing->view_open ? "unfinished_view" : "unfinished_endpoint");
        return false;
    }
    if (!display_updates.Closed()) {
        Barrier("unfinished_display_texture");
        return false;
    }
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
    if (q.worker) q.consumer.Submit(q.current->tape.Commands());
    else {
        q.current->tape.Execute();
        Complete("inline");
    }
    return true;
}
void Synchronize(const char* reason) noexcept {
    auto& q=channel;
    if (capturing) {
        q.available=nullptr;
        auto* tape=std::exchange(capturing,nullptr);
        tape->view_open=false;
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
    // An implicit device barrier can precede the owner's nonblocking
    // presentation poll. Attribute that wait to the original call site.
    if (q.worker && q.join_ns>=5000)
        std::fprintf(stderr,"Fork worker join serial=%llu generation=%llu reason=%s wait=%lld\n",
            q.current->tape.serial,q.current->tape.generation,reason,q.join_ns);
    q.Retire(*q.current);
    const auto& result=q.current->tape.result;
    if (result.errors) q.Fail(result);
}
long Before_Mesh_Read() noexcept {
    // Only the submitting thread can have an outstanding worker packet.
    // Never consume its fault here. The normal completion still owns reset.
    if (!awaiting) return S_OK;
    Barrier("mesh_readback");
    return channel.fault;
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
    // A complete sample retains the prefix, world and all overlay uploads.
    const bool whole=t.source && t.body.sampled;
    const auto adopted=t.adopted+(whole ? t.source->adopted : t.source ? t.source->world_upload : 0);
    const auto optional_used=t.optional_used+(whole ? t.source->optional_used : t.source ? t.source->world_optional : 0);
    const auto referenced=whole ? t.source->used : t.source ? t.source->world_bytes : 0;
    const auto bytes=t.used+adopted+optional_used+referenced,serial=t.serial;
    const auto meshes=t.meshes,legacy_meshes=t.legacy_meshes;
    const auto queued=t.queued,baseline=t.baseline;
    const auto generation=t.generation;
    const auto source=t.sampled_serial;
    const auto packed=t.packed;
    // Whole-body repeats borrow the original command plan. The successful
    // uploads, applications and draw stamps must come from this display.
    const auto overlay_plan=whole ? t.source->result.overlay : r.overlay;
    q.available=nullptr;
    const auto present_id=frame_metrics::Current_Id();
    unsigned inside=0,endpoint_inside=0,authoritative=0;
    unsigned long long endpoint_id=0;
    long long sample=0,endpoint_at=0;
    bool witnessed=false,phase_witness=false;
    if (q.tick_start && q.tick==sync+1u) {
        for (unsigned i=0;i<r.samples;++i) {
            const auto at=t.completed[i];
            if (at>q.tick_start && at<q.tick_fence) {
                if (!inside++) sample=at;
                if (const auto id=t.endpoint_ids[i]) {
                    ++endpoint_inside;
                    if (!witnessed && t.endpoint_only && t.paid_endpoints[i] && (id>>62)==2) {
                        witnessed=true;
                        std::fprintf(stderr,"Fork endpoint draw serial=%llu id=%llu at=%lld\n",serial,id,at);
                    }
                    if (!phase_witness && t.endpoint_only && t.paid_endpoints[i]==2 && (id>>62)==2) {
                        phase_witness=true;
                        std::fprintf(stderr,"Fork endpoint phase serial=%llu id=%llu at=%lld\n",serial,id,at);
                    }
                    if ((id>>62) && !authoritative++) {
                        endpoint_id=id;
                        endpoint_at=at;
                    }
                }
            }
        }
    }
    // Only a live primary owns this recording. Reused ranges do not
    // generate new command observations, even on the same simulation tick.
    if (t.world_commands && t.world.through && !t.offer && !slot.Dependent()) {
        const auto& w=*t.world_commands;
        std::fprintf(stderr,
            "Fork world commands sync=%u serial=%llu generation=%llu commands=%u draws=%u"
            " mesh=%u primitive=%u other_draw=%u state=%u packed_state=%u packed_draw=%u"
            " target=%u clear=%u fill=%u stretch=%u vb=%u ib=%u movie=%u overlay=%u"
            " prepare=%u unknown=%u external=%u external_bytes=%zu\n",
            sync,serial,generation,t.world.count,t.world.draws,w.mesh,w.primitive,w.other_draw,w.state,
            w.packed_state,w.packed_draw,w.target,w.clear,w.fill,w.stretch,w.vb,w.ib,w.movie,w.overlay,
            w.prepare,w.unknown,w.external,t.world_upload);
    }
    const auto& phase=r.phase;
    if (r.blocks.compiled || r.blocks.capacity || r.sampled_phase.began) std::fprintf(stderr,
        "Fork phase blocks serial=%llu compiled=%u capacity=%u submitted=%u sampled=%u meshes=%u\n",
        t.serial,r.blocks.compiled,r.blocks.capacity,r.blocks.submitted,r.sampled_phase.ended,r.sampled_phase.meshes);
    if (phase.materials) std::fprintf(stderr,
        "Fork phase materials serial=%llu writes=%u\n",t.serial,phase.materials);
    if (phase.transforms || phase.lights) std::fprintf(stderr,
        "Fork phase fixed serial=%llu transforms=%u lights=%u\n",t.serial,phase.transforms,phase.lights);
    if (phase.biased) std::fprintf(stderr,
        "Fork near phase serial=%llu count=%u meshes=%u\n",t.serial,phase.biased,phase.near_meshes);
    if (phase.offered || phase.began) std::fprintf(stderr,
        "Fork owned phase serial=%llu offered=%u closed=%u partial=%u unknown=%u nested=%u expected=%u began=%u ended=%u meshes=%u states=%u geometry=%u retained=%u resources=%u inherited=%u first_use=%u conflicts=%u first=%lld last=%lld errors=%u\n",
        t.serial,phase.offered,phase.closed,phase.partial,phase.unknown,phase.nested,phase.expected,
        phase.began,phase.ended,phase.meshes,phase.states,phase.geometry,phase.retained,phase.resources,
        phase.inherited,phase.first_use,phase.conflicts,phase.first,phase.last,r.errors);
    if (r.vs.requested) std::fprintf(stderr,
        "Fork vertex file serial=%llu requested=%u submitted=%u skipped=%u trimmed=%u registers=%u written=%u errors=%u\n",
        t.serial,r.vs.requested,r.vs.submitted,r.vs.skipped,r.vs.trimmed,r.vs.registers,r.vs.written,r.errors);
    const auto& sk=r.skin;
    if (sk.grouped || sk.submitted || sk.repeated || sk.exhausted) std::fprintf(stderr,
        "Fork skin groups serial=%llu grouped=%u compiled=%u submitted=%u repeated=%u exhausted=%u first=%lld last=%lld errors=%u\n",
        t.serial,sk.grouped,sk.compiled,sk.submitted,sk.repeated,sk.exhausted,sk.worker_first,sk.worker_last,r.errors);
    if (sk.attempts || sk.draws) std::fprintf(stderr,
        "Fork skin draws serial=%llu attempts=%u unbound=%u layout=%u overwritten=%u capacity=%u recorded=%u draws=%u bones=%u unique=%u replayed=%u roots=%u root_only=%u first=%lld last=%lld errors=%u\n",
        t.serial,sk.attempts,sk.unbound,sk.layout,sk.overwritten,sk.capacity,sk.recorded,
        sk.draws,sk.bones,sk.unique,sk.replayed,sk.roots,sk.root_only,sk.first,sk.last,r.errors);
    if (r.tick_bindings) std::fprintf(stderr,"Fork tick bindings serial=%llu shared=%u submitted=%u\n",
        t.serial,r.tick_bindings,r.tick_draws);
    if (r.asset_bindings || r.asset_draws) std::fprintf(stderr,"Fork geometry bindings serial=%llu shared=%u submitted=%u meshes=%u errors=%u\n",
        t.serial,r.asset_bindings,r.asset_draws,t.meshes,r.errors);
    const auto view_source=t.view_source ? t.view_source->serial : 0;
    const auto& order_stats=r.section_order;
    if (order_stats.published || (view_source && r.opaque.accepted)) std::fprintf(stderr,
        "Fork section order serial=%llu source=%llu published=%u reused=%u changed=%u missing=%u tasks=%u direct=%u permuted=%u stale=%u\n",
        serial,view_source,order_stats.published,order_stats.reused,order_stats.changed,order_stats.missing,
        order_stats.tasks,order_stats.direct,order_stats.permuted,order_stats.stale);
    const auto& slots=r.slots;
    if (slots.planned) std::fprintf(stderr,
        "Fork phase slots serial=%llu source=%llu planned=%u submitted=%u static=%u projected=%u failed=%u bytes=%u first=%lld last=%lld\n",
        serial,view_source,slots.planned,slots.submitted,slots.fixed,slots.projected,slots.failed,slots.bytes,slots.first,slots.last);
    if (slots.planned) std::fprintf(stderr,
        "Fork slot motion serial=%llu projected_first=%lld projected_last=%lld moved=%u moving_first=%lld moving_last=%lld\n",
        serial,slots.projected_first,slots.projected_last,slots.moved,slots.moving_first,slots.moving_last);
    const auto& layouts=r.rigid_layouts;
    if (layouts.planned || layouts.bound || layouts.capacity) std::fprintf(stderr,
        "Fork rigid layouts serial=%llu planned=%u exact=%u fallback=%u capacity=%u bound=%u submitted=%u failed=%u\n",
        serial,layouts.planned,layouts.exact,layouts.fallback,layouts.capacity,layouts.bound,layouts.submitted,layouts.failed);
    const auto& programs=r.programs;
    if (programs.offered) std::fprintf(stderr,
        "Fork phase programs serial=%llu source=%llu offered=%u missing=%u shape=%u empty=%u matched=%u submitted=%u states=%u calls=%u patches=%u meshes=%u first=%lld last=%lld\n",
        serial,view_source,programs.offered,programs.missing,programs.shape,programs.empty,programs.matched,
        programs.submitted,programs.states,programs.calls,programs.patches,programs.meshes,programs.first,programs.last);
    const auto points=t.points;
    unsigned during=0;
    long long first=0;
    if ((source && t.source) || view_source) {
        const auto& view=view_source ? t : *t.source;
        const auto& pinned=view_source ? *t.view_source : *t.source;
        std::fprintf(stderr,"Fork frame storage serial=%llu own=%zu pinned=%zu\n",serial,
            t.used+t.adopted+t.optional_used,pinned.used+pinned.adopted+pinned.optional_used);
        // Keep replay.bytes scoped to this view's arenas. Cross-check
        // producer reservations against successful uploads after Present.
        if (view_source) std::fprintf(stderr,"Fork borrowed geometry serial=%llu source=%llu uploads=%u bytes=%u unique=%u quads=%u\n",
            serial,view_source,t.borrowed.uploads,t.borrowed.bytes,t.borrowed.unique,t.borrowed.quads);
        if (motion_check::active) motion_check::active->Receipts_Only();
        for (unsigned i=0;i<t.points;++i) {
            const auto& point=t.receipts[i];
            const bool concurrent=q.tick==sync+1u && q.tick_start && point.at>q.tick_start && point.at<q.tick_fence;
            if (concurrent && !during++) first=point.at;
            if (motion_check::active) motion_check::active->Draw(
                {point.id,view.view_epoch,view.view_identity,
                 {point.xyz[0],point.xyz[1],point.xyz[2]},0,0},view.scene_view,concurrent ? point.at : 0);
        }
        if (source) std::fprintf(stderr,"Fork sampled motion sync=%u serial=%llu points=%u inside=%u first=%lld\n",
            sync,serial,t.points,during,first);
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
    if (scene_reuse) std::fprintf(stderr,
        "Fork transparent sync=%u serial=%llu runs=%u ops=%u bytes=%u draws=%u heat=%u reused=%u recorded=%u submitted=%u capacity=%u\n",
        sync,serial,r.pass_runs,r.pass_ops,r.pass_bytes,r.pass_draws,r.heat_draws,r.pass_reused,packed.ops,packed.draws,packed.capacity);
    if (packed.states || packed.state_fallback || r.order_saved || r.order_reused || r.order_missed)
        std::fprintf(stderr,"Fork sorted state sync=%u serial=%llu source=%llu sample=%llu saved=%u reused=%u permuted=%u missed=%u planned=%u applied=%u borrowed=%u bytes=%u pins=%u fallback=%u\n",
            sync,serial,view_source,source,r.order_saved,r.order_reused,r.order_changed,r.order_missed,
            packed.states,r.state_applied,r.state_borrowed,r.state_bytes,r.state_pins,packed.state_fallback);
    if (t.endpoint_only) std::fprintf(stderr,"Fork endpoint order serial=%llu groups=%u\n",serial,r.endpoint_orders);
    if (t.endpoint_only && independent_registers) {
        const auto& c=r.fresh;
        std::fprintf(stderr,"Fork endpoint compiler serial=%llu planned=%u compiled=%u submitted=%u layout=%u identity=%u capacity=%u begin=%lld end=%lld first=%lld last=%lld\n",
            serial,c.planned,c.compiled,c.submitted,c.layout,c.identity,c.capacity,c.begin,c.end,c.first,c.last);
        const auto& o=c.objects;
        std::fprintf(stderr,"Fork endpoint objects serial=%llu complete=%u phase=%u matrices=%u affine=%u eyes=%u lights=%u triples=%u dynamic=%u retained=%u unsupported=%u unresolved=%u first=%lld last=%lld\n",
            serial,o.complete,o.phase,o.matrices,o.affine,o.eyes,o.lights,o.triples,o.dynamic,o.retained,
            o.unsupported,o.unresolved,o.first,o.last);
    }
    const auto& groups=r.opaque;
    if (groups.offered || groups.busy || groups.unsupported) std::fprintf(stderr,
        "Fork opaque groups serial=%llu thread=%u sealed=%u offered=%u attempts=%u accepted=%u groups=%u tasks=%u sorted=%u busy=%u unsupported=%u late=%u invalid=%u changed=%u capacity=%u local=%u closed=%u phase=%u skin=%u material=%u technique=%u registry=%u\n",
        serial,groups.thread,groups.sealed,groups.offered,groups.attempts,groups.accepted,groups.groups,groups.tasks,
        groups.sorted,groups.busy,groups.unsupported,groups.late,groups.invalid,groups.changed,groups.capacity,
        groups.local,groups.closed,groups.phase,groups.skin,groups.material,groups.technique,groups.registry);
    if (r.projected_planned) std::fprintf(stderr,
        "Fork projected view sync=%u source=%llu serial=%llu planned=%u submitted=%u exact=%u moved=%u fallback=%u first=%lld\n",
        sync,view_source,serial,r.projected_planned,r.projected_submitted,r.projected_exact,r.projected_moved,
        r.projected_fallback,r.projected_at);
    const auto& compact=r.compact;
    if (compact.planned || compact.capacity) std::fprintf(stderr,
        "Fork packed channels serial=%llu planned=%u submitted=%u moved=%u failed=%u capacity=%u native=%u static=%u first=%lld\n",
        serial,compact.planned,compact.submitted,compact.moved,compact.failed,compact.capacity,
        compact.native,compact.static_bytes,compact.first);
    const auto& layout=r.channels;
    if (layout.planned || layout.translated || layout.retimed) std::fprintf(stderr,
        "Fork shader channels serial=%llu planned=%u exact=%u fallback=%u matrices=%u eyes=%u lights=%u translated=%u moved=%u retimed=%u\n",
        serial,layout.planned,layout.exact,layout.fallback,layout.matrices,layout.eyes,layout.lights,
        layout.translated,layout.moved,layout.retimed);
    const auto& resolution=r.source_resolution;
    if (r.independent_expected) std::fprintf(stderr,
        "Fork source resolve serial=%llu thread=%u planned=%u exact=%u pose=%u clip=%u object=%u registers=%u native=%u packed=%u\n",
        serial,r.thread,r.independent_expected,r.independent_draws,resolution.pose,resolution.clip,
        resolution.object,resolution.registers,resolution.native,resolution.packed);
    const auto& admit=r.admission;
    if (admit.moving) std::fprintf(stderr,
        "Fork moving inputs serial=%llu moving=%u private=%u unsealed=%u program=%u semantics=%u layout=%u pose=%u clip=%u object=%u registers=%u capacity=%u packed=%u\n",
        serial,admit.moving,admit.private_mesh,admit.unsealed,admit.program,admit.semantics,
        admit.layout,admit.pose,admit.clip,admit.object,admit.registers,admit.capacity,r.independent_expected);
    if (r.independent_expected || r.independent_views) std::fprintf(stderr,
        "Fork independent registers serial=%llu expected=%u submitted=%u views=%u moved=%u first=%lld\n",
        serial,r.independent_expected,r.independent_draws,r.independent_views,r.independent_moved,r.independent_at);
    if (r.mapped_expected) std::fprintf(stderr,"Fork mapped draws sync=%u serial=%llu expected=%u submitted=%u\n",
        sync,serial,r.mapped_expected,r.mapped_draws);
    if (r.object_outputs) std::fprintf(stderr,"Fork object registers sync=%u serial=%llu compiled=%u draws=%u\n",
        sync,serial,r.object_outputs,r.object_draws);
    if (r.deferred_sources) std::fprintf(stderr,"Fork source commands sync=%u serial=%llu outputs=%u cached=%u draws=%u\n",
        sync,serial,r.deferred_sources,r.cached_sources,r.source_draws);
    if (r.pose_draws) std::fprintf(stderr,"Fork pose commands sync=%u serial=%llu draws=%u endpoints=%u inside=%u sourced=%u id=%llu at=%lld\n",
        sync,serial,r.pose_draws,r.pose_endpoints,endpoint_inside,authoritative,endpoint_id,endpoint_at);
    if (view_source && r.mapped_candidates) std::fprintf(stderr,
        "Fork view templates sync=%u source=%llu serial=%llu candidates=%u unmatched=%u rejected=%u capacity=%u recorded=%u\n",
        sync,view_source,serial,r.mapped_candidates,r.mapped_unmatched,r.mapped_rejected,r.mapped_capacity,r.mapped_view_expected);
    if (view_source && r.mapped_view_expected) std::fprintf(stderr,
        "Fork mapped resolve sync=%u source=%llu serial=%llu recorded=%u exact=%u fallback=%u\n",
        sync,view_source,serial,r.mapped_view_expected,r.mapped_view_draws,r.mapped_view_fallback);
    if (view_source && r.mapped_view_expected) std::fprintf(stderr,
        "Fork mapped view sync=%u source=%llu serial=%llu expected=%u submitted=%u moved=%u\n",
        sync,view_source,serial,r.mapped_view_expected,r.mapped_view_draws,r.mapped_view_moved);
    if (view_source) std::fprintf(stderr,"Fork view snapshot sync=%u source=%llu serial=%llu present_id=%u meshes=%u poses=%u moved=%u uploads=%u bytes=%u quads=%u points=%u inside=%u first=%lld status=%ld errors=%u\n",
        sync,view_source,serial,present_id,r.view_meshes,r.view_poses,r.view_moved,r.shared_uploads,r.shared_bytes,
        r.shared_quads,points,during,first,static_cast<long>(status),r.errors);
    if (source && t.source && t.source->result.mapped_draws) std::fprintf(stderr,
        "Fork mapped sample sync=%u source=%llu serial=%llu expected=%u submitted=%u retimed=%u\n",
        sync,source,serial,t.source->result.mapped_draws,r.mapped_samples,r.mapped_retimed);
    if (source) std::fprintf(stderr,"Fork resample sync=%u source=%llu serial=%llu present_id=%u worlds=%u quads=%u status=%ld errors=%u\n",
        sync,source,serial,present_id,r.retimed_worlds,r.retimed_quads,static_cast<long>(status),r.errors);
    if (whole) {
        const auto& b=t.source->body;
        const auto& display=t.body.display;
        std::fprintf(stderr,"Fork display lease serial=%llu old=%llu version=%llu pages=%u selection=%llu\n",
            serial,b.display.version,display.version,display.count,display.selection);
        std::fprintf(stderr,"Fork body sample sync=%u source=%llu serial=%llu prefix=%u world=%u suffix=%u uploads=%u frame_draws=%u applied=%u status=%ld\n",
            sync,source,serial,b.prefix,t.source->world.draws,b.suffix,b.uploads,draws,unsigned(r.body_applied),static_cast<long>(status));
    }
    q.movie=Completed_Movie(slot,status);
    if (Offscreen_Candidate(slot,status)) {
        slot.offscreen=true;
        q.available=&slot;
    } else if (status==S_OK && !q.failed && generation==q.generation && t.world.through && !slot.Dependent()) {
        const char* veto=t.rejected ? t.rejected : !slot.Saved() ? "entry_state" :
            (r.deferred_sources!=r.source_draws || r.object_outputs!=r.object_draws || r.mapped_draws!=r.mapped_expected ||
             !r.channels.Complete() || !r.rigid_layouts.Complete() || r.independent_expected!=r.independent_draws) ? "unwritten_registers" :
            !t.world.meshes ? "no_mesh" : t.revision!=resource_revision ? "resource_write" : nullptr;
        if (!veto) q.available=&slot;
        else std::fprintf(stderr,"Fork scene miss sync=%u serial=%llu reason=%s\n",sync,serial,veto);
    }
    if (r.sky_bindings || r.sky_submitted) std::fprintf(stderr,
        "Fork sky geometry sync=%u serial=%llu generation=%llu bound=%u submitted=%u first=%lld last=%lld\n",
        sync,serial,generation,r.sky_bindings,r.sky_submitted,r.sky_first,r.sky_last);
    if (r.sky_draws) std::fprintf(stderr,"Fork sky draws sync=%u serial=%llu generation=%llu count=%u\n",
        sync,serial,generation,r.sky_draws);
    if (r.sky_status) std::fprintf(stderr,
        "Fork sky program sync=%u serial=%llu generation=%llu planned=%u compiled=%u status=%u begin=%lld finish=%lld streams=3\n",
        sync,serial,generation,r.sky_planned,r.sky_compiled,r.sky_status,r.sky_begin,r.sky_end);
    if (r.sky_sorted.ready || r.sky_sorted.fetch_error) {
        const auto& s=r.sky_sorted;
        std::fprintf(stderr,"Fork sky fetch sync=%u serial=%llu generation=%llu uploads=%u completed=%u dynamic=%u screen=%u quads=%u indexed=%u error=%u\n",
            sync,serial,generation,s.uploads,s.completed,s.dynamic,s.screen,s.quads,s.indexed,s.fetch_error);
    }
    if (r.sky_sorted.ready) {
        const auto& sorted=r.sky_sorted;
        std::fprintf(stderr,"Fork sky packet sync=%u serial=%llu generation=%llu steps=%u executed=%u transforms=%u\n",
            sync,serial,generation,sorted.steps,sorted.executed,sorted.transforms);
        std::fprintf(stderr,"Fork sky sorted sync=%u serial=%llu generation=%llu runs=%u ops=%u draws=%u issued=%u submitted=%u first=%lld last=%lld\n",
            sync,serial,generation,sorted.runs,sorted.ops,sorted.draws,sorted.issued,sorted.submitted,sorted.first,sorted.last);
    }
    if (r.sky_fixed) std::fprintf(stderr,"Fork sky fixed sync=%u serial=%llu generation=%llu count=%u\n",
        sync,serial,generation,r.sky_fixed);
    if (r.sky_projected || r.sky_relative || r.sky_fallback) std::fprintf(stderr,
        "Fork sky facing sync=%u serial=%llu generation=%llu projected=%u relative=%u fallback=%u\n",
        sync,serial,generation,r.sky_projected,r.sky_relative,r.sky_fallback);
    if (r.clip_draws) std::fprintf(stderr,"Fork clip draws sync=%u serial=%llu count=%u\n",
        sync,serial,r.clip_draws);
    if (r.attachment_draws) std::fprintf(stderr,"Fork attachment draws sync=%u serial=%llu count=%u\n",
        sync,serial,r.attachment_draws);
    const auto& hud=r.overlay;
    if (hud.fans) std::fprintf(stderr,"Fork hud fans serial=%llu generation=%llu count=%u\n",
        serial,generation,hud.fans);
    if (overlay_plan.offered || hud.submitted) std::fprintf(stderr,
        "Fork overlay serial=%llu generation=%llu offered=%u planned=%u submitted=%u quads=%u groups=%u cold=%u capacity=%u unsafe=%u runs=%u recorded=%u applied=%u draws=%u rendered=%u fallback=%u first=%lld last=%lld\n",
        serial,generation,overlay_plan.offered,overlay_plan.planned,hud.submitted,hud.quads,overlay_plan.groups,
        overlay_plan.cold,overlay_plan.capacity,overlay_plan.unsafe,hud.runs,overlay_plan.recorded,hud.applied,
        overlay_plan.draws,hud.rendered,overlay_plan.fallback,hud.first,hud.last);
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
