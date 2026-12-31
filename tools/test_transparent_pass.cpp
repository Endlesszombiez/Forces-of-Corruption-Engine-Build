// Standalone Windows x64. Only the D3D9 slots used by the compact stream
// are implemented. No real graphics device, game window or GPU is needed.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/transparent_pass.hpp"
#include "game/render/pose_command.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace {
using namespace engine::graphics::frames;
using Pass=Transparent_Pass;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Transparent pass check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

struct Texture {
    void** vptr=slots;
    void* slots[3]{nullptr,reinterpret_cast<void*>(&Retain),reinterpret_cast<void*>(&Release)};
    ULONG refs=1;
    IDirect3DBaseTexture9* Ptr() { return reinterpret_cast<IDirect3DBaseTexture9*>(this); }
    static ULONG STDMETHODCALLTYPE Retain(Texture* t) { CHECK(t->refs); return ++t->refs; }
    static ULONG STDMETHODCALLTYPE Release(Texture* t) { CHECK(t->refs); return --t->refs; }
};

constexpr float constants[]{1,2,3,4,5,6,7,8};
constexpr DWORD fvf=D3DFVF_XYZ|D3DFVF_DIFFUSE;
constexpr DWORD sky_fvf=fvf|D3DFVF_TEX1;
struct Device {
    void** vptr=slots;
    void* slots[119]{};
    Texture texture,vertices;
    IDirect3DVertexBuffer9* Buffer() { return reinterpret_cast<IDirect3DVertexBuffer9*>(&vertices); }
    IDirect3DBaseTexture9* bound=nullptr;
    unsigned n=0,draws=0,fail=0;
    bool fail_state=false;
    DWORD depth=7;
    char order[128]{};
    void Mark(char ch) {
        CHECK(n+1<sizeof order);
        order[n++]=ch;
        order[n]=0;
    }
    HRESULT Draw(char ch) {
        Mark(ch);
        return ++draws==fail ? D3DERR_DEVICELOST : S_OK;
    }
    void Restart() {
        n=draws=fail=0;
        order[0]=0;
        bound=nullptr;
        depth=7;
    }
    IDirect3DDevice9* Ptr() { return reinterpret_cast<IDirect3DDevice9*>(this); }
    static HRESULT STDMETHODCALLTYPE Transform(Device* d,D3DTRANSFORMSTATETYPE state,const D3DMATRIX* value) {
        CHECK(state==D3DTS_TEXTURE7 && value->_13==42 && value->_44==1);
        d->Mark('X');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Viewport(Device* d,const D3DVIEWPORT9* v) {
        CHECK(v->X==17 && v->Width==1024 && v->MaxZ==0.75f);
        d->Mark('W');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Light(Device* d,DWORD index,const D3DLIGHT9* value) {
        CHECK(index==1 && value->Type==D3DLIGHT_DIRECTIONAL && value->Diffuse.g==.125f);
        d->Mark('A');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Enable(Device* d,DWORD index,BOOL enable) {
        CHECK(index==1 && enable==TRUE);
        d->Mark('H');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Material(Device* d,const D3DMATERIAL9* value) {
        CHECK(value->Power==3.f && value->Diffuse.g==1.f);
        d->Mark(value->Specular.b==0.f ? 'M' : 'L');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Render(Device* d,D3DRENDERSTATETYPE state,DWORD value) {
        CHECK(state==D3DRS_ZWRITEENABLE && value<=1);
        d->depth=value;
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Bind(Device* d,DWORD stage,IDirect3DBaseTexture9* t) {
        CHECK(stage==2 && (!t || (t==d->texture.Ptr() && d->texture.refs)));
        d->bound=t;
        d->Mark(t ? 'T' : 'U');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Sampler(Device* d,DWORD stage,D3DSAMPLERSTATETYPE state,DWORD value) {
        CHECK(stage==2 && state==D3DSAMP_MAGFILTER && value==D3DTEXF_LINEAR);
        d->Mark('S');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Primitive(Device* d,D3DPRIMITIVETYPE type,UINT first,UINT count) {
        CHECK(type==D3DPT_TRIANGLESTRIP && count==2 && first<=1);
        CHECK(d->depth==first);
        CHECK((d->bound!=nullptr)==(first==1));
        return d->Draw('D');
    }
    static HRESULT STDMETHODCALLTYPE Indexed(Device* d,D3DPRIMITIVETYPE type,INT base,UINT low,UINT size,UINT first,UINT count) {
        CHECK(type==D3DPT_TRIANGLELIST && base==-2 && low==4 && size==9 && first==7 && count==3);
        CHECK(!d->depth && d->bound==d->texture.Ptr());
        return d->Draw('I');
    }
    static HRESULT STDMETHODCALLTYPE Stream(Device* d,UINT slot,IDirect3DVertexBuffer9* data,UINT offset,UINT stride) {
        CHECK(!slot && data==d->Buffer() && d->vertices.refs==2 && !offset && stride==24);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Fvf(Device* d,DWORD format) {
        CHECK(format==(d->vertices.refs==2 ? sky_fvf : fvf));
        d->Mark('F');
        return d->fail_state ? E_INVALIDARG : S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Vertex(Device* d,UINT first,const float* values,UINT vectors) {
        CHECK(first==5 && vectors==2 && !std::memcmp(values,constants,sizeof constants));
        d->Mark('V');
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Pixel(Device* d,UINT first,const float* values,UINT vectors) {
        CHECK(first==3 && vectors==1 && !std::memcmp(values,constants+4,4*sizeof(float)));
        d->Mark('P');
        return S_OK;
    }
    Device() {
        static_assert(sizeof(void*)==8);
        slots[44]=reinterpret_cast<void*>(&Transform);
        slots[47]=reinterpret_cast<void*>(&Viewport);
        slots[49]=reinterpret_cast<void*>(&Material);
        slots[51]=reinterpret_cast<void*>(&Light);
        slots[53]=reinterpret_cast<void*>(&Enable);
        slots[57]=reinterpret_cast<void*>(&Render);
        slots[65]=reinterpret_cast<void*>(&Bind);
        slots[69]=reinterpret_cast<void*>(&Sampler);
        slots[81]=reinterpret_cast<void*>(&Primitive);
        slots[82]=reinterpret_cast<void*>(&Indexed);
        slots[89]=reinterpret_cast<void*>(&Fvf);
        slots[94]=reinterpret_cast<void*>(&Vertex);
        slots[100]=reinterpret_cast<void*>(&Stream);
        slots[109]=reinterpret_cast<void*>(&Pixel);
    }
};

void Begin(Tape& tape,Device& d,std::size_t capacity=65536) {
    CHECK(tape.Init(capacity));
    tape.device=d.Ptr();
    tape.controls=_mm_getcsr();
    capturing=&tape;
    CHECK(tape.Push("BeginScene",[&d](IDirect3DDevice9* device) noexcept {
        CHECK(device==d.Ptr());
        d.Mark('B');
        return S_OK;
    }));
}
void End(Tape& tape,Device& d) {
    CHECK(tape.Push("EndScene",[&d](IDirect3DDevice9*) noexcept { d.Mark('E'); return S_OK; }));
    capturing=nullptr;
    CHECK(!tape.malformed && tape.begins==1 && tape.ends==1);
}
void RecordWorld(Tape& tape,Device& d) {
    float values[8];
    std::memcpy(values,constants,sizeof values);
    tape.Start_World(.25f);
    {
        Pass pass(8);
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
        CHECK(Pass::Sampler(2,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR));
        CHECK(Pass::Constants(false,5,values,2));
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
        CHECK(tape.Push("NativeMarker",[&d](IDirect3DDevice9*) noexcept {
            CHECK(d.depth==1 && d.bound==d.texture.Ptr());
            d.Mark('N');
            // A native command can change any state behind the pass.
            d.depth=0;
            return S_OK;
        }));
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
        {
            Pass nested(11);
            CHECK(Pass::Constants(true,3,values+4,1));
            CHECK(Pass::Render(D3DRS_ZWRITEENABLE,0));
            CHECK(Pass::Indexed(D3DPT_TRIANGLELIST,-2,4,9,7,3));
            CHECK(Pass::Fvf(fvf));
        }
        CHECK(Pass::Texture(2,nullptr));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,0,2));
    }
    tape.Close_World();
    std::memset(values,0xff,sizeof values);
    CHECK(tape.world.draws==4 && tape.world.count==15);
    CHECK(tape.world.packed.draws==4 && tape.world.packed.ops==14);
    CHECK(d.texture.refs>=2 && !d.n);
}

void SkyRanges() {
    using namespace sky_fetch;
    std::byte vb[24*8]{},screen[32]{};
    std::uint16_t ib[]{0,2,3,4,4,5,2};
    unsigned quad=0,layout=0;
    Catalogue page;
    page.managed={&quad,screen,&layout};
    CHECK(page.Add(vb,vb,2,0,96,D3DLOCK_DISCARD,false)==1);
    CHECK(page.Add(ib,ib,4,0,sizeof ib,D3DLOCK_DISCARD,true)==2);
    CHECK(page.Add(vb,vb+120,6,120,72,D3DLOCK_NOOVERWRITE,false)==3);
    CHECK(page.Add(vb,vb,8,48,48,D3DLOCK_DISCARD,false)==4);
    CHECK(!page.Find(0,vb,false,0,1) && !page.Find(1,vb,true,0,1));
    CHECK(page.Find(3,vb,false,12,84)==vb+12 && page.Find(3,vb,false,120,72)==vb+120);
    CHECK(!page.Find(3,vb,false,95,26) && !page.Find(3,vb,false,96,1));
    CHECK(!page.Find(4,vb,false,0,1) && !page.Find(4,vb,false,120,1));
    CHECK(page.Find(4,vb,false,48,48)==vb && !page.Find(5,vb,false,48,1));
    Draw call{D3DPT_TRIANGLELIST,-2,2,4,1,2,0,true};
    auto indexed=[&]() {
        Cursor c{page};
        c.stream=vb;
        c.indices=ib;
        c.stride=24;
        c.format=sky_fvf;
        return c;
    };
    auto c=indexed();
    CHECK(c.Check(call,1)==Cursor::VertexRange);
    CHECK(c.Check(call,3)==Cursor::IndexRange);
    CHECK(c.Check(call,5)==Cursor::None && c.dynamic==1 && c.indexed==1 && call.uploads==2);
    CHECK(call.Submit(nullptr,1)==D3DERR_INVALIDCALL && call.Submit(nullptr,3)==D3DERR_INVALIDCALL);
    CHECK(c.Check(call,6)==Cursor::Uploads);
    CHECK(c.Check(call,5)==Cursor::Uploads);
    c.Begin(1);
    CHECK(c.Check(call,7)==Cursor::Binding);
    CHECK(indexed().Check(call,9)==Cursor::VertexRange);
    auto other=call;
    other.start=0;
    CHECK(indexed().Check(other,5)==Cursor::IndexValue);
    other=call;
    other.start=2;
    CHECK(indexed().Check(other,5)==Cursor::IndexRange);
    other=call;
    other.base=-3;
    CHECK(indexed().Check(other,5)==Cursor::VertexRange);
    other=call;
    other.count=UINT32_MAX;
    CHECK(indexed().Check(other,5)==Cursor::Topology);
    auto offset=indexed();
    offset.offset=UINT32_MAX-23;
    offset.stride=UINT32_MAX;
    CHECK(offset.Check(call,5)==Cursor::Layout);
    offset.stride=24;
    CHECK(offset.Check(call,7)==Cursor::VertexRange);
    auto static_ib=indexed();
    static_ib.indices=&quad;
    CHECK(static_ib.Check(call,5)==Cursor::IndexRange);
    other={D3DPT_TRIANGLELIST,0,0,4,0,2,0,true};
    CHECK(static_ib.Check(other,7)==Cursor::None && static_ib.quads==1 && !static_ib.indexed);
    Cursor post{page};
    post.stream=screen;
    post.stride=8;
    other={D3DPT_TRIANGLESTRIP,0,0,0,0,2,0,false};
    CHECK(post.Check(other,1)==Cursor::Layout);
    post.layout=&layout;
    CHECK(post.Check(other,3)==Cursor::None && post.screen==1 && !post.dynamic);
    other.start=1;
    CHECK(post.Check(other,5)==Cursor::Layout);
    for (unsigned fault=0;fault<7;++fault) {
        auto invalid=page;
        const auto order=fault==0 ? 7u : 9u;
        const auto start=fault==1 ? 95u : fault==2 ? UINT32_MAX : 96u;
        const auto flags=fault==3 ? 0u : D3DLOCK_NOOVERWRITE;
        const void* buffer=fault==4 ? static_cast<void*>(screen) : vb;
        CHECK(!invalid.Add(buffer,fault==5 ? nullptr : vb,order,start,24,flags,fault==6));
        CHECK(invalid.invalid && !invalid.Find(4,vb,false,48,48));
    }
    Catalogue full;
    for (unsigned n=1;n<=Catalogue::limit;++n) CHECK(full.Add(vb,vb,n,0,96,D3DLOCK_DISCARD,false)==n);
    CHECK(!full.Add(vb,vb,Catalogue::limit+1,0,96,D3DLOCK_DISCARD,false) && full.invalid);
}

void SkyStream() {
    Pass::enabled=Pass::resolve_states=true;
    for (unsigned fault=0;fault<5;++fault) {
        Device d;
        auto packet=std::make_unique<Tape>();
        Begin(*packet,d);
        engine::graphics::mesh_world::Sky_Pass plan{};
        packet->sky_pass=&plan;
        auto& sorted=plan.sorted;
        const unsigned bytes=(fault==1 ? 4u : 5u)*24;
        auto* data=static_cast<unsigned char*>(packet->Space(bytes));
        CHECK(data);
        std::memset(data,31,bytes);
        CHECK(sorted.uploads.Add(d.Buffer(),data,packet->count+1,0,bytes,D3DLOCK_DISCARD,false)==1);
        CHECK(packet->Push("Upload",[data,bytes](Tape::Playback& out,IDirect3DDevice9*) noexcept {
            CHECK(*data==31 && data[bytes-1]==31);
            if (out.result.sky_sorted.ready) ++out.result.sky_sorted.completed;
            return S_OK;
        }));
        {
            Pass layer(Pass::Sky_Layer{true});
            D3DVIEWPORT9 view{17,1,1024,768,0,.75f};
            D3DLIGHT9 light{};
            light.Type=D3DLIGHT_DIRECTIONAL;
            light.Diffuse.g=.125f;
            D3DMATERIAL9 material{};
            material.Power=3;
            material.Diffuse.g=1;
            CHECK(Pass::Viewport(&view) && Pass::Light_Enable(1,TRUE));
            CHECK(Pass::Light(1,&light) && Pass::Material(&material));
            D3DMATRIX texture{};
            texture._13=42;
            texture._44=1;
            CHECK(Pass::Transform(D3DTS_TEXTURE7,&texture));
            CHECK(!Pass::Transform(D3DTRANSFORMSTATETYPE(24),&texture));
            view={}; light={}; material={}; texture={};
            CHECK(Pass::Stream(0,d.Buffer(),0,24));
            CHECK(Pass::Fvf(sky_fvf) && Pass::Fvf(sky_fvf));
            Pass pass(8);
            CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
            CHECK(Pass::Texture(2,d.texture.Ptr()));
            CHECK(Pass::Fvf(sky_fvf) && Pass::Fvf(sky_fvf));
            CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
            CHECK(packet->Push("Cut",[&d](IDirect3DDevice9*) noexcept { d.Mark('C');return S_OK; }));
            CHECK(Pass::Fvf(sky_fvf));
            CHECK(Pass::Texture(2,d.texture.Ptr()));
            CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
        }
        packet->sky_pass=nullptr;
        CHECK(sorted.Seal(*packet,16,2));
        End(*packet,d);
        CHECK(d.texture.refs==3);
        if (fault!=2) CHECK(sorted.Compile(packet->result.sky_sorted)==(fault!=1));
        CHECK(!d.n && d.texture.refs==3);
        d.fail_state=fault==3;
        d.fail=fault==4 ? 2 : 0;
        packet->Execute();
        const auto& r=packet->result;
        CHECK(!std::strcmp(d.order,fault==3 ? "BWHAMXFE" : "BWHAMXFFTFDCFTDE"));
        CHECK(bool(r.errors)==(fault>=3) && r.pass_reused==(fault==3 ? 0u : 1u));
        CHECK(r.sky_sorted.submitted==(fault==0 ? 2u : fault==4 ? 1u : 0u));
        CHECK(r.sky_sorted.runs==(fault==1 || fault==2 ? 0u : 3u));
        CHECK(r.sky_sorted.fetch_error==(fault==1 ? sky_fetch::Cursor::VertexRange : 0u));
        CHECK(r.sky_sorted.uploads==(fault==1 || fault==2 ? 0u : 1u));
        CHECK(r.sky_sorted.completed==r.sky_sorted.uploads && r.sky_sorted.dynamic==2*r.sky_sorted.uploads);
        CHECK(d.texture.refs==3 && d.vertices.refs==2);
        packet->Clear();
        CHECK(d.texture.refs==1 && d.vertices.refs==1);
    }
}

void OverlayReplay() {
    Device d;
    auto packet=std::make_unique<Tape>();
    Begin(*packet,d);
    Pass::enabled=Pass::resolve_states=true;
    independent_registers=true;
    CHECK(Pass::Can_Publish_Overlay());
    {
        Pass layer(Pass::Overlay{true});
        CHECK(!Pass::Can_Publish_Overlay());
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,1));
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(Pass::Fvf(fvf) && Pass::Fvf(fvf));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
        CHECK(packet->Push("Boundary", [&d](IDirect3DDevice9*) noexcept { d.Mark('N'); return S_OK; }));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
    }
    CHECK(!Pass::Texture(2,nullptr));
    End(*packet,d);
    independent_registers=Pass::resolve_states=false;
    CHECK(!packet->packed.ops && !packet->packed.draws && packet->draws==2 && d.texture.refs==2);
    packet->Execute();
    const auto& r=packet->result;
    const auto& hud=r.overlay;
    CHECK(!std::strcmp(d.order,"BTFFDNDE") && !r.pass_draws && !r.pass_ops && !r.errors);
    CHECK(hud.runs==2 && hud.applied==6 && hud.recorded==6 && hud.draws==2 && hud.rendered==2);
    CHECK(r.samples==2 && hud.first==packet->completed[0] && hud.last==packet->completed[1]);
    packet->Clear();
    CHECK(d.texture.refs==1 && !hud.runs && !hud.applied);
}

void OrderedReplay() {
    Device d;
    auto source=std::make_unique<Tape>();
    Begin(*source,d);
    RecordWorld(*source,d);
    End(*source,d);
    CHECK(source->count==17 && source->draws==4);
    CHECK(d.texture.Ptr()->Release()>=1);
    source->Execute();
    CHECK(!std::strcmp(d.order,"BSVTDNDPIFUDE"));
    const auto saved=source->result;
    CHECK(saved.pass_ops==14 && saved.pass_draws==4 && saved.heat_draws==1 && saved.pass_runs==4);
    CHECK(saved.samples==4 && !saved.errors && saved.first && saved.final>=saved.first);
    long long completed[4];
    std::memcpy(completed,source->completed,sizeof completed);
    for (unsigned i=0;i<4;++i) {
        CHECK(completed[i]>=saved.first && completed[i]<=saved.final);
        CHECK(!i || completed[i]>=completed[i-1]);
    }
    d.Restart();
    auto destination=std::make_unique<Tape>();
    CHECK(destination->Init(65536));
    destination->controls=source->controls;
    destination->device=d.Ptr();
    CHECK(destination->Resample(*source,.75f)==S_OK);
    CHECK(!std::strcmp(d.order,"SVTDNDPIFUD"));
    CHECK(destination->result.samples==4 && destination->result.first && destination->result.final);
    CHECK(!sample_result && !sampling && sample_alpha<0);
    CHECK(source->result.samples==saved.samples && source->result.final==saved.final);
    CHECK(!std::memcmp(source->completed,completed,sizeof completed));
    destination->Clear();
    CHECK(d.texture.refs && !destination->result.samples);
    source->Clear();
    CHECK(!d.texture.refs && !source->used && !source->count && !source->draws);
    CHECK(!source->result.samples && !source->world.draws && !source->world.through);
    source->Clear();
    CHECK(!d.texture.refs);
}

void Failure() {
    Device d;
    auto packet=std::make_unique<Tape>();
    Begin(*packet,d);
    RecordWorld(*packet,d);
    End(*packet,d);
    d.fail=3;
    packet->Execute();
    // The FVF after the failed draw is in the same segment. Texture unbind
    // and Draw follow in the outer scope. Only EndScene may still run.
    CHECK(!std::strcmp(d.order,"BSVTDNDPIE"));
    CHECK(packet->result.errors==1 && packet->result.failure==D3DERR_DEVICELOST);
    CHECK(packet->result.lost==D3DERR_DEVICELOST && packet->result.samples==2);
    CHECK(d.texture.refs>=2);
    packet->Clear();
    CHECK(d.texture.refs==1);
    // An aborted capture releases its outstanding pins without execution.
    d.Restart();
    Begin(*packet,d);
    RecordWorld(*packet,d);
    End(*packet,d);
    packet->Clear();
    CHECK(d.texture.refs==1 && !d.n);
}

void StateAndCuts() {
    Device d;
    auto tape=std::make_unique<Tape>();
    Pass::resolve_states=true;
    Begin(*tape,d);
    {
        Pass pass(8);
        CHECK(Pass::Fvf(fvf));
        tape->Start_World(.25f);
        CHECK(Pass::Fvf(fvf));
        CHECK(Pass::Fvf(fvf));
        CHECK(Pass::Constants(false,5,constants,2));
        CHECK(Pass::Constants(true,3,constants+4,1));
        CHECK(Pass::Constants(false,5,constants,2));
        CHECK(Pass::Constants(true,3,constants+4,1));
        CHECK(Pass::Render(D3DRS_ZWRITEENABLE,0));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,0,2));
        tape->Close_World();
        CHECK(Pass::Fvf(fvf));
    }
    End(*tape,d);
    Pass::resolve_states=false;
    tape->Execute();
    CHECK(!std::strcmp(d.order,"BFFVPDFE"));
    CHECK(tape->result.pass_runs==3 && tape->result.pass_reused==3);
    CHECK(tape->result.pass_ops==10 && tape->world.count==8 && tape->world.draws==1);
    d.Restart();
    auto other=std::make_unique<Tape>();
    other->controls=tape->controls;
    other->device=d.Ptr();
    CHECK(other->Resample(*tape,.75f)==S_OK);
    CHECK(!std::strcmp(d.order,"FVPD") && other->result.pass_reused==3 && other->result.samples==1);
    d.Restart();
    d.fail_state=true;
    CHECK(other->Resample(*tape,.75f)==E_INVALIDARG);
    CHECK(!std::strcmp(d.order,"F") && other->result.samples==1);
    tape->Clear();
    d.Restart();
    Begin(*tape,d);
    {
        Pass pass(11);
        CHECK(Pass::Fvf(fvf));
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
    }
    End(*tape,d);
    tape->Execute();
    CHECK(!std::strcmp(d.order,"BFE") && tape->result.failure==E_INVALIDARG);
    CHECK(!tape->result.samples && !tape->result.first && !tape->result.final);
    CHECK(d.texture.refs==2);
    tape->Clear();
    CHECK(d.texture.refs==1);
}

void SortedState() {
    Device d;
    auto source=std::make_unique<Tape>(),view=std::make_unique<Tape>();
    share_assets=independent_registers=true;
    Begin(*source,d);
    D3DMATERIAL9 data{};
    data.Power=3.f;
    data.Diffuse.g=1.f;
    source->serial=8;
    source->tick_geometry=std::make_shared<int>(1);
    source->tick_material=std::make_shared<int>(2);
    source->Start_World(.25f);
    float values[8];
    std::memcpy(values,constants,sizeof values);
    {
        Pass sorted(Pass::Sorted{});
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(Pass::Constants(false,5,values,2));
        CHECK(Pass::Material(&data));
        CHECK(!Pass::Draw(D3DPT_TRIANGLESTRIP,1,2));
        CHECK(Pass::Fvf(fvf));
    }
    source->Close_World();
    End(*source,d);
    source->Execute();
    CHECK(!std::strcmp(d.order,"BTVMFE") && d.texture.refs==2);
    CHECK(source->result.state_applied==4 && source->world.packed.states==4 && source->state_index);
    CHECK(!source->packed.ops && !source->result.state_borrowed);
    d.Restart();
    Begin(*view,d);
    view->serial=9;
    view->view_source=source.get();
    view->view_open=true;
    view->tick_geometry=source->tick_geometry;
    view->tick_material=source->tick_material;
    {
        Pass sorted(Pass::Sorted{});
        CHECK(Pass::Constants(false,5,values,2));
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(d.texture.refs==2);
        CHECK(Pass::Material(&data));
        data.Specular.b=5.f;
        CHECK(Pass::Material(&data)); // Same slot, different interior bytes.
        data={};
        CHECK(view->Push("Marker",[&](IDirect3DDevice9*) noexcept {d.Mark('N');return S_OK;}));
        CHECK(Pass::Constants(true,3,values+4,1));
        ++resource_revision;
        CHECK(Pass::Texture(2,d.texture.Ptr()));
        CHECK(d.texture.refs==3);
        --resource_revision;
        CHECK(Pass::Fvf(fvf));
        CHECK(Pass::Fvf(fvf));
    }
    End(*view,d);
    std::memset(values,0xff,sizeof values);
    view->Execute();
    CHECK(!std::strcmp(d.order,"BVTMLNPTFFE"));
    CHECK(view->packed.states==8 && view->result.state_applied==8);
    CHECK(view->result.state_borrowed==5 && view->result.state_bytes==112 && view->result.state_pins==1);
    CHECK(!view->result.pass_ops && !view->packed.ops);
    view->Clear();
    CHECK(d.texture.refs==2);
    d.Restart();
    Begin(*view,d);
    view->serial=9;
    view->view_source=source.get();
    view->view_open=true;
    view->tick_geometry=source->tick_geometry;
    view->tick_material=source->tick_material;
    {
        Pass sorted(Pass::Sorted{});
        CHECK(Pass::Fvf(fvf));
        CHECK(Pass::Texture(2,d.texture.Ptr()));
    }
    End(*view,d);
    d.fail_state=true;
    view->Execute();
    CHECK(view->result.errors==1 && view->result.failure==E_INVALIDARG && !view->result.state_applied);
    CHECK(!std::strcmp(d.order,"BFE"));
    view->Clear();
    source->Clear();
    CHECK(!source->state_index && d.texture.refs==1);
    independent_registers=share_assets=false;
}

void Admission() {
    Device d;
    auto packet=std::make_unique<Tape>();
    Pass::enabled=true;
    {
        Pass no_tape(8);
        CHECK(!Pass::Render(D3DRS_ZWRITEENABLE,1));
    }
    Begin(*packet,d);
    CHECK(!Pass::Fvf(fvf));
    Pass::enabled=false;
    {
        Pass disabled(8);
        CHECK(!Pass::Texture(2,d.texture.Ptr()));
    }
    Pass::enabled=true;
    {
        Pass opaque(1);
        CHECK(!Pass::Draw(D3DPT_TRIANGLESTRIP,0,2));
    }
    {
        Pass active(8);
        CHECK(!Pass::Constants(true,0,nullptr,1));
        CHECK(!Pass::Constants(false,0,constants,0));
        CHECK(packet->count==1 && !packet->draws && d.texture.refs==1);
    }
    CHECK(!Pass::Render(D3DRS_ZWRITEENABLE,0));
    End(*packet,d);
    packet->Clear();
    auto tiny_packet=std::make_unique<Tape>();
    Begin(*tiny_packet,d,64);
    {
        Pass pass(8);
        CHECK(!Pass::Texture(2,d.texture.Ptr()));
        CHECK(!Pass::Draw(D3DPT_TRIANGLESTRIP,0,2));
    }
    CHECK(tiny_packet->packed.capacity==2 && !tiny_packet->packed.ops);
    CHECK(tiny_packet->count==1 && !tiny_packet->draws && d.texture.refs==1);
    capturing=nullptr;
    tiny_packet->Clear();
}
}

int main() {
    Admission();
    SkyRanges();
    SkyStream();
    OverlayReplay();
    OrderedReplay();
    StateAndCuts();
    Failure();
    SortedState();
    std::puts("Verified transparent pass ordering, pins, command counts, resampling and failure cleanup");
}
