// Standalone MSVC test. Real ACT ledger, recording channel, worker and
// retirement path. The marker controls event completion without a GPU.
#include "game/render/frame_replay.hpp"
#include "game/render/motion_samples.hpp"
#include <cassert>
#include <thread>

void engine::application::Trace_Fork_Campaign_Loop(const char*,bool) {}
namespace engine::graphics {
HRESULT Advance_Render_Frame_Time() { return S_OK; }
std::uint32_t frame_metrics::Current_Id() noexcept { return 1; }
void frame_metrics::Finish() noexcept {}
bool frames::Has_Open_Uploads() noexcept { return false; }
}
using namespace engine::graphics;
using namespace engine::graphics::frames;
namespace life=engine::graphics::mesh_lifetime;

static long long now=0;
static long long Clock() noexcept { return now; }

void Check_Identity() {
    Tape t;
    t.serial=13;
    t.generation=4;
    t.frame=8;
    t.producer=1;
    t.queued=10;
    t.result.thread=2;
    t.result.start=11;
    t.result.end=60;
    t.result.samples=t.draws=2;
    t.meshes=1;
    t.completed[0]=20;
    t.completed[1]=50;
    life::Ledger ledger;
    // Keys are compared as numbers only. All nine have the same hash.
    auto key=[](unsigned k){return reinterpret_cast<void*>(std::uintptr_t(k+1)*0x10010);};
    auto start=[&] {
        ledger.Begin(t.serial,t.generation,Clock);
        now=40;
        auto token=ledger.Observe(key(0));
        ledger.Record(token,t,1,0);
        return token;
    };
    auto finish=[&] {return ledger.Join(t,1,9,30,55,70);};
    const auto token=start();
    for (unsigned i=1;i<8;++i) {
        auto other=ledger.Observe(key(i));
        assert(other.id && other.id!=token.id);
        life::End_Object(key(i),true);
    }
    assert(!ledger.Observe(key(8)).id && ledger.dropped==1);
    life::End_Object(key(8),true);
    assert(ledger.Observe(key(0)).id==token.id);
    life::End_Object(key(0),true);
    auto proof=finish();
    assert(proof.id==token.id && proof.ordinal==1 && proof.draw==50 && proof.destroyed==40);
    assert(proof.Confirm(t,1,71) && !proof.Confirm(t,2,71) && !proof.Confirm(t,1,70));
    ++t.serial;
    assert(!proof.Confirm(t,1,71));
    --t.serial;
    ++t.generation;
    assert(!proof.Confirm(t,1,71));
    --t.generation;

    auto old=start();
    life::End_Object(key(0),false); // replacement without a destructor is no proof
    auto replacement=ledger.Observe(key(0));
    assert(replacement.id!=old.id);
    ledger.Record(old,t,1,0); // callback returned for the old incarnation
    life::End_Object(key(0),true);
    assert(!finish().id);

    start();
    now=29;
    life::End_Object(key(0),true); // before AAY
    now=40;
    life::End_Object(key(0),true);
    assert(!finish().id);

    start();
    motion::tracking.store(true);
    motion::Invalidate(key(0)); // parent/bone and matrix invalidation are not death
    assert(!finish().id);

    start();
    std::thread([&]{life::End_Object(key(0),false);}).join();
    life::End_Object(key(0),true);
    assert(!finish().id);

    for (int k=0;k<9;++k) {
        start();
        life::End_Object(key(0),true);
        auto r=t.result;
        if (k==0) t.result.errors=1;
        if (k==1) --t.result.samples;
        if (k==2) t.result.thread=t.producer;
        if (k==3) t.source=&t;
        if (k==4) ++t.frame;
        if (k==5) ++t.generation;
        if (k==6) ++t.serial;
        if (k==7) t.completed[1]=61;
        if (k==8) t.result.end=75;
        assert(!finish().id);
        t.result=r;
        t.source=nullptr;
        t.frame=8;
        t.generation=4;
        t.serial=13;
        t.completed[1]=50;
    }
    ledger.Begin(13,4,Clock);
    auto bad=ledger.Observe(key(0));
    ledger.Record(bad,t,0,0);
    ledger.Record(bad,t,1,1);
    assert(!ledger.captured);
    life::Ledger::Cancel();
    assert(!life::active && !life::watching.load());
}

struct Event final:IDirect3DQuery9 {
    ULONG refs=1;
    HRESULT status=S_FALSE;
    unsigned issues=0;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { return E_NOTIMPL; }
    D3DQUERYTYPE STDMETHODCALLTYPE GetType() override { return D3DQUERYTYPE_EVENT; }
    DWORD STDMETHODCALLTYPE GetDataSize() override { return sizeof(BOOL); }
    HRESULT STDMETHODCALLTYPE Issue(DWORD flags) override {
        assert(flags==D3DISSUE_END);
        ++issues;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetData(void*,DWORD,DWORD) override { return status; }
};

void Check_Retirement() {
    Event marker;
    channel.real=reinterpret_cast<IDirect3DDevice9*>(&marker);
    channel.owner=GetCurrentThreadId();
    channel.worker=scene_reuse=true;
    channel.lifetimes=std::make_unique<life::Ledger>();
    channel.baseline=[](Tape&,IDirect3DDevice9*) noexcept {return true;};
    auto& slot=channel.slots[0];
    slot.done=&marker;
    assert(slot.tape.Init(4096));
    auto ok=[](IDirect3DDevice9*) noexcept {return S_OK;};
    for (unsigned step=1;step<=2;++step) {
        Arm(true,step);
        Begin();
        assert(life::active && capturing==&slot.tape);
        std::atomic<bool> allow_return=false;
        int object=0;
        auto ticket=life::active->Observe(&object);
        Record("BeginScene",ok);
        Record("DrawMesh",[&allow_return](IDirect3DDevice9*) noexcept {
            const auto deadline=GetTickCount64()+2000;
            while (!allow_return.load() && GetTickCount64()<deadline) Sleep(1);
            return allow_return.load() ? S_OK : E_FAIL;
        });
        life::active->Record(ticket,*capturing,0,0);
        Record("EndScene",ok);
        assert(Seal());
        Sleep(1);
        Tick_Begin(step+1);
        Sleep(1);
        life::End_Object(&object,true);
        allow_return=true;
        assert(Ready(2000));
        Tick_End();
        Complete("test");
        assert(!life::active && marker.issues==step && slot.busy && slot.issued);
        assert(slot.lifetime.id==ticket.id && slot.lifetime.draw>slot.lifetime.destroyed);
        assert(slot.Poll(0)==S_FALSE && slot.lifetime.id);
        marker.status=step==1 ? S_OK : E_FAIL;
        assert(slot.Poll(0)==marker.status && !slot.lifetime.id);
        // A later successful poll cannot bless an earlier failed proof.
        marker.status=S_OK;
        assert(slot.Poll(0)==S_OK && !slot.lifetime.id);
        channel.Release(slot);
        marker.status=S_FALSE;
    }
    assert(Drain("test") && marker.refs==1);
    channel.real=nullptr;
}

int main() {
    Check_Identity();
    Check_Retirement();
    std::puts("Mesh lifetime identity, callback reuse, worker draw and event retirement passed");
}
