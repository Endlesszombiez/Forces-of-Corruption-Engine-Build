// Standalone MSVC C++20 x64. Exercise the real tape, sorted stream and mesh
// submission path against just the D3D9 slots used by these draws.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/frame_mesh.hpp"
#include "game/render/transparent_pass.hpp"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string_view>
#include <thread>

namespace {
using namespace engine::graphics::frames;
using engine::graphics::mesh_inputs::Pins;
using Pass=Transparent_Pass;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Owned phase check failed at line %d\n",line);
    std::abort();
}
#define CHECK(expr) Check(bool(expr),__LINE__)

struct Resource {
    void** vptr=slots;
    void* slots[3]{nullptr,reinterpret_cast<void*>(&Retain),reinterpret_cast<void*>(&Release)};
    ULONG refs=1;
    static ULONG STDMETHODCALLTYPE Retain(Resource* r) { return ++r->refs; }
    static ULONG STDMETHODCALLTYPE Release(Resource* r) { CHECK(r->refs>1); return --r->refs; }
    template<class T> T* As() { return reinterpret_cast<T*>(this); }
};

struct Tuple {
    IDirect3DIndexBuffer9* ib=nullptr;
    IDirect3DVertexBuffer9* vb=nullptr;
    IDirect3DVertexDeclaration9* decl=nullptr;
    UINT stride=0;
    bool operator==(const Tuple&) const=default;
};

struct Device {
    void** vptr=slots;
    void* slots[119]{};
    Resource ib[2],vb[2],decl[2];
    Tuple bound{},expected[16]{};
    unsigned count=0,draws=0,n=0;
    char fail=0,trace[128]{};

    Device() {
        static_assert(sizeof(void*)==8);
        slots[44]=reinterpret_cast<void*>(&Transform);
        slots[51]=reinterpret_cast<void*>(&Light);
        slots[53]=reinterpret_cast<void*>(&Light_Enable);
        slots[49]=reinterpret_cast<void*>(&Material);
        slots[65]=reinterpret_cast<void*>(&Texture);
        slots[57]=reinterpret_cast<void*>(&Render);
        slots[82]=reinterpret_cast<void*>(&Draw);
        slots[87]=reinterpret_cast<void*>(&Declaration);
        slots[100]=reinterpret_cast<void*>(&Stream);
        slots[104]=reinterpret_cast<void*>(&Indices);
    }
    IDirect3DDevice9* Ptr() { return reinterpret_cast<IDirect3DDevice9*>(this); }
    HRESULT Mark(char c) {
        CHECK(n<sizeof trace);
        trace[n++]=c;
        return fail==c ? D3DERR_DEVICELOST : S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Transform(Device* d,D3DTRANSFORMSTATETYPE key,const D3DMATRIX* matrix) {
        D3DMATRIX expected{};
        expected._11=1.f;
        expected._42=-0.f;
        expected._44=key==D3DTS_PROJECTION ? (d->draws ? 1.f : .001f) : float(key);
        CHECK(!std::memcmp(matrix,&expected,sizeof expected));
        CHECK(key==D3DTS_PROJECTION || key==D3DTS_VIEW || key==D3DTS_WORLD);
        return d->Mark(key==D3DTS_PROJECTION ? (d->draws ? 'X' : 'P') : key==D3DTS_VIEW ? 'A' : 'W');
    }
    static HRESULT STDMETHODCALLTYPE Light(Device* d,DWORD index,const D3DLIGHT9* light) {
        D3DLIGHT9 expected{};
        expected.Type=D3DLIGHT_SPOT;
        expected.Range=6.5f;
        expected.Phi=4.25f;
        CHECK(index==2 && !std::memcmp(light,&expected,sizeof expected));
        return d->Mark('L');
    }
    static HRESULT STDMETHODCALLTYPE Light_Enable(Device* d,DWORD index,BOOL enable) {
        CHECK(index==2 && enable==(d->draws ? 0 : -1));
        return d->Mark(enable ? 'Y' : 'Z');
    }
    static HRESULT STDMETHODCALLTYPE Material(Device* d,const D3DMATERIAL9* value) {
        D3DMATERIAL9 expected{};
        expected.Diffuse.g=std::bit_cast<float>(0x7fc05a5au);
        expected.Ambient.b=-0.f;
        expected.Power=17.f+float(d->draws);
        CHECK(!std::memcmp(value,&expected,sizeof expected));
        return d->Mark('M');
    }
    static HRESULT STDMETHODCALLTYPE Render(Device* d,D3DRENDERSTATETYPE key,DWORD value) {
        CHECK(key==D3DRS_ZWRITEENABLE && value<=1);
        return d->Mark(value ? 'R' : 'X');
    }
    static HRESULT STDMETHODCALLTYPE Texture(Device* d,DWORD slot,IDirect3DBaseTexture9* value) {
        CHECK(slot==1 && value);
        return d->Mark('T');
    }
    static HRESULT STDMETHODCALLTYPE Indices(Device* d,IDirect3DIndexBuffer9* value) {
        CHECK(value);
        d->bound.ib=value;
        return d->Mark('I');
    }
    static HRESULT STDMETHODCALLTYPE Stream(Device* d,UINT stream,IDirect3DVertexBuffer9* value,UINT offset,UINT stride) {
        CHECK(!stream && !offset && value && stride);
        d->bound.vb=value;
        d->bound.stride=stride;
        return d->Mark('S');
    }
    static HRESULT STDMETHODCALLTYPE Declaration(Device* d,IDirect3DVertexDeclaration9* value) {
        CHECK(value);
        d->bound.decl=value;
        return d->Mark('V');
    }
    static HRESULT STDMETHODCALLTYPE Draw(Device* d,D3DPRIMITIVETYPE type,INT base,UINT minimum,
                                           UINT vertices,UINT start,UINT triangles) {
        CHECK(type==D3DPT_TRIANGLELIST && !base && !minimum && !start);
        CHECK(d->draws<d->count && vertices==12+d->draws && triangles==4);
        CHECK(d->bound==d->expected[d->draws]);
        ++d->draws;
        return d->Mark('D');
    }
};

// Four page entries, each changing exactly one resource from the previous
// entry. The capture owner drops its page before the first device call.
struct Page { Pins pins[4]; };
struct Fixture {
    Device d;
    std::unique_ptr<Tape> storage=std::make_unique<Tape>();
    Tape& tape=*storage;
    std::shared_ptr<Page> page=std::make_shared<Page>();
    Fixture() {
        CHECK(!capturing && tape.Init(65536));
        for (unsigned i=0;i<4;++i) {
            auto& p=page->pins[i];
            p.indices=d.ib[i>=1].As<IDirect3DIndexBuffer9>();
            p.stream=d.vb[i>=2].As<IDirect3DVertexBuffer9>();
            p.declaration=d.decl[i>=3].As<IDirect3DVertexDeclaration9>();
        }
        tape.serial=17;
        tape.generation=4;
        tape.frame=9;
        tape.controls=_mm_getcsr();
        tape.device=d.Ptr();
        tape.tick_geometry=page;
        tape.tick_material=std::make_shared<unsigned>(1);
        capturing=&tape;
        Mark("BeginScene",'B');
        tape.Start_World(.25f);
        CHECK(tape.Publishing_Assets());
    }
    void Mark(const char* name,char c) {
        CHECK(capturing->Push(name,[c](IDirect3DDevice9* device) noexcept {
            return reinterpret_cast<Device*>(device)->Mark(c);
        }));
    }
    void Mesh_Draw(unsigned entry=0,UINT stride=24,bool bind=true,std::shared_ptr<unsigned> lifetime={}) {
        CHECK(entry<4 && d.count<16);
        const auto& pins=page->pins[entry];
        Mesh mesh{};
        mesh.shared=&pins;
        mesh.paid=true;
        mesh.change_indices=mesh.change_stream=bind;
        mesh.stride=stride;
        mesh.base={int(12+d.count),4};
        mesh.levels=mesh.selected=1;
        d.expected[d.count++]={pins.indices.Get(),pins.stream.Get(),pins.declaration.Get(),stride};
        CHECK(capturing->Push("DrawMesh",[mesh,lifetime](IDirect3DDevice9* device) noexcept {
            return mesh.Submit_View(device,mesh.constants,mesh.change_indices,mesh.change_stream);
        }));
    }
    void State() {
        Pass pass(Pass::Sorted{});
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
    }
    void Execute(std::string_view expected,char failure=0) {
        tape.Close_World();
        Mark("EndScene",'E');
        Mark("SetRenderTarget",'C');
        CHECK(!tape.malformed && !d.n);
        std::weak_ptr<Page> lifetime=page;
        page.reset();
        capturing=nullptr;
        d.fail=failure;
        tape.Execute();
        CHECK(!lifetime.expired());
        const std::string_view actual(d.trace,d.n);
        if (actual!=expected) std::fprintf(stderr,"Expected %.*s, got %.*s\n",
            int(expected.size()),expected.data(),int(actual.size()),actual.data());
        CHECK(actual==expected);
        if (failure) {
            CHECK(tape.result.errors==1 && tape.result.failure==D3DERR_DEVICELOST);
            CHECK(tape.result.lost==D3DERR_DEVICELOST);
        } else CHECK(!tape.result.errors && d.draws==d.count);
        tape.Clear();
        CHECK(lifetime.expired());
        for (unsigned i=0;i<2;++i) CHECK(d.ib[i].refs==1 && d.vb[i].refs==1 && d.decl[i].refs==1);
    }
};

void Material_Order(bool fail) {
    Fixture f;
    D3DMATERIAL9 data{};
    data.Diffuse.g=std::bit_cast<float>(0x7fc05a5au);
    data.Ambient.b=-0.f;
    data.Power=17.f;
    CHECK(!Pass::Material(&data));
    {
        Pass other(8);
        CHECK(!Pass::Material(&data));
    }
    {
        Tape::Phase phase(&f.tape,2);
        Pass sorted(Pass::Sorted{});
        CHECK(!Pass::Material(nullptr));
        CHECK(Pass::Material(&data));
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
        f.Mesh_Draw(0,24,false);
        data.Power=18.f;
        CHECK(Pass::Material(&data));
        f.Mesh_Draw();
        CHECK(phase.Close());
    }
    std::memset(&data,0xff,sizeof data);
    if (fail) f.Execute("BMEC",'M');
    else f.Execute("BMRISVDMDEC");
}

void Fixed_States(char failure,std::string_view expected) {
    Fixture f;
    D3DMATRIX m{};
    m._11=1.f;
    m._42=-0.f;
    D3DLIGHT9 light{};
    light.Type=D3DLIGHT_SPOT;
    light.Range=6.5f;
    light.Phi=4.25f;
    CHECK(!Pass::Light_Enable(2,-1));
    {
        Tape::Phase phase(&f.tape,2,6);
        Pass sorted(Pass::Sorted{});
        CHECK(!Pass::Transform(D3DTS_TEXTURE0,&m));
        CHECK(!Pass::Transform(D3DTS_WORLD,nullptr));
        CHECK(!Pass::Light(2,nullptr));
        m._44=.001f;
        CHECK(Pass::Transform(D3DTS_PROJECTION,&m));
        m._44=float(D3DTS_VIEW);
        CHECK(Pass::Transform(D3DTS_VIEW,&m));
        m._44=float(D3DTS_WORLD);
        CHECK(Pass::Transform(D3DTS_WORLD,&m));
        CHECK(Pass::Light_Enable(2,-1));
        CHECK(Pass::Light(2,&light));
        f.Mesh_Draw(0,24,false);
        CHECK(Pass::Light_Enable(2,FALSE));
        f.Mesh_Draw();
        CHECK(phase.Close());
    }
    {
        Pass sorted(Pass::Sorted{});
        m._44=1.f;
        CHECK(Pass::Transform(D3DTS_PROJECTION,&m));
    }
    std::memset(&m,0xff,sizeof m);
    std::memset(&light,0xff,sizeof light);
    f.Execute(expected,failure);
}

void Projection_Boundary() {
    Fixture f;
    f.Mark("Bias",'N');
    {
        Tape::Phase phase(&f.tape,2,6);
        f.State();
        f.Mesh_Draw(0,24,false);
        f.Mesh_Draw();
        CHECK(phase.Close());
    }
    f.Mark("ResetBias",'X');
    f.Mesh_Draw();
    CHECK(f.tape.result.phase.biased==1 && f.tape.result.phase.near_meshes==2);
    f.Execute("BNRISVDDXISVDEC");
}

void Replay_Block(bool failure,bool saturated=false) {
    Fixture f;
    auto child=std::make_shared<unsigned>(1);
    std::weak_ptr<unsigned> retained=child;
    {
        Tape::Phase phase(&f.tape,2);
        f.State();
        f.Mesh_Draw(0,24,false);
        f.Mesh_Draw(0,24,true,child);
        if (saturated) f.tape.optional_used=1024*1024;
        CHECK(phase.Close());
    }
    child.reset();
    f.tape.Close_World();
    f.Mark("EndScene",'E');
    CHECK(f.tape.result.blocks.compiled==unsigned(!saturated));
    CHECK(f.tape.result.blocks.capacity==unsigned(saturated));
    capturing=nullptr;
    f.page.reset();
    f.tape.Execute();
    CHECK(std::string_view(f.d.trace,f.d.n)=="BRISVDDE");
    CHECK(f.tape.result.blocks.submitted==unsigned(!saturated) && f.tape.result.samples==2);
    CHECK(f.tape.result.phase.ended==1 && f.tape.result.phase.meshes==2);
    f.d.draws=f.d.n=0;
    f.d.bound={};
    f.d.fail=failure ? 'D' : 0;
    auto target=std::make_unique<Tape>();
    target->frame=f.tape.frame;
    target->generation=f.tape.generation;
    target->controls=f.tape.controls;
    target->device=f.tape.device;
    CHECK(target->Resample(f.tape,.75f)==(failure ? D3DERR_DEVICELOST : S_OK));
    CHECK(std::string_view(f.d.trace,f.d.n)==(failure ? "RISVD" : "RISVDD"));
    CHECK(!Pass_Bindings::active && !sampling && sample_alpha<0);
    CHECK(target->result.sampled_phase.began==1 && target->result.sampled_phase.ended==unsigned(!failure));
    CHECK(target->result.sampled_phase.meshes==(failure ? 1u : 2u));
    CHECK(target->result.samples==(failure ? 0u : 2u));
    CHECK(!target->result.phase.began && !target->result.blocks.submitted);
    CHECK(!f.tape.result.sampled_phase.began && f.tape.result.phase.meshes==2 && f.tape.result.samples==2);
    target.reset();
    CHECK(!retained.expired());
    f.tape.Clear();
    CHECK(retained.expired());
    CHECK(f.d.ib[0].refs==1 && f.d.vb[0].refs==1 && f.d.decl[0].refs==1);
}

enum class View_Change { None, Patch, Truncated, Added, Wrong_Pass, Material, Removed, Shifted, Empty, Fail };

void Graphics(Tape& tape) {
    std::thread consumer([play=tape.Commands()]() mutable {
        CHECK(!capturing && !Tape::Playback::In_Range());
        play.Execute();
    });
    consumer.join();
    CHECK(tape.result.thread && tape.result.thread!=GetCurrentThreadId());
}

void Translated(View_Change change) {
    Fixture f;
    Resource blue,red;
    const auto record=[&](bool second) {
        const bool patch=second && (change==View_Change::Patch || change==View_Change::Fail);
        Tape::Phase phase(capturing,2,second && change==View_Change::Wrong_Pass ? 6 : 5);
        Pass sorted(Pass::Sorted{});
        const bool changed=second && change==View_Change::Empty;
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,!changed));
        CHECK(Pass::Texture(1,blue.As<IDirect3DBaseTexture9>()));
        f.Mesh_Draw(second ? 3 : 0,24,false);
        if (!second || (change!=View_Change::Removed && change!=View_Change::Shifted)) {
            // Same prefix, then a different pin and scalar. The new
            // commands must stay between the two destination draws.
            CHECK(Pass::Render(D3DRS_ZWRITEENABLE,!changed));
            if (!second || change!=View_Change::Truncated) {
                CHECK(Pass::Texture(1,(patch ? red : blue).As<IDirect3DBaseTexture9>()));
                CHECK(Pass::Render(D3DRS_ZWRITEENABLE,patch ? 0 : 1));
            }
            if (second && change==View_Change::Added) CHECK(Pass::Render(D3DRS_ZWRITEENABLE,0));
        }
        f.Mesh_Draw(second ? 3 : 0);
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,!changed)); // cleanup
        if (second && change==View_Change::Shifted) {
            // Equal number of slots, wrong type after a shared prefix.
            Pass more(Pass::Sorted{});
            CHECK(Pass::Render(D3DRS_ZWRITEENABLE,0));
        }
        CHECK(phase.Close());
    };
    record(false);
    f.tape.Close_World();
    f.Mark("EndScene",'E');
    capturing=nullptr;
    auto* source=f.tape.library.passes[5];
    CHECK(source && source->length==5 && source->steps);
    for (unsigned i=0;i<source->length;++i) CHECK(!source->steps[i]);
    Graphics(f.tape);
    for (unsigned i=0;i<source->length;++i) {
        CHECK(source->steps[i] && source->steps[i]->sorted_state==(i%2==0));
        if (i) CHECK(source->steps[i-1]->next==source->steps[i]);
    }
    CHECK(!f.tape.result.errors && f.tape.result.phase.meshes==2);
    CHECK(f.tape.result.phase.states==6 && f.tape.result.phase.inherited==1);
    CHECK(blue.refs==3 && red.refs==1);
    const auto original=f.tape.used;
    auto view=std::make_unique<Tape>();
    // Reuse the fixture's tape for the source. Stage the view using
    // the same device and pages, with different geometry in both slots.
    auto& dst=*view;
    CHECK(dst.Init(65536));
    dst.serial=f.tape.serial+1;
    dst.generation=f.tape.generation;
    dst.frame=f.tape.frame;
    dst.controls=f.tape.controls;
    dst.device=f.tape.device;
    dst.view_source=&f.tape;
    dst.view_open=true;
    dst.tick_geometry=f.tape.tick_geometry;
    dst.tick_material=change==View_Change::Material ? std::make_shared<unsigned>(9) : f.tape.tick_material;
    f.d.bound={};
    f.d.n=f.d.draws=f.d.count=0;
    capturing=&dst;
    f.Mark("BeginScene",'B');
    // Exactly one aligned descriptor fits. A second slot table would fail.
    dst.optional_used=1024*1024-((sizeof(Tape::Phase_Block)+15)&~std::size_t(15));
    record(true);
    CHECK(dst.result.blocks.compiled==1 && !dst.result.blocks.capacity);
    CHECK(!dst.Program(change==View_Change::Wrong_Pass ? 6 : 5));
    dst.view_open=false;
    f.Mark("EndScene",'E');
    f.Mark("SetRenderTarget",'C');
    capturing=nullptr;
    const bool missing=change==View_Change::Material || change==View_Change::Wrong_Pass;
    const bool shape=change==View_Change::Removed || change==View_Change::Shifted;
    const bool empty=change==View_Change::Empty;
    const bool matched=!missing && !shape && !empty;
    const auto& p=dst.result.programs;
    CHECK(p.offered==1 && p.missing==unsigned(missing));
    CHECK(!p.shape && !p.empty && !p.matched && !p.submitted);
    const bool fail=change==View_Change::Fail;
    if (fail) f.d.fail='X';
    Graphics(dst);
    CHECK(p.matched==unsigned(matched) && p.empty==unsigned(empty) && p.shape==unsigned(shape));
    const std::string_view actual(f.d.trace,f.d.n);
    const std::string_view expected=fail ? "BRTISVDRTXEC" :
        change==View_Change::Patch ? "BRTISVDRTXDREC" :
        change==View_Change::Added ? "BRTISVDRRXDREC" :
        empty ? "BXTISVDXRDXEC" :
        change==View_Change::Shifted ? "BRTISVDDRXEC" :
        shape ? "BRTISVDDREC" :
        change==View_Change::Truncated ? "BRTISVDRDREC" : "BRTISVDRRDREC";
    CHECK(actual==expected && dst.result.errors==unsigned(fail));
    CHECK(p.submitted==unsigned(matched && !fail));
    if (matched && !fail) {
        CHECK(p.meshes==2 && p.first && p.last>=p.first);
        CHECK(p.states+p.patches==dst.result.phase.states);
        if (change==View_Change::None) {
            CHECK(p.states==6 && p.calls==5 && !p.patches && dst.used<original);
        } else CHECK(p.states==3 && p.calls==3 && p.patches);
    } else CHECK(!p.meshes && !p.states && !p.first && !p.last);
    CHECK(f.tape.result.phase.states==6 && !f.tape.result.programs.submitted);
    dst.Clear();
    CHECK(blue.refs==3 && red.refs==1);
    f.tape.Clear();
    CHECK(blue.refs==1);
}

void Failed_Publication() {
    Fixture f;
    Tape::Phase phase(&f.tape,2,5);
    f.Mesh_Draw();
    f.State();
    f.Mesh_Draw();
    CHECK(phase.Close());
    f.tape.Close_World();
    f.Mark("EndScene",'E');
    capturing=nullptr;
    auto dst=std::make_unique<Tape>();
    dst->serial=f.tape.serial+1;
    dst->generation=f.tape.generation;
    dst->frame=f.tape.frame;
    dst->controls=f.tape.controls;
    dst->device=f.tape.device;
    dst->view_source=&f.tape;
    dst->view_open=true;
    dst->tick_geometry=f.tape.tick_geometry;
    dst->tick_material=f.tape.tick_material;
    CHECK(dst->View_Assets() && !dst->Program(5));
    f.d.fail='D';
    Graphics(f.tape);
    const auto* source=f.tape.library.passes[5];
    CHECK(source && source->steps[0] && !source->steps[1] && !source->steps[2]);
    CHECK(f.tape.result.errors==1 && !f.tape.result.blocks.submitted && !dst->Program(5));
}

void Duplicate_Pass(bool saturated) {
    Fixture f;
    Tape::Phase first(&f.tape,1,5);
    f.Mesh_Draw();
    CHECK(first.Close() && f.tape.library.passes[5]);
    Tape::Phase second(&f.tape,1,5);
    f.Mesh_Draw();
    if (saturated) f.tape.optional_used=1024*1024;
    CHECK(second.Close() && !f.tape.library.passes[5]);
    CHECK(f.tape.result.blocks.capacity==unsigned(saturated));
    f.Execute("BISVDISVDEC");
}

void Saturated_Block() {
    Fixture f;
    f.tape.optional_used=1024*1024;
    Tape::Phase phase(&f.tape,2);
    f.Mesh_Draw(0,24,false);
    f.Mesh_Draw();
    CHECK(phase.Close());
    CHECK(!f.tape.result.blocks.compiled && f.tape.result.blocks.capacity==1);
    f.Execute("BISVDDEC");
}

void Exact_Bindings() {
    Fixture f;
    {
        Tape::Phase phase(&f.tape,6);
        f.State();
        f.Mesh_Draw(0,24,false);  // No prior consumer state despite both hints.
        f.State();
        f.Mesh_Draw(0,24,true);   // Deliberately redundant native hints.
        f.Mesh_Draw(0,36,false);  // Same stream pointer, different stride.
        f.Mesh_Draw(1,36,false);
        f.Mesh_Draw(2,36,false);
        f.Mesh_Draw(3,36,false);
        CHECK(phase.Close());
    }
    {
        Tape::Phase next(&f.tape,2);
        f.Mesh_Draw(3,36,false);  // Independent phase, identical starting tuple.
        f.Mesh_Draw(3,36,true);
        CHECK(next.Close());
    }
    f.Mesh_Draw(3,36,true);       // Ordinary draws resume their native hints.
    f.Execute("BRISVDRDSDIDSDVDISVDDISVDEC");
}

enum class Cut { Empty, Partial, Excess, Generic, Untracked, Nested, Serial, Detached, Other_Pass, World_End, World_Start };
void Reject(Cut reason) {
    Fixture f;
    {
        const unsigned expected=reason==Cut::Empty ? 0 : reason==Cut::Partial ? 3 : reason==Cut::Excess ? 1 : 2;
        Tape::Phase phase(&f.tape,expected);
        if (reason!=Cut::Empty) {
            f.Mesh_Draw();
            if (reason==Cut::World_End) f.tape.Close_World();
            if (reason==Cut::World_Start) f.tape.Start_World(.5f);
            if (reason==Cut::Generic) f.Mark("NativeCallback",'G');
            if (reason==Cut::Other_Pass) {
                Pass other(8);
                CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
            }
            if (reason==Cut::Nested) {
                Tape::Phase nested(&f.tape,1);
                f.Mesh_Draw();
                CHECK(!nested.Close());
            } else {
                if (reason==Cut::Untracked) independent_registers=false;
                f.Mesh_Draw();
                independent_registers=true;
            }
        }
        if (reason==Cut::Serial) ++f.tape.serial;
        if (reason==Cut::Detached) capturing=nullptr;
        CHECK(!phase.Close());
        if (reason==Cut::Serial) --f.tape.serial;
        capturing=&f.tape;
    }
    // No admitted prefix, duplicate draw, or stale scope after rejection.
    {
        Tape::Phase valid(&f.tape,2);
        f.Mesh_Draw(0,24,false);
        f.Mesh_Draw();
        CHECK(valid.Close());
    }
    if (reason==Cut::Empty) f.Execute("BISVDDEC");
    else if (reason==Cut::Generic) f.Execute("BISVDGISVDISVDDEC");
    else if (reason==Cut::Other_Pass) f.Execute("BISVDRISVDISVDDEC");
    else f.Execute("BISVDISVDISVDDEC");
}

void Failure(char fail,std::string_view expected) {
    Fixture f;
    {
        Tape::Phase phase(&f.tape,2);
        f.State();
        f.Mesh_Draw(0,24,false);
        f.Mesh_Draw();
        CHECK(phase.Close());
    }
    f.Mark("SkippedAfterFailure",'X');
    f.Execute(expected,fail);
}
}

int main() {
    share_assets=independent_registers=Pass::enabled=true;
    Material_Order(false);
    Material_Order(true);
    Fixed_States(0,"BPAWYLISVDZDXEC");
    Fixed_States('W',"BPAWEC");
    Fixed_States('L',"BPAWYLEC");
    Fixed_States('Z',"BPAWYLISVDZEC");
    Projection_Boundary();
    Replay_Block(false);
    Replay_Block(true);
    Replay_Block(false,true);
    Replay_Block(true,true);
    Failed_Publication();
    Duplicate_Pass(false);
    Duplicate_Pass(true);
    Saturated_Block();
    for (auto change:{View_Change::None,View_Change::Patch,View_Change::Truncated,View_Change::Added,
                      View_Change::Wrong_Pass,View_Change::Material,View_Change::Removed,
                      View_Change::Shifted,View_Change::Empty,View_Change::Fail})
        Translated(change);
    Exact_Bindings();
    for (auto reason:{Cut::Empty,Cut::Partial,Cut::Excess,Cut::Generic,Cut::Untracked,
                     Cut::Nested,Cut::Serial,Cut::Detached,Cut::Other_Pass,Cut::World_End,Cut::World_Start}) Reject(reason);
    Failure('R',"BREC");
    Failure('I',"BRIEC");
    Failure('S',"BRISEC");
    Failure('V',"BRISVEC");
    Failure('D',"BRISVDEC");
    std::puts("Owned phase admission, binding, cleanup and lifetime checks passed");
}
