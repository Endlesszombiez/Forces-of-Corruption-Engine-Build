// Standalone MSVC C++20. Exercise pre-cache D3DX callbacks without a device.
#include "game/render/primitive_program.hpp"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace engine::graphics::programs;

void Check(bool ok,int line) {
    if (!ok) {
        std::fprintf(stderr,"Primitive program check failed at line %d\n",line);
        std::abort();
    }
}
#define CHECK(x) Check(bool(x),__LINE__)

// Stack storage lets the test observe retirement after the final Release.
// Use actual D3D interfaces so Program's IUnknown downcasts are valid.
template<class Interface> struct Pinned : Interface {
    ULONG refs=1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void** out) override {
        if (!out) return E_POINTER;
        *out=nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { CHECK(refs); return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs); return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { return E_NOTIMPL; }
};
template<class Interface> struct Shader final : Pinned<Interface> {
    HRESULT STDMETHODCALLTYPE GetFunction(void*,UINT*) override { return E_NOTIMPL; }
};
struct Texture final : Pinned<IDirect3DBaseTexture9> {
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID,const void*,DWORD,DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID,void*,DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) override { return E_NOTIMPL; }
    DWORD STDMETHODCALLTYPE SetPriority(DWORD) override { return 0; }
    DWORD STDMETHODCALLTYPE GetPriority() override { return 0; }
    void STDMETHODCALLTYPE PreLoad() override {}
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return D3DRTYPE_TEXTURE; }
    DWORD STDMETHODCALLTYPE SetLOD(DWORD) override { return 0; }
    DWORD STDMETHODCALLTYPE GetLOD() override { return 0; }
    DWORD STDMETHODCALLTYPE GetLevelCount() override { return 1; }
    HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(D3DTEXTUREFILTERTYPE) override { return E_NOTIMPL; }
    D3DTEXTUREFILTERTYPE STDMETHODCALLTYPE GetAutoGenFilterType() override { return D3DTEXF_NONE; }
    void STDMETHODCALLTYPE GenerateMipSubLevels() override {}
};
struct Resources {
    Texture texture;
    Shader<IDirect3DVertexShader9> vertex;
    Shader<IDirect3DPixelShader9> pixel;
};
constexpr DWORD format=D3DFVF_XYZ|D3DFVF_DIFFUSE;
constexpr float values[]{1.f,2.f,3.f,4.f,std::bit_cast<float>(0x80000000u),6.f,7.f,8.f};
constexpr char sequence[]="RSAGTVvPpTtxyr";

struct Manager {
    Resources& pins;
    unsigned fail=0,calls=0;
    char order[65]{};
    HRESULT Mark(char token) {
        CHECK(calls<64);
        order[calls++]=token;
        if (calls==fail) return D3DERR_DEVICELOST;
        // A positive HRESULT must not terminate playback.
        return calls==1 ? S_FALSE : S_OK;
    }
    HRESULT SetRenderState(D3DRENDERSTATETYPE state,DWORD value) {
        CHECK(state==D3DRS_ZWRITEENABLE && value<=1);
        return Mark(value ? 'r' : 'R');
    }
    HRESULT SetSamplerState(DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value) {
        CHECK(stage==3 && key==D3DSAMP_MAGFILTER && value==D3DTEXF_LINEAR);
        return Mark('S');
    }
    HRESULT SetTextureStageState(DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value) {
        CHECK(stage==1 && key==D3DTSS_ALPHAARG1 && value==D3DTA_TEXTURE);
        return Mark('A');
    }
    HRESULT SetFVF(DWORD value) {
        CHECK(value==format);
        return Mark('G');
    }
    HRESULT SetTexture(DWORD stage,IDirect3DBaseTexture9* texture) {
        CHECK(stage==3 && (!texture || (texture==&pins.texture && pins.texture.refs)));
        return Mark(texture ? 'T' : 't');
    }
    HRESULT SetVertexShader(IDirect3DVertexShader9* shader) {
        CHECK(!shader || (shader==&pins.vertex && pins.vertex.refs));
        return Mark(shader ? 'V' : 'x');
    }
    HRESULT SetPixelShader(IDirect3DPixelShader9* shader) {
        CHECK(!shader || (shader==&pins.pixel && pins.pixel.refs));
        return Mark(shader ? 'P' : 'y');
    }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        if (count==256) {
            CHECK(!first);
            for (unsigned i=0;i<1024;++i) CHECK(data[i]==float(i));
        } else {
            CHECK(first==254 && count==2 && !std::memcmp(data,values,sizeof values));
        }
        return Mark('v');
    }
    HRESULT SetPixelShaderConstantF(UINT first,const float* data,UINT count) {
        CHECK(first==7 && count==1 && !std::memcmp(data,values+4,16));
        return Mark('p');
    }
};

void RecordPass(Program& p,Resources& pins) {
    float source[8];
    std::memcpy(source,values,sizeof values);
    p.Record(Code::Render,D3DRS_ZWRITEENABLE,0);
    p.Record(Code::Sampler,3,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
    p.Record(Code::Stage,1,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
    p.Record(Code::Fvf,format);
    p.Record(Code::Texture,3,0,0,&pins.texture);
    p.Record(Code::Vertex,0,0,0,&pins.vertex);
    p.Upload(Code::VertexF,254,source,2);
    p.Record(Code::Pixel,0,0,0,&pins.pixel);
    p.Upload(Code::PixelF,7,source+4,1);
    p.Record(Code::Texture,3,0,0,&pins.texture);
    p.Record(Code::Texture,3);
    p.Record(Code::Vertex);
    p.Record(Code::Pixel);
    p.Record(Code::Render,D3DRS_ZWRITEENABLE,1);
    std::memset(source,0,sizeof source);
}

void Replay() {
    Resources pins;
    {
        Program p;
        RecordPass(p,pins);
        CHECK(p.Valid() && p.Size()==sizeof(sequence)-1);
        CHECK(pins.texture.refs==3 && pins.vertex.refs==2 && pins.pixel.refs==2);
        {
            Program copy;
            RecordPass(copy,pins);
            CHECK(copy.Same(p) && p.Same(copy));
            CHECK(pins.texture.refs==5 && pins.vertex.refs==3 && pins.pixel.refs==3);
            copy.Clear();
            CHECK(copy.Valid() && !copy.Size() && !p.Same(copy));
        }
        CHECK(pins.texture.Release()==2);
        CHECK(pins.vertex.Release()==1);
        CHECK(pins.pixel.Release()==1);
        for (unsigned fail=0;fail<=p.Size();++fail) {
            Manager manager{pins,fail};
            const auto result=p.Apply(manager);
            CHECK(result==(fail ? D3DERR_DEVICELOST : S_OK));
            CHECK(manager.calls==(fail ? fail : p.Size()));
            CHECK(!std::memcmp(manager.order,sequence,manager.calls));
            CHECK(pins.texture.refs==2 && pins.vertex.refs==1 && pins.pixel.refs==1);
        }
    }
    CHECK(!pins.texture.refs && !pins.vertex.refs && !pins.pixel.refs);
}

void Equality() {
    Resources a,b;
    Program left,right;
    float inputs[]{0.f,1.f,2.f,std::bit_cast<float>(0x7fc00001u)};
    left.Upload(Code::VertexF,1,inputs,1);
    right.Upload(Code::VertexF,1,inputs,1);
    CHECK(left.Same(right));
    right.Clear();
    inputs[0]=std::bit_cast<float>(0x80000000u);
    right.Upload(Code::VertexF,1,inputs,1);
    CHECK(!left.Same(right));
    inputs[0]=0.f;
    inputs[3]=std::bit_cast<float>(0x7fc00002u);
    right.Clear();
    right.Upload(Code::VertexF,1,inputs,1);
    CHECK(!left.Same(right));

    auto compare=[&](Code code,DWORD stage,DWORD key,DWORD value) {
        left.Clear();
        right.Clear();
        left.Record(Code::Sampler,1,2,3);
        right.Record(code,stage,key,value);
        return left.Same(right);
    };
    CHECK(compare(Code::Sampler,1,2,3));
    CHECK(!compare(Code::Stage,1,2,3));
    CHECK(!compare(Code::Sampler,0,2,3));
    CHECK(!compare(Code::Sampler,1,1,3));
    CHECK(!compare(Code::Sampler,1,2,4));

    left.Clear();
    right.Clear();
    left.Record(Code::Texture,3,0,0,&a.texture);
    right.Record(Code::Texture,3,0,0,&b.texture);
    CHECK(!left.Same(right));
    right.Clear();
    right.Record(Code::Texture,3,0,0,&a.texture);
    CHECK(left.Same(right));
    right.Reject();
    CHECK(!right.Same(right) && !left.Same(right) && !right.Same(left));
}

void Limits() {
    Resources pins;
    Program p;
    auto noCalls=[&] {
        Manager manager{pins};
        CHECK(p.Apply(manager)==D3DERR_INVALIDCALL && !manager.calls);
    };
    noCalls();
    for (unsigned i=0;i<64;++i) p.Record(Code::Fvf,format);
    Manager full{pins};
    CHECK(p.Valid() && p.Size()==64 && p.Apply(full)==S_OK && full.calls==64);
    p.Record(Code::Texture,3,0,0,&pins.texture);
    CHECK(!p.Valid() && p.Size()==64 && pins.texture.refs==1);
    noCalls();

    float constants[1024];
    for (unsigned i=0;i<1024;++i) constants[i]=float(i);
    p.Clear();
    p.Upload(Code::VertexF,0,constants,256);
    Manager vectors{pins};
    CHECK(p.Valid() && p.Size()==1 && p.Apply(vectors)==S_OK && vectors.calls==1);
    p.Upload(Code::PixelF,0,constants,1);
    CHECK(!p.Valid() && p.Size()==1);
    noCalls();
    p.Clear();
    p.Upload(Code::VertexF,0,constants,255);
    p.Upload(Code::PixelF,7,constants,1);
    CHECK(p.Valid() && p.Size()==2);
    p.Upload(Code::PixelF,1,constants,1);
    CHECK(!p.Valid() && p.Size()==2);
    noCalls();

    auto invalid=[&](UINT first,const float* data,UINT n) {
        p.Clear();
        p.Record(Code::Texture,3,0,0,&pins.texture);
        p.Upload(Code::VertexF,first,data,n);
        p.Record(Code::Texture,3,0,0,&pins.texture);
        CHECK(!p.Valid() && p.Size()==1 && pins.texture.refs==2);
        noCalls();
        p.Clear();
        CHECK(p.Valid() && !p.Size() && pins.texture.refs==1);
    };
    invalid(0,nullptr,1);
    invalid(0,constants,0);
    invalid(256,constants,1);
    invalid(255,constants,2);
    invalid(0,constants,257);
    invalid(0,constants,~0u);
    invalid(~0u,constants,1);
    p.Record(static_cast<Code>(~0u));
    noCalls();
}

void Rigid_Bindings() {
    struct Layout {
        bool Dynamic(unsigned reg,unsigned lane) const noexcept { return reg==76 && lane<3; }
    } map;
    float a[]={1,2,3,4},b[]={8,7,6,4};
    Program x,y;
    x.Upload(Code::VertexF,76,a,1);
    y.Upload(Code::VertexF,76,b,1);
    CHECK(!x.Same(y) && x.Same_Bindings(y,map));
    x.Upload(Code::PixelF,76,a,1);
    y.Upload(Code::PixelF,76,b,1);
    CHECK(!x.Same_Bindings(y,map));
    x.Clear();
    y.Clear();
    b[3]=5;
    x.Upload(Code::VertexF,76,a,1);
    y.Upload(Code::VertexF,76,b,1);
    CHECK(!x.Same_Bindings(y,map));
    y.Clear();
    y.Upload(Code::VertexF,75,a,1);
    CHECK(!x.Same_Bindings(y,map));
    x.Clear();
    x.Upload(Code::VertexF,255,a,1);
    CHECK(!x.Same_Bindings(x,map));
    x.Clear();
    x.Upload(Code::VertexF,76,a,1);
    x.Reject();
    CHECK(!x.Same_Bindings(x,map));
}

void Pass_Audit() {
    const Audit warmup{false,false}, check{false,true}, replay{true,true};
    CHECK(warmup.Native_Close(true) && check.Native_Close(true));
    CHECK(!replay.Native_Close(true) && replay.Native_Close(false));
    CHECK(!warmup.Failed(true,true,false,false));
    CHECK(warmup.Failed(false,true,true,true));
    CHECK(check.Failed(true,true,false,true)); // a nonempty EndPass after admission
    CHECK(check.Failed(true,true,true,false));
    CHECK(replay.Failed(true,false,true,true)); // a nested bucket or barrier
    CHECK(replay.Failed(false,true,true,true));
    CHECK(!replay.Failed(true,true,true,true));
}

void Nesting() {
    Program outer,inner;
    CHECK(!recording);
    {
        Capture first(&outer);
        CHECK(recording==&outer);
        recording->Record(Code::Fvf,format);
        {
            Capture next(&inner);
            CHECK(!outer.Valid() && inner.Valid() && recording==&inner);
            recording->Record(Code::Fvf,format);
        }
        CHECK(recording==&outer && inner.Valid() && inner.Size()==1);
        recording->Record(Code::Fvf,format);
        CHECK(!outer.Valid() && outer.Size()==1);
    }
    CHECK(!recording);
    outer.Clear();
    {
        Capture first(&outer);
        {
            Capture suspend(nullptr);
            CHECK(!recording && !outer.Valid());
        }
        CHECK(recording==&outer);
    }
    CHECK(!recording);
}
}

int main() {
    Replay();
    Equality();
    Limits();
    Nesting();
    Rigid_Bindings();
    Pass_Audit();
    std::puts("Primitive program replay, COM retirement, equality, limits and nested capture passed");
}
