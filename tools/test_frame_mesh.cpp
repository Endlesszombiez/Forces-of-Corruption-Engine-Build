// Standalone MSVC C++20 coverage of the production Mesh::Submit template.
// The D3D resources are stack objects. No real device or renderer is started.
#include "game/render/frame_mesh.hpp"
#include <cstdio>
#include <cstdlib>
#include <string_view>

using engine::graphics::frames::Mesh;
namespace {
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Mesh replay check failed at line %d\n",line);
    std::abort();
}
#define CHECK(condition) Check((condition),__LINE__)

template<class Interface> struct Resource : Interface {
    ULONG refs=1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs>1); return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { return E_NOTIMPL; }
};
template<class Interface,class Desc,D3DRESOURCETYPE Kind>
struct Buffer final : Resource<Interface> {
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID,const void*,DWORD,DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID,void*,DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) override { return E_NOTIMPL; }
    DWORD STDMETHODCALLTYPE SetPriority(DWORD) override { return 0; }
    DWORD STDMETHODCALLTYPE GetPriority() override { return 0; }
    void STDMETHODCALLTYPE PreLoad() override {}
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return Kind; }
    HRESULT STDMETHODCALLTYPE Lock(UINT,UINT,void**,DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Unlock() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDesc(Desc*) override { return E_NOTIMPL; }
};
struct Declaration final : Resource<IDirect3DVertexDeclaration9> {
    HRESULT STDMETHODCALLTYPE GetDeclaration(D3DVERTEXELEMENT9*,UINT*) override { return E_NOTIMPL; }
};

struct Device {
    Buffer<IDirect3DIndexBuffer9,D3DINDEXBUFFER_DESC,D3DRTYPE_INDEXBUFFER> indices;
    Buffer<IDirect3DVertexBuffer9,D3DVERTEXBUFFER_DESC,D3DRTYPE_VERTEXBUFFER> stream;
    Declaration declaration;
    IDirect3DIndexBuffer9* bound_indices=nullptr;
    IDirect3DVertexBuffer9* bound_stream=nullptr;
    const float* packed=nullptr;
    unsigned low=0,high=0;
    char fail=0;
    char trace[8]{};
    unsigned calls=0,draws=0;
    HRESULT draw_status=S_FALSE;

    HRESULT Call(char code) {
        CHECK(calls<sizeof(trace));
        trace[calls++]=code;
        return code==fail ? D3DERR_DEVICELOST : S_OK;
    }
    HRESULT SetIndices(IDirect3DIndexBuffer9* value) {
        if (!value) return D3DERR_INVALIDCALL;
        CHECK(value==&indices);
        bound_indices=value;
        return Call('I');
    }
    HRESULT SetStreamSource(UINT slot,IDirect3DVertexBuffer9* value,UINT offset,UINT stride) {
        if (!value) return D3DERR_INVALIDCALL;
        CHECK(value==&stream && slot==0 && offset==0 && stride==36);
        bound_stream=value;
        return Call('S');
    }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9* value) {
        if (!value) return D3DERR_INVALIDCALL;
        CHECK(value==&declaration);
        return Call('V');
    }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        CHECK(count && packed);
        if (!first) {
            CHECK(count==low && data==packed);
            return Call('L');
        }
        // High registers start at c252 on the device but immediately follow
        // the low range in the packet. With low=0 they start at byte zero.
        CHECK(first==252 && count==high && data==packed+4*low);
        return Call('H');
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE type,INT base,UINT minimum,UINT vertices,
                                 UINT start,UINT triangles) {
        CHECK(type==D3DPT_TRIANGLELIST && !base && !minimum && !start);
        CHECK(vertices==75 && triangles==23);
        ++draws;
        Call('D');
        if (bound_indices!=&indices || bound_stream!=&stream) return D3DERR_INVALIDCALL;
        return draw_status;
    }
    void Expect(const Mesh& mesh,std::string_view sequence,HRESULT expected) {
        calls=draws=0;
        packed=mesh.constants;
        low=mesh.low;
        high=mesh.high_count;
        CHECK(mesh.Submit(this)==expected);
        CHECK(std::string_view(trace,calls)==sequence);
        CHECK(draws==unsigned(sequence.ends_with('D')));
    }
};

void Geometry() {
    Mesh m{};
    const Mesh::Level table[]={{7,2},{32,9},{75,23}};
    m.base={101,35};
    m.levels=1;
    m.selected=1;
    m.table=table;
    m.count=3;
    CHECK(m.Geometry().vertices==101 && m.Geometry().triangles==35);
    m.levels=4;
    CHECK(m.Geometry().vertices==32 && m.Geometry().triangles==9);
    m.selected=4;
    CHECK(m.Geometry().vertices==75 && m.Geometry().triangles==23);
    m.count=0;
    m.table=nullptr;
    m.selected=3;
    // The legacy path divides before multiplying, truncating each quotient.
    CHECK(m.Geometry().vertices==75 && m.Geometry().triangles==24);
}

void Submission() {
    Device device;
    const Mesh::Level table[]={{11,3},{45,12},{75,23}};
    float constants[4*(2+3)]{};
    Mesh mesh{};
    mesh.indices=&device.indices;
    mesh.stream=&device.stream;
    mesh.declaration=&device.declaration;
    mesh.change_indices=mesh.change_stream=true;
    mesh.stride=36;
    mesh.base={112,50};
    mesh.levels=3;
    mesh.selected=2;
    mesh.count=3;
    mesh.table=table;
    mesh.constants=constants;
    mesh.low=2;
    mesh.high_first=252;
    mesh.high_count=3;

    device.Expect(mesh,"ISVLHD",S_FALSE);
    constexpr std::string_view order="ISVLH";
    for (std::size_t i=0;i<order.size();++i) {
        device.fail=order[i];
        device.Expect(mesh,order.substr(0,i+1),D3DERR_DEVICELOST);
    }
    device.fail=0;
    device.draw_status=E_OUTOFMEMORY;
    device.Expect(mesh,"ISVLHD",E_OUTOFMEMORY);
    device.draw_status=S_OK;
    mesh.change_indices=false;
    mesh.low=0;
    device.Expect(mesh,"SVHD",S_OK);
    mesh.change_indices=true;
    mesh.change_stream=false;
    mesh.low=2;
    mesh.high_count=0;
    device.Expect(mesh,"IVLD",S_OK);
    mesh.change_indices=false;
    mesh.low=0;
    mesh.constants=nullptr;
    device.Expect(mesh,"VD",S_OK);
    CHECK(device.indices.refs==2 && device.stream.refs==2 && device.declaration.refs==2);

    // An omitted binding relies on the native device's previous state.
    device.bound_stream=nullptr;
    device.Expect(mesh,"VD",D3DERR_INVALIDCALL);
    device.bound_stream=&device.stream;
    device.bound_indices=nullptr;
    device.Expect(mesh,"VD",D3DERR_INVALIDCALL);

    // Capture normally filters missing resources. If a device rejects a
    // null binding, submission must return its error before any draw.
    mesh.change_indices=mesh.change_stream=true;
    mesh.indices.Reset();
    device.Expect(mesh,"",D3DERR_INVALIDCALL);
    mesh.indices=&device.indices;
    mesh.stream.Reset();
    device.Expect(mesh,"I",D3DERR_INVALIDCALL);
    mesh.stream=&device.stream;
    mesh.declaration.Reset();
    device.Expect(mesh,"IS",D3DERR_INVALIDCALL);
    mesh={};
    CHECK(device.indices.refs==1 && device.stream.refs==1 && device.declaration.refs==1);
}
}

int main() {
    Geometry();
    Submission();
    std::puts("Mesh geometry, binding order, packed constants, cache, lifetimes and HRESULTs passed");
}
