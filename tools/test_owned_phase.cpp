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
        CHECK(key==D3DRS_ZWRITEENABLE && value==1);
        return d->Mark('R');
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
        CHECK(tape.Push(name,[c](IDirect3DDevice9* device) noexcept {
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
        CHECK(tape.Push("DrawMesh",[mesh,lifetime](IDirect3DDevice9* device) noexcept {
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

enum class Cut { Empty, Partial, Excess, Generic, Untracked, Nested, Serial, Detached, Other_Pass };
void Reject(Cut reason) {
    Fixture f;
    {
        const unsigned expected=reason==Cut::Empty ? 0 : reason==Cut::Partial ? 3 : reason==Cut::Excess ? 1 : 2;
        Tape::Phase phase(&f.tape,expected);
        if (reason!=Cut::Empty) {
            f.Mesh_Draw();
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
    Saturated_Block();
    Exact_Bindings();
    for (auto reason:{Cut::Empty,Cut::Partial,Cut::Excess,Cut::Generic,Cut::Untracked,
                     Cut::Nested,Cut::Serial,Cut::Detached,Cut::Other_Pass}) Reject(reason);
    Failure('R',"BREC");
    Failure('I',"BRIEC");
    Failure('S',"BRISEC");
    Failure('V',"BRISVEC");
    Failure('D',"BRISVDEC");
    std::puts("Owned phase admission, binding, cleanup and lifetime checks passed");
}
