// Standalone x64 C++20. Exercise the production register file and tape dispatcher.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/vertex_registers.hpp"
#include "game/render/frame_mesh.hpp"
#include "game/render/rigid_parameters.hpp"
#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>

namespace {
using namespace engine::graphics::frames;
using Stats=Vertex_Registers::Stats;
using Bank=std::array<float,4*256>;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Register file check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

struct Device {
    Bank actual{};
    unsigned calls=0,first=0,count=0;
    HRESULT status=S_OK;
    HRESULT SetVertexShaderConstantF(UINT start,const float* data,UINT size) noexcept {
        ++calls;
        first=start;
        count=size;
        if (!data || !size || start>=256 || size>256-start) return D3DERR_INVALIDCALL;
        if (status==S_OK) std::memcpy(actual.data()+4*start,data,16*size);
        return status;
    }
};

void Counters(const Stats& s,unsigned requests,unsigned sent,unsigned trimmed,unsigned vectors,unsigned written) {
    CHECK(s.requested==requests && s.submitted==sent && s.skipped==requests-sent);
    CHECK(s.trimmed==trimmed && s.registers==vectors && s.written==written);
}

// The reference always copies the entire request, including any unchanged
// interior registers. Separately check where the one physical write landed.
void Numeric_Inputs() {
    using Run=engine::graphics::materials::Numeric_Run;
    Run run;
    Run::Stats stats;
    run.stats=&stats;
    run.width=12;
    run.changed=false;
    unsigned raw[4]={1,2,3,0x80000000};
    unsigned input[4]={1,2,3,0};
    auto get=[&](void* out,unsigned n) {
        CHECK(n<=16);
        std::memcpy(out,raw,n);
        return S_OK;
    };
    CHECK(run.Keep(input,16,get) && !run.changed && run.reused);
    run.width=16;
    CHECK(!run.Keep(input,16,get) && run.changed);
    raw[3]=0;
    CHECK(run.Keep(input,16,get) && run.changed);
    // The previous authored setter may have changed the same handle.
    raw[1]=6;
    CHECK(!run.Keep(input,16,get));
    CHECK(!run.Keep(input,16,[](void*,unsigned) {return E_FAIL;}));
    run.width=64;
    CHECK(!run.Keep(input,16,get));
    run.width=0;
    CHECK(!run.Keep(input,16,get));
    CHECK(stats.retained==2 && stats.issued==5);
}

void Differential() {
    Vertex_Registers file;
    Stats stats{};
    Device d;
    std::memset(d.actual.data(),0xa5,sizeof d.actual);
    Bank reference=d.actual,input{};
    bool known[255]{};
    unsigned requests=0,sent=0,trimmed=0,vectors=0,written=0;
    auto apply=[&](unsigned first,unsigned count) {
        CHECK(first<255 && count && count<=255-first);
        auto begin=first+count,end=first;
        for (unsigned i=first;i<first+count;++i) {
            if (!known[i] || std::memcmp(reference.data()+4*i,input.data()+4*i,16)) {
                if (i<begin) begin=i;
                end=i+1;
            }
            known[i]=true;
        }
        const auto* p=input.data()+4*first;
        std::memcpy(reference.data()+4*first,p,16*count);
        CHECK(file.Upload(&d,first,p,count,stats)==S_OK);
        ++requests;
        vectors+=count;
        if (begin<end) {
            CHECK(d.first==begin && d.count==end-begin);
            ++sent;
            written+=end-begin;
            trimmed+=end-begin<count;
        }
        CHECK(d.calls==sent && !std::memcmp(d.actual.data(),reference.data(),sizeof reference));
        Counters(stats,requests,sent,trimmed,vectors,written);
    };
    apply(0,8);
    apply(0,8);
    apply(4,9);
    apply(70,7);
    apply(72,4);
    apply(252,3);
    apply(244,11);
    apply(0,255);
    apply(0,255);
    // Same address with changed contents. Preserve both signed zero and
    // NaN payload bits. A float comparison would mis-handle both cases.
    input[4*71+3]=std::bit_cast<float>(0x80000000u);
    input[4*73+2]=std::bit_cast<float>(0x7fc00001u);
    apply(68,9);
    apply(68,9);
    input[4*73+2]=std::bit_cast<float>(0x7fc00002u);
    apply(68,9);
    input[4*254+3]=7.f;
    apply(0,255);
    std::mt19937 rng(314159);
    for (unsigned i=0;i<4096;++i) {
        if (i%137==0) {
            file.Reset();
            std::memset(known,0,sizeof known);
            std::memset(d.actual.data(),0x5a,sizeof d.actual);
            reference=d.actual;
        }
        const auto first=rng()%255,count=1+rng()%(255-first);
        for (unsigned j=0,n=rng()%6;j<n;++j)
            input[4*first+rng()%(4*count)]=std::bit_cast<float>(std::uint32_t(rng()));
        apply(first,count);
    }
}

void Failures() {
    for (HRESULT hr : {HRESULT(D3DERR_DEVICELOST),HRESULT(D3DERR_DEVICENOTRESET),HRESULT(E_FAIL),HRESULT(S_FALSE)}) {
        Vertex_Registers file;
        Device d;
        Stats s{};
        float original[32]{},update[32]{};
        update[9]=1.f;
        CHECK(file.Upload(&d,2,original,8,s)==S_OK);
        d.status=hr;
        CHECK(file.Upload(&d,2,update,8,s)==hr);
        CHECK(d.calls==2 && d.first==4 && d.count==1);
        Counters(s,2,2,1,16,9);
        // Neither the previous contents nor the failed update are trusted.
        d.status=S_OK;
        CHECK(file.Upload(&d,2,update,8,s)==S_OK);
        CHECK(d.calls==3 && d.first==2 && d.count==8);
        CHECK(!std::memcmp(d.actual.data()+8,update,sizeof update));
        Counters(s,3,3,1,24,17);
    }
}

void Invalidation() {
    Vertex_Registers file;
    Device a,b;
    Stats s{};
    Bank values{};
    auto refresh=[&](Device& d) {
        const auto before=d.calls;
        CHECK(file.Upload(&d,0,values.data(),4,s)==S_OK);
        CHECK(d.calls==before+1 && d.first==0 && d.count==4);
        CHECK(file.Upload(&d,0,values.data(),4,s)==S_OK && d.calls==before+1);
    };
    refresh(a);
    refresh(b);
    refresh(a);
    auto bypass=[&](unsigned first,const float* data,unsigned count,HRESULT status) {
        const auto before=a.calls;
        const auto saved=s;
        CHECK(file.Upload(&a,first,data,count,s)==status);
        CHECK(a.calls==before+1 && a.first==first && a.count==count);
        Counters(s,saved.requested,saved.submitted,saved.trimmed,saved.registers,saved.written);
        refresh(a);
    };
    bypass(255,values.data(),1,S_OK);
    bypass(254,values.data(),2,S_OK);
    bypass(0,values.data(),256,S_OK);
    bypass(0,nullptr,1,D3DERR_INVALIDCALL);
    bypass(3,values.data(),0,D3DERR_INVALIDCALL);
    bypass(~0u,values.data(),2,D3DERR_INVALIDCALL);
    bypass(2,values.data(),~0u,D3DERR_INVALIDCALL);
}

struct Mesh_Device : Device {
    unsigned draws=0;
    HRESULT SetIndices(IDirect3DIndexBuffer9*) { return E_FAIL; }
    HRESULT SetStreamSource(UINT,IDirect3DVertexBuffer9*,UINT,UINT) { return E_FAIL; }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) { return S_OK; }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
        ++draws;
        return S_OK;
    }
};

void Begin(Tape& tape,bool paid) {
    CHECK(tape.Init(8192));
    tape.controls=_mm_getcsr();
    if (paid) tape.tick_geometry=std::make_shared<int>(1);
    CHECK(tape.Push("BeginScene",[](IDirect3DDevice9*) noexcept { return S_OK; }));
}
void End(Tape& tape) {
    CHECK(tape.Push("EndScene",[](IDirect3DDevice9*) noexcept { return S_OK; }));
    CHECK(!tape.malformed);
}

void Dispatch(bool enabled,bool paid) {
    Mesh_Device d;
    auto source=std::make_unique<Tape>();
    independent_registers=enabled;
    Begin(*source,paid);
    source->Start_World(.25f);
    std::array<float,28> values{};
    for (unsigned i=0;i<values.size();++i) values[i]=float(i+1);
    auto append=[&]() {
        // Real packed mesh has a gap in physical register space.
        CHECK(source->Push("DrawMesh",[&d,values](IDirect3DDevice9*) noexcept {
            Mesh mesh{};
            mesh.low=4;
            mesh.high_first=252;
            mesh.high_count=3;
            mesh.constants=values.data();
            const auto hr=mesh.Submit(&d);
            if (SUCCEEDED(hr)) {
                CHECK(!std::memcmp(d.actual.data(),values.data(),64));
                CHECK(!std::memcmp(d.actual.data()+4*252,values.data()+16,48));
            }
            return hr;
        }));
    };
    append();
    append();
    values[5]=-5.f;
    values[23]=-23.f;
    append();
    CHECK(source->Push("OtherState",[&d](IDirect3DDevice9*) noexcept {
        d.actual.fill(-1.f);
        return S_OK;
    }));
    append();
    source->Close_World();
    End(*source);
    independent_registers=false;
    source->Execute();
    CHECK(!source->result.errors && d.draws==4);
    if (enabled && paid) {
        CHECK(d.calls==6);
        Counters(source->result.vs,8,6,2,28,16);
    } else {
        CHECK(d.calls==8);
        Counters(source->result.vs,0,0,0,0,0);
    }
    const auto before=d.calls;
    auto target=std::make_unique<Tape>();
    target->controls=source->controls;
    CHECK(target->Resample(*source,.75f)==S_OK);
    CHECK(d.calls==before+8 && d.draws==8 && target->result.samples==4);
    Counters(target->result.vs,0,0,0,0,0);
    CHECK(!sampling && !sample_result && !Tape::executing && sample_alpha<0);
}

void Reentry() {
    Device d;
    auto outer=std::make_unique<Tape>(),inner=std::make_unique<Tape>();
    independent_registers=true;
    Begin(*inner,true);
    Begin(*outer,true);
    float values[4]{1.f,2.f,3.f,4.f};
    auto push=[&](Tape& tape) {
        CHECK(tape.Push("DrawMesh",[&](IDirect3DDevice9*) noexcept {
            const auto hr=Tape::Upload_Vertex(&d,4,values,1);
            CHECK(!std::memcmp(d.actual.data()+16,values,16));
            return hr;
        }));
    };
    push(*inner);
    push(*inner);
    End(*inner);
    push(*outer);
    CHECK(outer->Push("DrawMesh",[&](IDirect3DDevice9*) noexcept {
        inner->Execute();
        d.actual.fill(-1.f);
        return S_OK;
    }));
    push(*outer);
    CHECK(outer->Push("DrawMesh",[&](IDirect3DDevice9*) noexcept {
        CHECK(outer->Resample(*inner,.5f)==D3DERR_INVALIDCALL);
        d.actual.fill(-2.f);
        return S_OK;
    }));
    push(*outer);
    End(*outer);
    independent_registers=false;
    outer->Execute();
    CHECK(!outer->result.errors && !inner->result.errors && d.calls==5);
    Counters(inner->result.vs,0,0,0,0,0);
    Counters(outer->result.vs,3,3,0,3,3);
}
}

int main() {
    Numeric_Inputs();
    Differential();
    Failures();
    Invalidation();
    Dispatch(false,true);
    Dispatch(true,false);
    Dispatch(true,true);
    Reentry();
    std::puts("Vertex register differential, failure, reset and tape checks passed");
    return 0;
}
