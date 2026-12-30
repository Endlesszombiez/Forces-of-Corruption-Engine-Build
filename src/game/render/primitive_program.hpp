#pragma once
#include <d3d9.h>
#include <cstring>
#include <utility>

namespace engine::graphics::programs {
// Owner-side program, before engine cache suppression. Only the ordinary
// frame tape, with its independent COM pins, is published to graphics.
enum class Code : unsigned { Render, Sampler, Stage, Fvf, Texture, Vertex, Pixel, VertexF, PixelF };
struct Op {
    Code code;
    DWORD a,b,c;
    IUnknown* pin;
};
class Program {
    Op ops[64];
    alignas(16) float constants[1024];
    unsigned length=0,used=0;
    bool valid=true;
public:
    Program()=default;
    Program(const Program&)=delete;
    ~Program() { Clear(); }
    unsigned Size() const noexcept { return length; }
    bool Valid() const noexcept { return valid; }
    void Reject() noexcept { valid=false; }
    void Clear() noexcept {
        while (length) if (auto* pin=ops[--length].pin) pin->Release();
        used=0;
        valid=true;
    }
    void Record(Code code,DWORD a=0,DWORD b=0,DWORD c=0,IUnknown* pin=nullptr) noexcept {
        if (!valid || length==64) { Reject(); return; }
        ops[length++]={code,a,b,c,pin};
        if (pin) pin->AddRef();
    }
    void Upload(Code code,UINT first,const float* source,UINT count) noexcept {
        if (!source || !count || count>(1024-used)/4 || first>256-count) { Reject(); return; }
        Record(code,first,count,used);
        if (!valid) return;
        std::memcpy(constants+used,source,16*count);
        used+=4*count;
    }
    // ACT only. Validate all state operations before cache suppression.
    // Variable lanes are independently checked against the native upload.
    template<class Map>
    bool Same_Bindings(const Program& other,const Map& map) const noexcept {
        if (!valid || !other.valid || !length || length!=other.length || used!=other.used) return false;
        bool vertex=false;
        for (unsigned i=0;i<length;++i) {
            const auto& x=ops[i];
            const auto& y=other.ops[i];
            if (x.code!=y.code || x.a!=y.a || x.b!=y.b || x.c!=y.c || x.pin!=y.pin) return false;
            if (x.code==Code::VertexF) {
                if (x.a+x.b>255) return false;
                vertex=true;
            } else if (x.code!=Code::PixelF) continue;
            if (!x.b || x.c>=used || x.b>(used-x.c)/4) return false;
            for (unsigned j=0;j<4*x.b;++j) {
                if (x.code==Code::VertexF && map.Dynamic(x.a+j/4,j%4)) continue;
                if (std::memcmp(constants+x.c+j,other.constants+x.c+j,sizeof(float))) return false;
            }
        }
        return vertex;
    }
    bool Same(const Program& other) const noexcept {
        if (!valid || !other.valid || length!=other.length || used!=other.used ||
            std::memcmp(constants,other.constants,used*sizeof(float))) return false;
        for (unsigned i=0;i<length;++i) {
            const auto& x=ops[i];
            const auto& y=other.ops[i];
            if (x.code!=y.code || x.a!=y.a || x.b!=y.b || x.c!=y.c || x.pin!=y.pin) return false;
        }
        return true;
    }
    template<class Manager>
    HRESULT Apply(Manager& manager) const noexcept {
        if (!valid || !length) return D3DERR_INVALIDCALL;
        for (unsigned i=0;i<length;++i) {
            const auto& op=ops[i];
            HRESULT hr=D3DERR_INVALIDCALL;
            switch (op.code) {
            case Code::Render: hr=manager.SetRenderState(D3DRENDERSTATETYPE(op.a),op.b);break;
            case Code::Sampler: hr=manager.SetSamplerState(op.a,D3DSAMPLERSTATETYPE(op.b),op.c);break;
            case Code::Stage: hr=manager.SetTextureStageState(op.a,D3DTEXTURESTAGESTATETYPE(op.b),op.c);break;
            case Code::Fvf: hr=manager.SetFVF(op.a);break;
            case Code::Texture: hr=manager.SetTexture(op.a,static_cast<IDirect3DBaseTexture9*>(op.pin));break;
            case Code::Vertex: hr=manager.SetVertexShader(static_cast<IDirect3DVertexShader9*>(op.pin));break;
            case Code::Pixel: hr=manager.SetPixelShader(static_cast<IDirect3DPixelShader9*>(op.pin));break;
            case Code::VertexF: hr=manager.SetVertexShaderConstantF(op.a,constants+op.c,op.b);break;
            case Code::PixelF: hr=manager.SetPixelShaderConstantF(op.a,constants+op.c,op.b);break;
            }
            if (FAILED(hr)) return hr;
        }
        return S_OK;
    }
};
// Pass pairing follows the actual opened effect even if recording stops.
// A replay has no native pass to close on that object. A replacement
// receives its own ordinary callback and invalidates this observation.
struct Audit {
    bool replay,admitted;
    bool Native_Close(bool same) const noexcept { return !replay || !same; }
    bool Failed(bool same,bool current,bool clean,bool exact) const noexcept {
        return !same || ((replay || admitted) && (!current || !clean || !exact));
    }
};
inline thread_local Program* recording=nullptr;
class Capture {
    Program* outer;
public:
    explicit Capture(Program* program) noexcept : outer(std::exchange(recording,program)) {
        if (outer) outer->Reject();
    }
    Capture(const Capture&)=delete;
    ~Capture() { recording=outer; }
};
}
