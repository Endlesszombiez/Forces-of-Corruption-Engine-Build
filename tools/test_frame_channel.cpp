// Exercise the actual packet channel without a device, window or game.
// Sentinel device identity is never dereferenced. A controlled event query
// makes GPU completion independent of worker completion.
#include "game/render/frame_replay.hpp"
#include "game/render/tick_assets.hpp"
#include "game/render/transparent_pass.hpp"
#include <cassert>
#include <atomic>
#include <cstdio>
#include <thread>

void engine::application::Trace_Fork_Campaign_Loop(const char*,bool) {}
namespace engine::graphics {
static unsigned presents=0;
static const auto owner=GetCurrentThreadId();
HRESULT Advance_Render_Frame_Time() {
    assert(GetCurrentThreadId()==owner);
    const auto fault=frames::Consume_Failure();
    if (FAILED(fault)) return fault;
    ++presents;
    return S_OK;
}
std::uint32_t frame_metrics::Current_Id() noexcept { return presents+1; }
void frame_metrics::Finish() noexcept {}
bool frames::Has_Open_Uploads() noexcept { return false; }
static unsigned camera_offers=0;
void frames::Prepare_Camera_Order(const Tape*,const Tape& destination) noexcept {
    assert(GetCurrentThreadId()==owner && destination.producer==owner);
    assert(!capturing && destination.serial && destination.frame==702);
    ++camera_offers;
}
}
using namespace engine::graphics;
using namespace engine::graphics::frames;
struct Marker final:IDirect3DQuery9 {
    ULONG refs=1;
    bool ready=true,broken=false,immediate=false,lost=false;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { return E_NOTIMPL; }
    D3DQUERYTYPE STDMETHODCALLTYPE GetType() override { return D3DQUERYTYPE_EVENT; }
    DWORD STDMETHODCALLTYPE GetDataSize() override { return sizeof(BOOL); }
    HRESULT STDMETHODCALLTYPE Issue(DWORD) override { if (broken) return E_FAIL; ready=immediate; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetData(void*,DWORD,DWORD) override { return lost ? D3DERR_DEVICELOST : ready ? S_OK : S_FALSE; }
};
struct Lifetime {
    unsigned& retired;
    ~Lifetime() { assert(GetCurrentThreadId()==owner); ++retired; }
};
static void Test_Optional_Arena(Tape& packet,Tape& other) {
    struct alignas(16) Page {
        unsigned value=17;
        unsigned char payload[4096-sizeof(unsigned)];
    };
    static_assert(sizeof(Page)==4096);
    constexpr std::size_t budget=1024*1024;
    assert(!packet.optional_used && !other.optional_used);
    assert(packet.Admit_Upload(4096));
    auto* first=packet.Optional<Page>();
    assert(first && first->value==17 && reinterpret_cast<std::uintptr_t>(first)%alignof(Page)==0);
    first->value=42;
    for (std::size_t i=1;i<budget/sizeof(Page);++i) {
        auto* page=packet.Optional<Page>();
        assert(page && page->value==17);
        page->value=23;
    }
    assert(packet.optional_used==budget && !packet.Optional<unsigned char>());
    assert(!packet.Optional<Page>() && packet.optional_used==budget);
    assert(!packet.used && packet.adopted==4096 && !packet.count);

    // Even a full command arena in the next slot leaves its own optional space.
    assert(other.Space(4096) && !other.Space(1));
    auto* independent=other.Optional<Page>();
    assert(independent && independent->value==17 && independent!=first);
    independent->value=76;
    assert(other.optional_used==sizeof(Page) && other.used==4096);
    bool drawn=false;
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    assert(packet.Push("BeginScene",ok));
    assert(packet.Push("DrawPrimitive",[first,&drawn](IDirect3DDevice9*) noexcept {
        drawn=first->value==42;
        return S_OK;
    }));
    assert(packet.Push("EndScene",ok));
    packet.controls=_mm_getcsr();
    packet.Execute();
    assert(drawn && packet.result.samples==1 && !packet.result.errors);
    packet.Clear();
    assert(!packet.optional_used && !packet.used && !packet.adopted && !packet.count);
    assert(independent->value==76 && other.optional_used==sizeof(Page));
    auto* fresh=packet.Optional<Page>();
    assert(fresh && fresh->value==17 && packet.optional_used==sizeof(Page));
    packet.Clear();
    other.Clear();
}

// Match the upload closure's ownership marker without a device or COM pin.
struct Profile_Upload {
    static constexpr auto sky_command=Tape::Sky_Kind::Upload;
    std::unique_ptr<std::byte[]> adopted;
    HRESULT operator()(IDirect3DDevice9*) const noexcept { return S_OK; }
};

static void Check_World_Commands() {
    auto packet=std::make_unique<Tape>();
    auto& t=*packet;
    assert(!capturing && t.Init(4096) && !t.world_commands);
    const auto enabled=std::exchange(Transparent_Pass::enabled,true);
    const auto registers=std::exchange(independent_registers,true);
    capturing=&t;
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    auto hud=[] {
        Transparent_Pass pass(Transparent_Pass::Overlay{true});
        assert(Transparent_Pass::Render(D3DRS_ZWRITEENABLE,0));
        assert(Transparent_Pass::Draw(D3DPT_TRIANGLELIST,0,1));
    };
    assert(t.Push("BeginScene",ok));
    hud();
    assert(t.Push("DrawMesh",ok));
    t.serial=11;
    t.generation=3;
    World_Command_Observation offered;
    offered.Begin(t);
    assert(t.Push("SaveSceneEntry",ok));
    t.Start_World(.25f);
    assert(t.world_commands && t.world_commands->recording);
    for (auto name:{"DrawMesh","DrawPrimitive","DrawIndexedPrimitive","DrawPrimitiveUP",
                    "DrawIndexedPrimitiveUP","DrawUnrecognized","SetTexture","LightEnable",
                    "SetRenderTarget","SetDepthStencilSurface","Clear","ColorFill","StretchRect",
                    "MovieUpload","OverlayStream","OverlayUpload","PrepareEndpoints","SetUnrecognized"})
        assert(t.Push(name,ok));
    assert(t.Push("UploadIndexBuffer",Profile_Upload{}));
    assert(t.Push("UploadVertexBuffer",Profile_Upload{}));
    assert(t.Admit_Upload(32));
    assert(t.Push("UploadVertexBuffer",Profile_Upload{std::make_unique<std::byte[]>(32)}));
    {
        Transparent_Pass pass(8);
        assert(Transparent_Pass::Render(D3DRS_ZWRITEENABLE,1));
        assert(Transparent_Pass::Draw(D3DPT_TRIANGLELIST,0,1));
    }
    hud();
    t.Close_World();
    offered.Close();
    hud();
    assert(t.Push("DrawPrimitive",ok) && t.Push("EndScene",ok));
    const auto& w=*t.world_commands;
    assert(t.world.count==25 && t.world.draws==8 && t.world.meshes==1 && !t.malformed);
    assert(w.closed && w.offered && w.commands==26 && w.draws==8 && w.external_bytes==32);
    assert(w.mesh==1 && w.primitive==4 && w.other_draw==1 && w.state==2);
    assert(w.packed_draw==2 && w.packed_state==2);
    assert(w.target==2 && w.clear==1 && w.fill==1 && w.stretch==1);
    assert(w.vb==2 && w.ib==1 && w.external==1 && t.world_upload==32);
    assert(w.movie==1 && w.overlay==2 && w.prepare==2 && w.unknown==1);

    t.Clear();
    assert(!t.world_commands && !t.adopted);
    auto begin=[&] {
        t.Clear();
        ++t.serial;
        assert(t.Push("BeginScene",ok));
    };
    // A pending removal still draws a primary, without a retained interval.
    begin();
    hud();
    assert(t.Admit_Upload(16));
    World_Command_Observation fresh;
    fresh.Begin(t);
    hud();
    assert(t.Push("DrawMesh",ok) && t.Admit_Upload(32));
    assert(t.Push("UploadVertexBuffer",Profile_Upload{std::make_unique<std::byte[]>(32)}));
    fresh.Close();
    World_Command_Observation duplicate;
    duplicate.Begin(t);
    hud();
    duplicate.Close();
    const auto& live=*t.world_commands;
    assert(live.closed && !live.offered && live.commands==4 && live.draws==2);
    assert(live.mesh==1 && live.packed_draw==1 && live.packed_state==1);
    assert(live.vb==1 && live.external==1 && live.external_bytes==32);
    assert(!t.offer && !t.world.before && !t.world.through && !t.world.count && !t.Publishing_Assets());

    for (bool view:{false,true}) {
        begin();
        World_Command_Observation dependent;
        dependent.Begin(t);
        (view ? t.view_source : t.source)=&channel.slots[0].tape;
        dependent.Close();
        assert(!t.world_commands->closed);
    }
    begin();
    {
        World_Command_Observation interrupted;
        interrupted.Begin(t);
        assert(t.Push("DrawMesh",ok));
    }
    assert(!t.world_commands->recording && !t.world_commands->closed);
    begin();
    {
        World_Command_Observation lost;
        lost.Begin(t);
        capturing=nullptr;
        lost.Close();
        assert(!t.world_commands->closed);
    }
    capturing=&t;
    begin();
    World_Command_Observation malformed;
    malformed.Begin(t);
    t.malformed=true;
    malformed.Close();
    assert(!t.world_commands->closed);
    begin();
    World_Command_Observation stale;
    stale.Begin(t);
    begin();
    World_Command_Observation replacement;
    replacement.Begin(t);
    stale.Close();
    assert(t.world_commands->recording && !t.world_commands->closed);
    // A nested scene invalidates the outer observation, never replaces it.
    World_Command_Observation::Interrupt(t);
    World_Command_Observation nested;
    nested.Begin(t);
    nested.Close();
    replacement.Close();
    assert(!t.world_commands->closed);

    begin();
    World_Command_Observation full;
    full.Begin(t);
    // A full command arena cannot commit any upload, even after admission.
    assert(t.Space(4096-((t.used+15u)&~std::size_t(15))) && t.Admit_Upload(32));
    assert(!t.Push("UploadVertexBuffer",Profile_Upload{std::make_unique<std::byte[]>(32)}));
    assert(t.count==1 && !t.world_commands->vb && !t.world_commands->external);
    t.Clear();
    assert(!t.world_commands);
    capturing=nullptr;
    independent_registers=registers;
    Transparent_Pass::enabled=enabled;
}

// Give the consumer real commands with both producer headers inaccessible.
// Only primary playback may populate the separate phase index. The
// source arena stays pinned, as it does through a dependent GPU event.
static void Check_Sealed_Playback() {
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    const auto page=info.dwPageSize;
    auto layout=std::make_unique<Tape>();
    const auto offset=reinterpret_cast<std::uintptr_t>(&layout->result)-
        reinterpret_cast<std::uintptr_t>(layout.get());
    assert(reinterpret_cast<std::uintptr_t>(&layout->device)+sizeof(layout->device)<=
           reinterpret_cast<std::uintptr_t>(&layout->result));
    const auto pad=(page-offset%page)%page;
    const auto length=sizeof(Tape)+pad;
    assert((pad%alignof(Tape))==0 && offset && (pad+offset)%page==0);
    auto make=[&] {
        auto* p=static_cast<std::byte*>(VirtualAlloc(nullptr,length,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        assert(p);
        auto* tape=::new(p+pad) Tape{};
        assert(tape->Init(4096));
        tape->frame=25;
        tape->generation=61;
        tape->controls=_mm_getcsr();
        return tape;
    };
    auto base=[&](Tape* t){ return reinterpret_cast<std::byte*>(t)-pad; };
    auto drop=[&](Tape* t) {
        t->~Tape();
        assert(VirtualFree(base(t),0,MEM_RELEASE));
    };
    auto* src=make();
    auto* dst=make();
    src->serial=40;
    dst->serial=41;
    const auto share=std::exchange(share_assets,true);
    const auto registers=std::exchange(independent_registers,true);
    src->tick_geometry=std::make_shared<unsigned>(42);
    src->tick_material=std::make_shared<unsigned>(7);
    struct Device {
        void** table=slots;
        void* slots[58]{};
        unsigned calls=0;
        static HRESULT STDMETHODCALLTYPE Render(Device* d,D3DRENDERSTATETYPE key,DWORD value) {
            assert(GetCurrentThreadId()!=owner && key==D3DRS_ZWRITEENABLE && value==1);
            ++d->calls;
            return S_OK;
        }
    } device;
    device.slots[57]=reinterpret_cast<void*>(&Device::Render);
    src->device=dst->device=reinterpret_cast<IDirect3DDevice9*>(&device);
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    auto draw=[](Tape::Playback& out,IDirect3DDevice9*) noexcept {
        auto& stats=out.result;
        if (sample_result) {
            assert(sample_alpha==(stats.quads==1 ? .75f : -1.f));
            float rows[12]{};
            rows[3]=25;
            Observe_Retimed(19,rows,Stamp());
        }
        ++stats.quads;
        stats.endpoint_id=19;
        return S_OK;
    };
    assert(src->Push("BeginScene",ok));
    src->Start_Body(1);
    assert(src->Push("DrawSky",draw));
    assert(src->Primary("SaveSceneEntry",[](IDirect3DDevice9*) noexcept {
        assert(!sample_result);
        return S_OK;
    }));
    auto bucket=[&](Tape* t) {
        assert(!capturing);
        capturing=t;
        Tape::Phase phase(t,1,5);
        Transparent_Pass sorted(Transparent_Pass::Sorted{});
        assert(Transparent_Pass::Render(D3DRS_ZWRITEENABLE,1));
        assert(t->Push("DrawMesh",draw));
        assert(phase.Close());
        capturing=nullptr;
    };
    src->Start_World(.25f);
    bucket(src);
    src->Close_World();
    assert(src->Push("DrawHUD",draw));
    src->Close_Body();
    assert(src->Push("EndScene",ok));
    Consumer consumer;
    assert(consumer.Start());
    auto run=[&](Tape* t) {
        const auto packet=t->Commands();
        DWORD prior=0,ignored=0;
        assert(VirtualProtect(base(t),pad+offset,PAGE_NOACCESS,&prior));
        consumer.Submit(packet);
        consumer.Join_Frame();
        assert(VirtualProtect(base(t),pad+offset,prior,&ignored));
        assert(!t->result.errors && t->result.thread!=owner && t->result.samples==3 && t->result.quads==3);
    };
    const auto* phase=src->library.passes[5];
    assert(phase && phase->length==2 && !phase->steps[0] && !phase->steps[1]);
    run(src);
    assert(phase->steps[0] && phase->steps[1] && device.calls==1);
    const auto closed=src->Freeze(true);
    assert(closed.first && closed.last && closed.whole && closed.draws==3);
    src->endpoint_only=true;
    assert(!src->Freeze(false).first && !src->Freeze(true).first);
    src->endpoint_only=false;
    src->view_source=dst;
    assert(!src->Freeze(false).first && !src->Freeze(true).first);
    src->view_source=nullptr;
    src->source=dst;
    assert(!src->Freeze(false).first && !src->Freeze(true).first);
    src->source=nullptr;
    ++dst->generation;
    assert(FAILED(dst->Commands().Resample(closed,.75f)));
    --dst->generation;
    ++dst->serial;
    assert(FAILED(dst->Commands().Resample(closed,.75f)));
    --dst->serial;
    assert(dst->Push("BeginScene",ok));
    assert(dst->Push("SampleScene",[closed](Tape::Playback& out,IDirect3DDevice9*) noexcept {
        return out.Resample(closed,.75f);
    }));
    assert(dst->Push("EndScene",ok));
    dst->source=src;
    DWORD prior=0,ignored=0;
    assert(VirtualProtect(base(src),length,PAGE_NOACCESS,&prior));
    run(dst);
    assert(VirtualProtect(base(src),length,prior,&ignored));
    assert(src->result.thread==dst->result.thread && src->result.quads==3 && !src->points);
    assert(dst->points==3 && dst->receipts[1].xyz[0]==25 && dst->endpoint_ids[2]==19);
    assert(device.calls==2 && dst->result.sampled_phase.ended==1 && !dst->result.blocks.submitted);
    // Consume a translated group with no access to producer metadata,
    // the source library or even the source receipts.
    dst->Clear();
    dst->device=src->device;
    dst->tick_geometry=src->tick_geometry;
    dst->tick_material=src->tick_material;
    dst->view_source=src;
    dst->view_open=true;
    assert(dst->Push("BeginScene",ok));
    assert(dst->Push("DrawSky",draw));
    bucket(dst);
    dst->view_open=false;
    assert(dst->Push("DrawHUD",draw));
    assert(dst->Push("EndScene",ok));
    assert(dst->result.programs.offered==1 && !dst->result.programs.matched);
    assert(VirtualProtect(base(src),length,PAGE_NOACCESS,&prior));
    run(dst);
    assert(VirtualProtect(base(src),length,prior,&ignored));
    assert(device.calls==3 && dst->result.programs.matched==1 && dst->result.programs.submitted==1 &&
           dst->result.programs.states==1 && dst->result.programs.meshes==1 && !src->result.programs.matched);
    share_assets=share;
    independent_registers=registers;
    consumer.Stop();
    drop(dst);
    drop(src);
    std::printf("Sealed %zu-byte playback with inaccessible owner and source headers passed\n",sizeof(Tape::Playback));
}

static void Check_Resample() {
    auto& source=channel.slots[0];
    auto& later=channel.slots[1];
    auto& a=source.tape;
    auto& b=later.tape;
    unsigned calls=0,owner_calls=0;
    auto child=std::make_unique<Tape>();
    assert(child->Init(4096));
    child->controls=_mm_getcsr();
    assert(child->Push("Nested",[](Tape::Playback& out,IDirect3DDevice9*) noexcept -> HRESULT {
        assert(!sampling && !sample_result && sample_alpha<0);
        ++out.result.world_draws;
        return S_OK;
    }));
    a.controls=b.controls=_mm_getcsr();
    a.frame=b.frame=18;
    a.generation=b.generation=5;
    auto unrelated=[&](IDirect3DDevice9*) noexcept { ++owner_calls; return S_OK; };
    assert(a.Push("BeginScene",unrelated));
    a.Start_World(.25f);
    assert(a.Push("DrawMesh",[&](Tape::Playback& out,IDirect3DDevice9*) noexcept -> HRESULT {
        ++calls;
        if (sample_alpha==.75f) {
            child->Execute();
            assert(child->result.world_draws==1 && sample_alpha==.75f);
            assert(sampling && &sampling->result==&b.result && sample_result==&b.result);
        }
        ++out.result.world_draws;
        return sample_alpha==1 ? D3DERR_DEVICELOST : S_OK;
    }));
    a.Close_World();
    assert(a.Push("DrawPrimitive",unrelated));
    assert(a.Push("EndScene",unrelated));
    a.Execute();
    assert(calls==1 && owner_calls==3 && a.result.samples==2);
    assert(FAILED(b.Resample(a,.25f)));
    ++b.generation;
    assert(FAILED(b.Resample(a,.5f)));
    --b.generation;
    ++b.frame;
    assert(FAILED(b.Resample(a,.5f)));
    --b.frame;
    b.controls^=_MM_FLUSH_ZERO_MASK;
    assert(FAILED(b.Resample(a,.75f)) && calls==1);
    b.controls=a.controls;
    assert(b.Resample(a,.75f)==S_OK && calls==2 && owner_calls==3);
    assert(a.result.world_draws==1 && b.result.world_draws==1 && b.result.samples==1);
    assert(b.Resample(a,1)==D3DERR_DEVICELOST && b.result.samples==1);
    assert(!sample_result && sample_alpha<0 && calls==3);
    b.source=&a;
    assert(channel.Pinned(source) && !channel.Pinned(later));
    channel.Release(later);
    assert(!channel.Pinned(source) && a.result.samples==2);
    channel.Release(source);
}

static void Check_Body() {
    auto& source=channel.slots[0];
    auto& target=channel.slots[1];
    auto& a=source.tape;
    auto& b=target.tape;
    a.frame=b.frame=71;
    a.serial=11;
    b.serial=12;
    a.device=b.device=channel.real;
    a.generation=b.generation=channel.generation;
    a.controls=b.controls=_mm_getcsr();
    unsigned writes=0;
    auto cache=[&](IDirect3DDevice9*) noexcept { ++writes; return S_OK; };
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    auto draw=[](Tape::Playback& out,IDirect3DDevice9*) noexcept {
        auto& stats=out.result;
        const bool retimed=sample_result && stats.quads==1;
        assert(sample_alpha==(retimed ? .6f : -1.f));
        ++stats.quads;
        return S_OK;
    };
    assert(a.Push("BeginScene",ok));
    a.Start_Body(input_revision);
    assert(a.Push("DrawSky",draw));
    assert(a.Primary("SaveSceneEntry",cache));
    a.Start_World(.2f);
    assert(a.Push("DrawMesh",draw));
    a.Close_World();
    assert(a.Primary("ClassifyNextView",cache));
    assert(a.Push("DrawHUD",draw));
    a.Close_Body();
    assert(a.Push("EndScene",ok));
    a.Execute();
    assert(writes==2 && a.result.samples==3 && a.body.prefix==1 && a.body.suffix==1);
    auto rejected=[&] { assert(b.Resample(a,.6f,true)==D3DERR_INVALIDCALL && !b.result.samples); };
    ++b.serial;
    rejected();
    --b.serial;
    a.body.veto="upload_order";
    rejected();
    a.body.veto=nullptr;
    ++b.generation;
    rejected();
    --b.generation;
    scene_reuse=body_frames=true;
    b.begins=1;
    channel.current=&target;
    channel.available=&source;
    Scene_Entry saved;
    saved.acquired=true;
    source.entry=source.body_entry=&saved;
    capturing=&b;
    for (auto* revision:{&input_revision,&body_revision,&display_updates.version,&resource_revision}) {
        ++*revision;
        assert(!Reuse_Body(a.serial,.6f) && !target.Dependent() && channel.available==&source);
        --*revision;
    }
    scene_reuse=body_frames=false;
    capturing=nullptr;
    channel.current=nullptr;
    std::thread consumer([&] { assert(b.Resample(a,.6f,true)==S_OK); });
    consumer.join();
    assert(writes==2 && a.result.quads==3 && b.result.quads==3 && b.result.samples==3);
    channel.Release(target);
    channel.Release(source);
    assert(!source.body_entry && !source.entry && !a.body.range.before && !a.body.uploads);
}

static void Check_Offscreen(Marker& marker) {
    auto& source=channel.slots[0];
    auto& destination=channel.slots[1];
    auto& a=source.tape;
    auto& b=destination.tape;
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    scene_reuse=true;
    a.serial=77;
    b.serial=78;
    a.device=b.device=channel.real;
    a.generation=b.generation=channel.generation;
    a.frame=b.frame=99;
    a.controls=b.controls=_mm_getcsr();
    assert(a.Push("BeginScene",ok));
    a.Start_World(.2f);
    assert(a.Push("DrawMesh",ok));
    a.Close_World();
    assert(a.Push("EndScene",ok));
    std::thread consumer([&] { a.Execute(); });
    consumer.join();
    Scene_Entry saved;
    saved.acquired=true;
    source.entry=&saved;
    channel.Retire(source);
    auto eligible=[&] { return Offscreen_Candidate(source,S_PRESENT_OCCLUDED); };
    assert(!eligible());
    offscreen_worlds=true;
    assert(eligible() && !Offscreen_Candidate(source,S_OK) &&
           !Offscreen_Candidate(source,D3DERR_DEVICELOST) && !Offscreen_Candidate(source,S_FALSE));
    a.result.mapped_expected=1;
    assert(!eligible());
    a.result.mapped_draws=1;
    ++a.result.errors;
    assert(!eligible());
    --a.result.errors;
    ++a.generation;
    assert(!eligible());
    --a.generation;
    source.issued=false;
    assert(!eligible());
    source.issued=true;
    assert(eligible());
    // A due repeat may inspect one completed on-screen source. The
    // advisory check must neither wait for the GPU nor consume the pin.
    const auto saved_serial=channel.serial;
    channel.available=&source;
    channel.serial=a.serial;
    a.queued=12345;
    unsigned long long serial=0;
    assert(!Repeat_Source_Veto(99,a.queued,&serial) && serial==a.serial);
    assert(Repeat_Source_Veto(98,a.queued) && Repeat_Source_Veto(99,a.queued+1));
    ++a.generation;
    assert(Repeat_Source_Veto(99,a.queued));
    --a.generation;
    ++a.revision;
    assert(Repeat_Source_Veto(99,a.queued));
    --a.revision;
    a.world.alpha=1.f;
    assert(Repeat_Source_Veto(99,a.queued));
    a.world.alpha=.2f;
    source.offscreen=true;
    assert(Repeat_Source_Veto(99,a.queued) && channel.available==&source);
    channel.serial=saved_serial;
    b.begins=1;
    channel.current=&destination;
    capturing=&b;
    channel.available=&source;
    assert(!Pin_View(77,.5f));
    assert(!Reuse_World(77,.5f) && !channel.available && !destination.Dependent());
    marker.ready=true;
    channel.available=&source;
    assert(!Pin_View(77,.5f) && channel.available==&source);
    offscreen_views=true;
    marker.ready=false;
    assert(!Pin_View(77,.5f) && !channel.available && !destination.Dependent());
    marker.ready=true;
    channel.available=&source;
    assert(!Pin_View(77,.5f) && !channel.available && !destination.Dependent());
    offscreen_views=false;
    channel.available=&source;
    // Even a signalled event does not supersede output validation.
    assert(!Reuse_World(77,.5f) && !channel.available && !destination.Dependent());
    assert(!channel.failed);
    channel.current=nullptr;
    capturing=nullptr;
    channel.Release(destination);
    channel.Release(source);
    assert(!source.offscreen && !source.busy);
    offscreen_worlds=scene_reuse=false;
}

static void Check_Movie_Transition(Marker& marker) {
    const auto prior=resource_revision;
    const auto sharing=std::exchange(share_assets,true);
    const auto joined=std::exchange(channel.joined,true);
    auto src=std::make_unique<Slot>();
    auto dst=std::make_unique<Tape>();
    auto& a=src->tape;
    auto& b=*dst;
    src->done=&marker;
    Scene_Entry saved;
    saved.acquired=src->busy=src->issued=true;
    src->entry=&saved;
    Paid_Assets paid;
    paid.sync=a.frame=b.frame=98;
    paid.scene={29,3,73,8};
    paid.generation=a.generation=b.generation=channel.generation;
    paid.device=a.device=b.device=channel.real;
    paid.revision=resource_revision;
    paid.geometry=std::make_shared<int>(1);
    paid.material=std::make_shared<int>(2);
    a.producer=owner;
    a.controls=_mm_getcsr();
    a.serial=61;
    b.serial=62;
    b.begins=1;
    assert(a.Init(4096));
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    assert(a.Push("BeginScene",ok));
    Sky_Assets sky;
    sky.scene={28,3,74,7};
    sky.device=paid.device;
    sky.generation=paid.generation;
    sky.sync=paid.sync;
    sky.revision=paid.revision;
    sky.geometry=std::make_shared<mesh_inputs::Sky_Page>();
    sky.material=std::make_shared<int>(72);
    assert(sky.Attach(a,sky.scene) && a.sky_material==sky.material);
    a.Start_World(.25f);
    assert(paid.Attach(a));
    a.paid_sequence=945;
    assert(a.Push("DrawMesh",ok));
    a.Close_World();
    assert(a.Push("MovieUpload",ok));
    a.Movie_Write(true,true);
    assert(a.Push("EndScene",ok));
    assert(!Completed_Movie(*src,S_OK).serial);
    std::thread worker([&] { a.Execute(); });
    worker.join();
    auto receipt=[&]{ return Completed_Movie(*src,S_OK); };
    assert(receipt().serial==61 && !Completed_Movie(*src,S_PRESENT_OCCLUDED).serial);
    channel.joined=false; assert(!receipt().serial); channel.joined=true;
    src->issued=false; assert(!receipt().serial); src->issued=true;
    a.source=&b; assert(!receipt().serial); a.source=nullptr;
    a.view_source=&b; assert(!receipt().serial); a.view_source=nullptr;
    ++a.result.errors; assert(!receipt().serial); --a.result.errors;
    ++resource_revision; assert(!receipt().serial); --resource_revision;
    display_updates.Begin(&marker);
    assert(!receipt().serial);
    display_updates.End(&marker,S_OK);
    b.previous_movie=receipt();
    assert(!paid.Attach(b) && !a.Publishing_Assets() && !Offscreen_Candidate(*src,S_PRESENT_OCCLUDED));
    assert(paid.Begin_Endpoint(b,paid.scene,946));
    auto reject=[&] {
        assert(paid.Begin_Endpoint(b,paid.scene,945));
        assert(!b.endpoint_only && !b.tick_geometry && !b.tick_material);
    };
    ++b.serial; reject(); --b.serial;
    ++b.frame; reject(); --b.frame;
    ++b.generation; reject(); --b.generation;
    ++resource_revision; reject(); --resource_revision;
    auto page=paid.geometry;
    paid.geometry=std::shared_ptr<void>(page.get(),[](void*){});
    reject();
    paid.geometry=page;
    page=std::exchange(paid.material,std::make_shared<int>(2));
    reject();
    paid.material=page;
    a.Movie_Write(true);
    assert(!receipt().serial && !a.movie_command);
    resource_revision=prior+1;
    a.Clear();
    assert(!a.paid_sequence && !a.movie_command && !a.result.movie_written && a.movie_sky_values.expired());
    assert(!sky.Attach(b,sky.scene) && !sky.Attach(b,sky.scene,&paid,944));
    auto pins=sky.geometry;
    sky.geometry=std::shared_ptr<const mesh_inputs::Sky_Page>(pins.get(),[](auto*){});
    assert(!sky.Attach(b,sky.scene,&paid,945));
    sky.geometry=pins;
    ++resource_revision; assert(!sky.Attach(b,sky.scene,&paid,945)); --resource_revision;
    // A main-world proof never suffices for sky values. A recycled
    // address or same control block with a different pointer also fails.
    auto checked=b.previous_movie.sky_values;
    assert(checked.lock()==sky.material);
    b.previous_movie.sky_values.reset();
    assert(sky.Attach(b,sky.scene,&paid,945) && b.sky_geometry==pins);
    assert(!a.sky_material && !b.sky_material && sky.material.use_count()==1);
    b.sky_geometry.reset();
    b.previous_movie.sky_values=checked;
    auto original=sky.material;
    sky.material=std::shared_ptr<const void>(original.get(),[](const void*){});
    assert(sky.Attach(b,sky.scene,&paid,945) && !b.sky_material);
    b.sky_geometry.reset();
    sky.material=std::shared_ptr<const void>(original,&marker);
    assert(sky.Attach(b,sky.scene,&paid,945) && !b.sky_material);
    b.sky_geometry.reset();
    sky.material=original;
    assert(sky.Attach(b,sky.scene,&paid,945) && b.sky_material==original);
    assert(b.previous_movie.serial && !b.tick_geometry && !b.endpoint_only);
    assert(!paid.Begin_Endpoint(b,paid.scene,945));
    assert(b.Endpoint_Assets() && !b.previous_movie.serial && b.revision==prior+1 &&
        paid.revision==prior && !b.Publishing_Assets() && !b.View_Assets());
    b.Close_Endpoint(62);
    b.Clear();
    reject();
    b.Movie_Write(false);
    assert(!b.movie_command && resource_revision==prior+2);
    resource_revision=prior;
    channel.joined=joined;
    share_assets=sharing;
}

static void Check_Sky_Attachment(Marker& marker) {
    Tape tape;
    tape.serial=91;
    tape.begins=1;
    Sky_Assets sky;
    sky.sync=tape.frame=5;
    sky.scene={31,4,78,1};
    sky.device=tape.device=channel.real;
    sky.generation=tape.generation=channel.generation;
    sky.revision=resource_revision;
    sky.geometry=std::make_shared<mesh_inputs::Sky_Page>();
    sky.material=std::make_shared<int>(91);
    tape.sky_material=std::make_shared<int>(90);
    assert(!sky.Attach(tape,sky.scene) && tape.sky_material!=sky.material && !tape.sky_geometry);
    tape.sky_material.reset();
    auto reject=[&](Asset_Scene key) {
        assert(!sky.Attach(tape,key) && !tape.sky_geometry && !tape.sky_material);
    };
    reject({31,4,79,1});
    reject({31,4,78,2});
    reject({32,4,78,1});
    ++tape.frame; reject(sky.scene); --tape.frame;
    ++tape.generation; reject(sky.scene); --tape.generation;
    ++resource_revision; reject(sky.scene); --resource_revision;
    tape.source=&tape; reject(sky.scene); tape.source=nullptr;
    tape.offer=true; reject(sky.scene); tape.offer=false;
    display_updates.Begin(&marker);
    reject(sky.scene);
    display_updates.End(&marker,S_OK);
    assert(sky.Attach(tape,sky.scene) && !sky.Attach(tape,sky.scene));
    assert(!tape.tick_geometry && !tape.geometry_page && !tape.endpoint_only);
    assert(tape.sky_material==sky.material && !tape.tick_material && !tape.material_page);
    std::weak_ptr<const void> retained=sky.geometry,values=sky.material;
    sky={};
    assert(!retained.expired() && !values.expired());
    tape.Clear();
    assert(retained.expired() && values.expired());
}

static void Check_Endpoint_Attachment(Marker& marker) {
    Check_Sky_Attachment(marker);
    Tape tape;
    tape.serial=72;
    tape.begins=1;
    Paid_Assets paid;
    paid.sync=tape.frame=7;
    paid.scene={23,2,48,4};
    paid.generation=tape.generation=channel.generation;
    paid.revision=resource_revision;
    paid.device=tape.device=channel.real;
    paid.geometry=std::make_shared<int>(11);
    paid.material=std::make_shared<int>(33);
    auto reject=[&](Asset_Scene scene) {
        assert(paid.Begin_Endpoint(tape,scene));
        assert(!tape.endpoint_only && !tape.Endpoint_Assets() && !tape.tick_geometry && !tape.tick_material);
    };
    reject({23,2,49,4});
    reject({23,2,48,5});
    reject({23,3,48,4});
    reject({24,2,48,4});
    ++tape.frame; reject(paid.scene); --tape.frame;
    ++tape.generation; reject(paid.scene); --tape.generation;
    ++resource_revision; reject(paid.scene); --resource_revision;
    tape.device=nullptr; reject(paid.scene); tape.device=channel.real;
    tape.offer=true; reject(paid.scene); tape.offer=false;
    tape.source=&tape; reject(paid.scene); tape.source=nullptr;
    tape.view_source=&tape; reject(paid.scene); tape.view_source=nullptr;
    tape.ends=1; reject(paid.scene); tape.ends=0;
    display_updates.Begin(&marker);
    reject(paid.scene);
    display_updates.End(&marker,S_OK);
    assert(!paid.Begin_Endpoint(tape,paid.scene));
    assert(tape.Endpoint_Assets() && !tape.Publishing_Assets() && !tape.View_Assets());
    assert(paid.Begin_Endpoint(tape,paid.scene) && !paid.Attach(tape));
    tape.Close_Endpoint(71);
    assert(tape.Endpoint_Assets());
    ++resource_revision;
    assert(!tape.Endpoint_Assets());
    --resource_revision;
    tape.Close_Endpoint(72);
    assert(!tape.Endpoint_Assets() && tape.endpoint_only && paid.Begin_Endpoint(tape,paid.scene));
    std::weak_ptr<void> mesh=paid.geometry,material=paid.material;
    paid={};
    assert(!mesh.expired() && !material.expired());
    tape.Clear();
    assert(!tape.endpoint_only && !tape.endpoint_open && mesh.expired() && material.expired());
}

static void Check_Paid_Attachment(Paid_Assets& paid,Tape& first,Tape& next,Marker& other) {
    auto refused=[&](Tape& tape) {
        const auto mesh=tape.tick_geometry,material=tape.tick_material;
        assert(!paid.Attach(tape));
        assert(tape.tick_geometry==mesh && tape.tick_material==material);
    };
    paid.device=first.device;
    paid.generation=first.generation;
    paid.revision=resource_revision;
    first.offer=true;
    assert(first.Publishing_Assets());
    paid.geometry=std::make_shared<int>(41);
    refused(first);
    paid.material=std::move(paid.geometry);
    refused(first);
    paid.geometry=std::make_shared<int>(43);
    paid.device=reinterpret_cast<IDirect3DDevice9*>(&other);
    refused(first);
    first.device=paid.device=nullptr;
    refused(first);
    first.device=paid.device=channel.real;
    ++paid.generation;
    refused(first);
    first.generation=paid.generation=0;
    refused(first);
    first.generation=paid.generation=channel.generation;

    // An earlier tick cannot populate even a fresh, otherwise valid offer.
    first.revision=++resource_revision;
    assert(first.Publishing_Assets());
    refused(first);
    first.revision=--resource_revision;
    display_updates.Begin(&other);
    refused(first);
    display_updates.End(&other,S_OK);
    first.rejected="nested_scene";
    refused(first);
    first.rejected=nullptr;
    first.offer=false;
    refused(first);
    assert(next.View_Assets()==&first);
    refused(next); // A valid source tape has not yet acquired the tick pages.

    first.offer=true;
    first.tick_geometry=std::make_shared<int>(1);
    refused(first);
    first.tick_material=std::move(first.tick_geometry);
    refused(first);
    first.tick_material.reset();
    assert(paid.Attach(first));
    assert(first.tick_geometry==paid.geometry && first.tick_material==paid.material);
    refused(first); // A nested seal cannot replace the outer publication.
    first.offer=false;
    assert(next.View_Assets()==&first);
    paid.geometry=std::make_shared<int>(43);
    refused(next); // Equal contents from a different publication are insufficient.
    paid.geometry=first.tick_geometry;
    paid.material=std::make_shared<int>(41);
    refused(next);
    paid.material=first.tick_material;
    assert(paid.Attach(next));
    assert(next.tick_geometry==first.tick_geometry && next.tick_material==first.tick_material);
    refused(next);
}

static void Check_Translated_Views(Marker (&markers)[3]) {
    Camera_Geometry a{};
    a.Transform[0]=a.Transform[5]=a.Transform[10]=1;
    a.Inverse[0]=a.Inverse[5]=a.Inverse[10]=1;
    a.Near=.1f;
    a.Far=500.f;
    auto b=a;
    assert(!Translated_View(a,b));
    b.Transform[3]=2;
    b.Inverse[3]=-2;
    b.Frustum[0]=1;
    b.FullFrustum[0]=1;
    assert(Translated_View(a,b));
    auto changed=b;
    changed.Transform[1]=.01f;
    assert(!Translated_View(a,changed));
    changed=b; changed.Inverse[5]=.5f;
    assert(!Translated_View(a,changed));
    changed=b; changed.Near=.25f;
    assert(!Translated_View(a,changed));
    changed=b; changed.Projection[0]=2;
    assert(!Translated_View(a,changed));
    changed=b; changed.Viewport[2]=1;
    assert(!Translated_View(a,changed));
    changed=b; changed.HasClip=1;
    assert(!Translated_View(a,changed));
    changed=b; changed.Orthographic=1;
    assert(!Translated_View(a,changed));
    changed=b; changed.Transform[7]=64;
    assert(!Translated_View(a,changed));

    auto& source=channel.slots[0];
    auto& later=channel.slots[1];
    auto& first=source.tape;
    auto& next=later.tape;
    scene_reuse=true;
    first.serial=33;
    next.serial=34;
    first.frame=next.frame=20;
    first.generation=next.generation=channel.generation;
    first.device=next.device=channel.real;
    first.world.alpha=.25f;
    first.revision=resource_revision;
    next.begins=1;
    capturing=&next;
    channel.current=&later;
    assert(!Pin_View(33,.5f));
    channel.available=&source;
    assert(!Pin_View(33,.5f)); // no entry saved
    Scene_Entry saved;
    saved.acquired=true;
    source.entry=&saved;
    assert(!Pin_View(33,.25f) && !Pin_View(33,1.1f));
    assert(!Pin_View(32,.5f));
    ++next.frame;
    assert(!Pin_View(33,.5f));
    --next.frame;
    ++next.generation;
    assert(!Pin_View(33,.5f));
    --next.generation;
    ++next.serial;
    assert(!Pin_View(33,.5f));
    --next.serial;
    ++first.revision;
    assert(!Pin_View(33,.5f));
    --first.revision;
    next.uploaded=true;
    assert(!Pin_View(33,.5f));
    next.uploaded=false;
    display_updates.Begin(&markers[0]);
    assert(!Pin_View(33,.5f));
    display_updates.End(&markers[0],S_OK);
    assert(channel.available==&source && !later.Dependent() && !next.view_open);
    // A zero target count rejects output before touching the sentinel device.
    assert(!Pin_View(33,.5f) && !channel.available);

    // Exercise the pin independently of native output queries. Even with
    // a completed source marker a quarantined dependent must retain both.
    channel.available=&source;
    channel.Pin_Available_View();
    assert(!channel.available && channel.Pinned(source) && !channel.Pinned(later));
    assert(next.view_open && next.view_source==&first && !next.source && !next.offer);
    assert(!next.View_Assets());
    share_assets=true;
    assert(next.View_Assets()==&first);
    first.offer=true;
    assert(first.Publishing_Assets() && !next.View_Assets());
    first.offer=false;
    ++next.generation;
    assert(!next.View_Assets());
    --next.generation;
    ++next.serial;
    assert(!next.View_Assets());
    --next.serial;
    ++first.revision;
    assert(!next.View_Assets());
    --first.revision;
    display_updates.Begin(&markers[2]);
    assert(!next.View_Assets());
    display_updates.End(&markers[2],S_OK);
    assert(next.View_Assets()==&first);
    Paid_Assets paid;
    Check_Endpoint_Attachment(markers[2]);
    Check_Paid_Attachment(paid,first,next,markers[2]);
    std::weak_ptr<void> tick_mesh=paid.geometry,tick_material=paid.material;
    paid={}; // The next paid update can discard its owner before either query retires.
    assert(!tick_mesh.expired() && !tick_material.expired());
    first.geometry_page=std::make_shared<int>(19);
    first.material_page=std::make_shared<int>(37);
    std::weak_ptr<void> mesh=first.geometry_page,materials=first.material_page;
    assert(!Open_World(.5f));
    next.view_open=false;
    channel.available=&source;
    assert(!Pin_View(33,.5f) && !Reuse_World(33,.5f));
    capturing=nullptr;
    channel.current=channel.available=nullptr;
    channel.Retire(source);
    markers[0].ready=true;
    markers[1].broken=true;
    channel.Retire(later);
    assert(!Drain("view_quarantine"));
    assert(!mesh.expired() && !materials.expired() && !next.View_Assets());
    assert(!tick_mesh.expired() && !tick_material.expired());
    assert(first.tick_geometry && first.tick_geometry==next.tick_geometry);
    assert(first.tick_material && first.tick_material==next.tick_material);
    assert(source.busy && later.busy && channel.Pinned(source) && first.device==channel.real);
    markers[1].broken=false;
    markers[1].immediate=true;
    assert(Drain("view_retire"));
    assert(mesh.expired() && materials.expired());
    assert(tick_mesh.expired() && tick_material.expired());
    assert(!first.tick_geometry && !first.tick_material && !next.tick_geometry && !next.tick_material);
    share_assets=false;
    assert(!source.busy && !later.busy && !channel.Pinned(source) && !later.Dependent());
    assert(!next.view_open && !first.device && !next.device);
    markers[1].immediate=false;
    channel.failed=false;
    scene_reuse=false;
    for (unsigned i=0;i<3;++i) channel.slots[i].done=&markers[i];
}

template<class T> concept Can_Freeze=requires (T input) { frame_device_detail::device_call::Freeze(input); };
struct Borrowed { unsigned* original; };
static_assert(!Can_Freeze<float*> && !Can_Freeze<const void*> && !Can_Freeze<Borrowed> &&
              !frame_device_detail::device_call::Layout<Borrowed>);

static HRESULT Check_Inputs(IDirect3DDevice9* device,unsigned count,const float* rows,
                            const void* bytes,const RECT* optional,IDirect3DQuery9* pin) noexcept {
    assert(device && GetCurrentThreadId()!=owner && count==4 && !optional && pin);
    assert(rows[0]==4.f && rows[3]==19.f && static_cast<const unsigned char*>(bytes)[2]==42);
    return S_OK;
}
static void Check_Device_Inputs(Marker& marker) {
    namespace call=frame_device_detail::device_call;
    struct Baseline {
        Marker* vertex=nullptr;
        HRESULT status=S_OK;
        HRESULT GetVertexShader(IDirect3DVertexShader9** out) noexcept {
            if (vertex) vertex->AddRef();
            *out=reinterpret_cast<IDirect3DVertexShader9*>(vertex);
            return status;
        }
    } baseline;
    assert(Fixed_Vertex_Baseline(&baseline));
    baseline.status=E_FAIL;
    assert(!Fixed_Vertex_Baseline(&baseline));
    const auto pins=marker.refs;
    baseline.vertex=&marker;
    assert(!Fixed_Vertex_Baseline(&baseline) && marker.refs==pins);
    baseline.status=S_OK;
    assert(!Fixed_Vertex_Baseline(&baseline) && marker.refs==pins);
    auto* source=static_cast<float*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    assert(source);
    source[0]=4.f;
    source[3]=19.f;
    auto* bytes=reinterpret_cast<unsigned char*>(source+4);
    bytes[2]=42;
    Tape packet;
    assert(packet.Init(4096) && !capturing && !awaiting);
    packet.device=channel.real;
    capturing=&packet;
    const auto refs=marker.refs;
    assert(call::Emit<Check_Inputs>(packet.device,"TestInputs",4u,call::Read(source,4),
        call::Bytes(bytes,3),call::Read(static_cast<const RECT*>(nullptr),0),
        call::Pin(static_cast<IDirect3DQuery9*>(&marker)))==S_OK);
    capturing=nullptr;
    assert(marker.refs==refs+1 && packet.count==1);
    DWORD old=0;
    assert(VirtualProtect(source,4096,PAGE_NOACCESS,&old));
    std::thread reader([&]{packet.Execute();});
    reader.join();
    assert(!packet.result.errors && marker.refs==refs+1);
    packet.Clear();
    assert(marker.refs==refs && VirtualFree(source,0,MEM_RELEASE));
}

static void Check_Display_Admission(Marker (&markers)[3]) {
    auto& q=channel;
    const auto before=q.serial;
    display_updates.Begin(&markers[0]);
    Arm(true,701);
    Begin();
    assert(!Recording() && !q.current && !awaiting && q.serial==before);
    display_updates.End(&markers[0],S_OK);
    for (bool dependent:{false,true}) {
        Arm(true,702);
        independent_registers=dependent;
        Begin();
        independent_registers=false;
        assert(camera_offers==unsigned(dependent));
        assert(Recording() && q.current && !q.current->Dependent());
        if (dependent) capturing->view_source=&q.slots[2].tape;
        unsigned returned=0;
        auto on_owner=[&](IDirect3DDevice9*) noexcept {
            assert(GetCurrentThreadId()==owner);
            ++returned;
            return S_OK;
        };
        Record("BeginScene",on_owner);
        Record("DrawPrimitive",on_owner);
        Record("EndScene",on_owner);
        auto* slot=q.current;
        assert(slot!=&q.slots[2]);
        display_updates.Begin(&markers[1]);
        assert(!Seal() && !Recording() && !awaiting && !q.current);
        assert(returned==3 && slot->busy && slot->issued);
        display_updates.End(&markers[1],dependent ? E_FAIL : S_OK);
        assert(display_updates.Closed()!=dependent);
        markers[slot-q.slots].ready=true;
        q.Release(*slot);
    }
    Arm(true,703);
    Begin();
    assert(!Recording() && !q.current && !awaiting && !display_updates.Closed());
    display_updates={}; // Isolate the synthetic failed unlock from subsequent cases.
    Arm(true,704);
    Begin();
    assert(capturing);
    auto* open=q.current;
    capturing->endpoint_only=capturing->endpoint_open=true;
    unsigned returned=0;
    auto on_owner=[&](IDirect3DDevice9*) noexcept {
        assert(GetCurrentThreadId()==owner);
        ++returned;
        return S_OK;
    };
    Record("BeginScene",on_owner);
    Record("DrawPrimitive",on_owner);
    Record("EndScene",on_owner);
    assert(!Seal() && returned==3 && !awaiting && !q.current);
    assert(open->busy && open->issued);
    markers[open-q.slots].ready=true;
    q.Release(*open);
}
static void Check_Paid_Inheritance() {
    Paid_Assets current;
    current.device=reinterpret_cast<IDirect3DDevice9*>(1);
    current.generation=4;
    current.scene={1,2,3,4};
    current.sync=101;
    auto prior=current;
    --prior.sync;
    prior.geometry=std::make_shared<int>(1);
    prior.material=std::make_shared<int>(2);
    prior.parts=110;
    auto reject=[&](auto change) {
        auto copy=prior;
        change(copy);
        assert(!current.Inherit(copy) && !current.geometry && !current.material);
    };
    reject([](auto& x){ ++x.scene.layer; });
    reject([](auto& x){ ++x.scene.epoch; });
    reject([](auto& x){ ++x.scene.birth; });
    reject([](auto& x){ ++x.scene.membership; });
    reject([](auto& x){ ++x.generation; });
    reject([](auto& x){ ++x.revision; });
    reject([](auto& x){ --x.sync; });
    reject([](auto& x){ x.device=nullptr; });
    reject([](auto& x){ x.material.reset(); });
    reject([](auto& x){ x.age=29; });
    display_updates.Begin(&current);
    assert(!current.Inherit(prior));
    display_updates.End(&current,S_OK);
    prior.age=28;
    assert(current.Inherit(prior) && current.geometry==prior.geometry &&
           current.material==prior.material && current.age==29 && current.parts==110);
    assert(!current.Inherit(prior));
    prior={};
    assert(current.geometry.use_count()==1 && current.material.use_count()==1);
}

// Discard the complete tick publication before dispatch. Only the
// retiring tape can keep the geometry and texture page alive.
struct Sky_Pins {
    std::weak_ptr<const void> geometry,material;
    void Attach(Tape& tape) {
        Sky_Assets sky;
        sky.sync=tape.frame;
        sky.scene={31,4,78,1};
        sky.device=tape.device;
        sky.generation=tape.generation;
        sky.revision=resource_revision;
        sky.geometry=std::make_shared<mesh_inputs::Sky_Page>();
        sky.material=std::make_shared<int>(91);
        const bool old=std::exchange(share_assets,true);
        assert(sky.Attach(tape,sky.scene));
        share_assets=old;
        geometry=sky.geometry;
        material=sky.material;
        sky={};
        Check(true);
    }
    void Check(bool alive) const {
        assert(geometry.expired()==!alive && material.expired()==!alive);
    }
};

int main() {
    Check_Paid_Inheritance();
    Marker markers[3];
    auto* identity=reinterpret_cast<IDirect3DDevice9*>(&markers[0]);
    channel.real=identity;
    channel.generation=1;
    channel.owner=owner;
    channel.worker=true;
    channel.baseline=[](Tape&,IDirect3DDevice9*) noexcept { return true; };
    auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
    for (unsigned i=0;i<3;++i) {
        channel.slots[i].done=&markers[i];
        assert(channel.slots[i].tape.Init(4096));
    }
    frame_state_detail::Output_State lhs,rhs;
    lhs.targets=rhs.targets=1;
    assert(lhs.Same_Output(rhs));
    rhs.viewport.Width=1280;
    assert(!lhs.Same_Output(rhs));
    rhs.viewport=lhs.viewport;
    rhs.scissor.bottom=720;
    assert(!lhs.Same_Output(rhs));
    rhs.scissor=lhs.scissor;
    rhs.targets=2;
    assert(!lhs.Same_Output(rhs));
    channel.available=&channel.slots[2];
    Invalidate_Window_Output();
    assert(!channel.available);
    channel.available=&channel.slots[2];
    Begin();
    assert(!channel.available);
    {
        Display_Publication writer,primary,second;
        auto* radar=&markers[0];
        auto* grid=&markers[1];
        auto refs=radar->refs;
        {
            Display_Writer write(radar,Display_Layer::Minimap);
            assert(Display_Writer::Kind(radar)==Display_Layer::Minimap);
            assert(Display_Writer::Kind(grid)==Display_Layer::Unknown);
            writer.Add(radar,Display_Writer::Kind(radar));
        }
        assert(Display_Writer::Kind(radar)==Display_Layer::Unknown);
        writer.Add(grid,Display_Layer::Grid);
        primary.Publish(writer,2,7);
        assert(!writer.count && radar->refs==refs+1);
        writer.Add(radar,Display_Layer::Minimap);
        second.Publish(writer,3,7);
        assert(!second.Check(primary,3,7) && radar->refs==refs+2);
        assert(second.Check(primary,4,7) && second.Check(primary,3,8));
        writer.Add(grid,Display_Layer::Minimap);
        second.Publish(writer,3,7);
        assert(second.Check(primary,3,7) && radar->refs==refs+1);
        writer.Add(radar,Display_Layer::Unknown);
        second.Publish(writer,3,7);
        assert(second.Check(primary,3,7));
        for(unsigned i=0;i<17;++i) writer.Add(grid,Display_Layer::Grid);
        assert(writer.invalid && writer.count==16);
        writer={};
        second={};
        primary={};
        assert(radar->refs==refs && grid->refs==refs);
    }
    Display_Updates changes;
    changes.Begin(&markers[0]);
    changes.Begin(&markers[1]);
    changes.End(&markers[0],S_OK);
    assert(!changes.Closed() && changes.version==1);
    changes.End(&markers[1],S_OK);
    assert(changes.Closed() && changes.version==2);
    changes.Begin(&markers[0]);
    changes.End(&markers[0],E_FAIL);
    assert(!changes.Closed() && changes.version==2);
    Check_World_Commands();
    Check_Sealed_Playback();
    Check_Resample();
    Check_Body();
    Check_Offscreen(markers[0]);
    Check_Movie_Transition(markers[0]);
    Check_Translated_Views(markers);
    Check_Device_Inputs(markers[0]);
    Check_Display_Admission(markers);
    Test_Optional_Arena(channel.slots[0].tape,channel.slots[1].tape);
    unsigned retired=0;
    DWORD worker=0;
    Sky_Pins pins[3];
    std::atomic<unsigned> progress{0};
    std::atomic<bool> release{false},started{false};
    for (unsigned i=1;i<=3;++i) {
        Arm(true,i);
        Begin();
        assert(Recording());
        assert(!Before_Frame() && !Before_Display_Change());
        assert(!Drain("mid_scene") && Recording());
        { Capture nested(true,99); assert(!nested.Publish() && Recording()); }
        Record("BeginScene",ok);
        pins[i-1].Attach(*capturing);
        assert(Before_Mesh_Read()==S_OK && Recording() && !awaiting);
        assert(!capturing->adopted && !capturing->Admit_Upload(0));
        assert(capturing->Admit_Upload(4096) && !capturing->Admit_Upload(1));
        assert(!capturing->Admit_Upload(SIZE_MAX) && capturing->adopted==4096);
        auto data=std::make_unique<unsigned char[]>(4096);
        data[0]=data[4095]=static_cast<unsigned char>(i);
        Record("UploadVertexBuffer",[owned=std::move(data),i](IDirect3DDevice9*) noexcept {
            assert(owned[0]==i && owned[4095]==i);
            return S_OK;
        });
        assert(!data);
        unsigned input=i;
        auto* copy=static_cast<unsigned*>(Copy(&input,sizeof input));
        assert(copy);
        auto held=std::shared_ptr<Lifetime>(new Lifetime{retired});
        Record("DrawPrimitive",[held,copy,i,identity,&worker,&progress,&release,&started](IDirect3DDevice9* d) noexcept -> HRESULT {
            assert(d==identity && *copy==i && GetCurrentThreadId()!=owner);
            if (!worker) worker=GetCurrentThreadId();
            assert(worker==GetCurrentThreadId());
            if (i==1) {
                started.store(true);
                while (!release.load()) Sleep(1);
                Sleep(10);
            }
            progress.store(i);
            return S_OK;
        });
        Record("EndScene",ok);
        held.reset();
        input=42;
        assert(Seal() && awaiting && !Recording());
        if (i==2) {
            std::thread other([] { Drain("rejected"); });
            other.join();
            assert(awaiting && channel.current);
            Sleep(25);
            assert(Readback()==S_OK && awaiting && presents==1);
            Barrier("nested_api");
            assert(awaiting && presents==1);
            assert(Ready(2000) && awaiting && presents==1);
            Complete("ready");
            assert(!awaiting && presents==2 && progress.load()==2);
        }
        Tick_Begin(i+1);
        if (i==1) {
            const auto deadline=GetTickCount64()+2000;
            while (!started.load() && GetTickCount64()<deadline) Sleep(1);
            assert(started.load() && progress.load()==0);
            assert(!Ready(1));
            assert(awaiting && !presents);
            assert(!channel.tick_fence);
        }
        if (i==3) Sleep(25);
        Tick_End();
        const auto frozen_end=channel.tick_fence;
        assert(frozen_end>=channel.tick_start);
        Poll_Presentation("after_mode");
        if (i==1) {
            // Simulation can finish other phases while the draw is blocked.
            assert(awaiting && !presents && !progress.load());
            // Even a read-only D3D vertex lock cannot overlap a draw.
            // The owner retains the packet and its pins after the join.
            const auto prior=channel.submitted;
            const auto reclaimed=channel.reclaimed;
            assert(prior==reclaimed && !channel.cancelled);
            std::thread unblock([&]{ Sleep(10); release.store(true); });
            assert(Before_Mesh_Read()==S_OK && channel.joined && awaiting);
            assert(progress.load()==1 && !retired && !presents);
            assert(channel.submitted==prior+1 && channel.reclaimed==reclaimed && !channel.cancelled);
            assert(channel.current->busy && channel.current->issued);
            pins[0].Check(true);
            unblock.join();
            assert(Ready(2000) && channel.tick_fence==frozen_end);
            Poll_Presentation("after_script");
        }
        if (i==3) assert(Before_Frame());
        assert(progress.load()==i && !retired && presents==i);
        for (unsigned j=0;j<i;++j) pins[j].Check(true);
    }
    channel.inside=true;
    assert(!Before_Frame() && !Before_Display_Change());
    channel.inside=false;
    Arm(true,4);
    Begin();
    assert(!Recording() && !retired);
    markers[0].ready=true;
    Arm(true,5);
    Begin();
    assert(Recording() && retired==1 && !capturing->adopted);
    pins[0].Check(false);
    pins[1].Check(true);
    pins[2].Check(true);
    unsigned executed=0;
    Record("DrawPrimitive",[&](IDirect3DDevice9*) noexcept { ++executed; return S_OK; });
    assert(!Reserve(5000) && !Recording() && executed==1);
    assert(!Before_Frame() && !Before_Display_Change() && !Drain("after_prefix"));
    assert(!Seal() && Before_Frame() && Before_Display_Change());
    for (auto& marker:markers) marker.ready=true;
    Arm(true,6);
    Begin();
    Record("DrawPrimitive",ok);
    assert(!Seal() && !awaiting);
    markers[0].ready=true;
    Arm(true,7);
    Begin();
    bool closed=false;
    Record("BeginScene",ok);
    Record("Upload",[](IDirect3DDevice9*) noexcept { return E_FAIL; });
    Record("DrawPrimitive",[&](IDirect3DDevice9*) noexcept { ++executed; return S_OK; });
    Record("EndScene",[&](IDirect3DDevice9*) noexcept { closed=true; return S_OK; });
    assert(Seal());
    assert(Before_Mesh_Read()==E_FAIL && channel.joined && awaiting);
    assert(Readback()==E_FAIL);
    assert(awaiting && presents==3 && channel.current);
    Complete("failure");
    assert(channel.failed && closed && executed==1 && presents==3 && Consume_Failure()==S_OK);
    markers[0].ready=true;
    const auto generation=channel.generation;
    assert(Drain("retire") && channel.generation!=generation && retired==3);
    for (const auto& pin:pins) pin.Check(false);
    // A failed Issue must not recycle even when the previous query read S_OK.
    channel.failed=false;
    channel.slots[0].done=&markers[0];
    markers[0].broken=true;
    Arm(true,8);
    Begin();
    Record("BeginScene",ok);
    pins[0].Attach(*capturing);
    auto keep=std::shared_ptr<Lifetime>(new Lifetime{retired});
    Record("DrawPrimitive",[keep](IDirect3DDevice9*) noexcept { return S_OK; });
    keep.reset();
    Record("EndScene",ok);
    assert(Seal());
    assert(Ready(2000));
    Complete("ready");
    assert(channel.failed && !Drain("failed_marker") && retired==3);
    pins[0].Check(true);
    markers[0].broken=false;
    markers[0].immediate=true;
    assert(Drain("retry") && retired==4);
    pins[0].Check(false);
    // Reproduce device loss during the owner drain. Ordinary drains and
    // non-owner notifications cannot resume submission. A fresh generation
    // must create its own query and cannot replay the cancelled packet.
    Resources_Restored();
    assert(channel.failed);
    channel.failed=false;
    const auto prior=channel.generation;
    channel.slots[0].done=&markers[0];
    Arm(true,9);
    Begin();
    assert(Recording());
    Record("BeginScene",ok);
    Record("DrawPrimitive",ok);
    Record("EndScene",ok);
    assert(Seal());
    Complete("before_loss");
    markers[0].lost=true;
    assert(Drain("lost") && !channel.failed && channel.needs_restore);
    assert(!Ready_For_Load());
    assert(markers[0].refs==1 && channel.generation>prior && !channel.submitted);
    assert(Drain("nested_reset"));
    Arm(true,10);
    Begin();
    assert(!Recording() && channel.needs_restore);
    std::thread foreign([]{ Resources_Restored(); });
    foreign.join();
    assert(channel.needs_restore);
    channel.fault=E_FAIL;
    Resources_Restored();
    assert(channel.needs_restore && Consume_Failure()==E_FAIL);
    markers[0].lost=false;
    Resources_Restored();
    assert(!channel.needs_restore && !channel.failed);
    assert(Ready_For_Load());
    channel.slots[0].done=&markers[0];
    Arm(true,11);
    Begin();
    assert(Recording() && capturing->generation==channel.generation);
    Record("BeginScene",ok);
    Record("DrawPrimitive",ok);
    Record("EndScene",ok);
    assert(Seal());
    Complete("restored");
    assert(Drain("after_restore") && markers[0].refs==1 && !channel.failed);
    assert(Check_Submission(S_OK)==S_OK && !channel.failed);
    assert(Check_Submission(E_FAIL)==E_FAIL && channel.failed);
    assert(Check_Submission(D3DERR_DEVICELOST)==D3DERR_DEVICELOST);
    assert(Check_Submission(E_INVALIDARG)==E_INVALIDARG);
    assert(Consume_Failure()==D3DERR_DEVICELOST && Consume_Failure()==S_OK);
    // The bundled backend can report D3D_OK without scheduling a present.
    // Its queue status can also become terminal while event queries remain
    // pending. Do not rely on the D3D9 reset path or on a stale query.
    static bool lost=false;
    channel.failed=false;
    channel.inside=true;
    auto skip=[]() -> std::int32_t { return S_OK; };
    assert(Present_Window(skip)==S_OK); // Native device.
    channel.queue_lost=[](IDirect3DDevice9*) noexcept { return lost; };
    assert(Present_Window(skip)==E_FAIL && channel.failed);
    channel.failed=false;
    auto submit=[]() -> std::int32_t {
        vk_receipts::Enqueue(&channel,12,0);
        return S_OK;
    };
    assert(Present_Window(submit)==S_OK && !channel.failed && !vk_receipts::active);
    assert(Present_Window([]() -> std::int32_t {
        vk_receipts::Enqueue(&channel,13,0);
        vk_receipts::Enqueue(&channel,14,0);
        return S_OK;
    })==E_FAIL && channel.failed);
    channel.failed=false;
    assert(Present_Window([]() -> std::int32_t {
        vk_receipts::Enqueue(&channel,15,1);
        return S_OK;
    })==E_FAIL && channel.failed);
    channel.inside=channel.failed=false;
    for (unsigned i=0;i<2;++i) {
        auto& s=channel.slots[i];
        s.done=&markers[i];
        markers[i].ready=false;
        s.busy=s.issued=true;
    }
    channel.slots[1].tape.view_source=&channel.slots[0].tape;
    channel.submitted=channel.peak=2;
    lost=true;
    assert(Drain("terminal") && channel.terminal && channel.failed && !channel.submitted);
    assert(!Ready_For_Load());
    assert(!channel.slots[1].Dependent() && !channel.slots[0].busy && !channel.slots[1].busy);
    lost=false;
    Resources_Restored();
    assert(Consume_Failure()==D3DERR_DEVICEREMOVED && channel.failed);
    Arm(true,12);
    Begin();
    assert(!Recording());
    Detach();
    assert(retired==4 && !Enabled() && !awaiting);
    assert(Ready_For_Load()); // Legacy, no attached channel.
    // The sentinel cannot be queried through COM. Simulate the initial
    // channel fields of a fresh attachment with no outstanding markers.
    channel.real=identity;
    channel.failed=channel.terminal=false;
    channel.fault=S_OK;
    channel.queue_lost=[](IDirect3DDevice9*) noexcept { return lost; };
    assert(Ready_For_Load());
    std::thread other([]{ assert(!Ready_For_Load()); });
    other.join();
    lost=true;
    assert(Drain("empty") && !channel.terminal);
    assert(!Ready_For_Load() && channel.terminal && channel.failed);
    lost=false;
    assert(!Ready_For_Load() && Consume_Failure()==D3DERR_DEVICEREMOVED);
    Detach();
    for (auto& marker:markers) assert(marker.refs==1);
    std::puts("Delayed producer and consumer, ordered retirement, saturation, capacity fallback and drain passed");
}
