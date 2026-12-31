// Standalone MSVC C++20 coverage of the production Mesh::Submit template.
// The D3D resources are stack objects. No real device or renderer is started.
#include "game/render/frame_mesh.hpp"
#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <thread>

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

using engine::graphics::mesh_inputs::Geometry_Page;
using engine::graphics::frames::Tape;

void Check_Refs(const Device& device,ULONG expected) {
    CHECK(device.indices.refs==expected && device.stream.refs==expected &&
          device.declaration.refs==expected);
}

template<class Page> Mesh Shared_Command(Device& device,Page& page) {
    // Neither the game mesh nor its level arrays survive extraction.
    int vertices[]={11,45,75},triangles[]={3,12,23};
    engine::graphics::Mesh_Geometry input{};
    input.Vertices=112;
    input.Primitives=50;
    input.Stride=36;
    input.Levels=3;
    input.Vertex_Levels={vertices,vertices+3,vertices+3};
    input.Primitive_Levels={triangles,triangles+3,triangles+3};
    input.Indices=&device.indices;
    input.Vertices_Buffer=&device.stream;
    const auto* owned=page.Intern(input,static_cast<IDirect3DVertexDeclaration9*>(&device.declaration));
    CHECK(owned && !owned->key);
    Mesh mesh{};
    mesh.shared=owned;
    mesh.stride=owned->view.Stride;
    mesh.change_indices=mesh.change_stream=true;
    mesh.base={owned->view.Vertex_Levels.First[2],owned->view.Primitive_Levels.First[2]};
    mesh.levels=mesh.selected=1;
    return mesh;
}

void Sky_Submission() {
    using engine::graphics::mesh_inputs::Sky_Page;
    Device device;
    auto tape=std::make_unique<Tape>();
    CHECK(tape->Init(4096));
    tape->controls=_mm_getcsr();
    std::weak_ptr<Sky_Page> lifetime;
    {
        auto page=std::make_shared<Sky_Page>();
        lifetime=page;
        tape->sky_geometry=page;
        auto mesh=Shared_Command(device,*page);
        mesh.sky=true;
        CHECK(tape->Push("DrawMesh",[mesh,&device](IDirect3DDevice9*) noexcept {
            return mesh.Submit(&device);
        }));
    }
    CHECK(lifetime.use_count()==1);
    std::thread worker([&]{ tape->Execute(); });
    worker.join();
    const auto& r=tape->result;
    CHECK(!r.errors && !r.asset_draws && !r.tick_draws && r.sky_submitted==1);
    CHECK(r.sky_first && r.sky_last==r.sky_first && r.first<=r.sky_first && r.sky_last<=r.final);
    Check_Refs(device,2);
    tape->Clear();
    CHECK(lifetime.expired() && !tape->sky_geometry);
    Check_Refs(device,1);
}

void Shared_Submission() {
    Device device;
    auto tape=std::make_unique<Tape>();
    CHECK(tape->Init(4096));
    tape->controls=_mm_getcsr();
    std::weak_ptr<Geometry_Page> lifetime;
    {
        auto act=std::make_shared<Geometry_Page>();
        lifetime=act;
        tape->geometry_page=act;
        Mesh mesh=Shared_Command(device,*act);
        mesh.constants=tape->Optional<float>(20);
        CHECK(mesh.constants);
        mesh.low=2;
        mesh.high_first=252;
        mesh.high_count=3;
        const auto copy=mesh;
        CHECK(copy.shared && &copy.Resources()==mesh.shared);
        CHECK(!copy.indices.Get() && !copy.stream.Get() && !copy.declaration.Get());
        Check_Refs(device,2);
        device.Expect(copy,"ISVLHD",S_FALSE);
        constexpr std::string_view order="ISVLH";
        for (std::size_t i=0;i<order.size();++i) {
            device.fail=order[i];
            device.Expect(copy,order.substr(0,i+1),D3DERR_DEVICELOST);
        }
        device.fail=0;
        device.draw_status=E_OUTOFMEMORY;
        device.Expect(copy,"ISVLHD",E_OUTOFMEMORY);
        device.draw_status=S_OK;
        device.calls=device.draws=0;
        CHECK(copy.Submit_View(&device,copy.constants,false,true)==S_OK);
        CHECK(std::string_view(device.trace,device.calls)=="SVLHD");
        const auto boundary=[](IDirect3DDevice9*) noexcept { return S_OK; };
        CHECK(tape->Push("BeginScene",boundary));
        CHECK(tape->Push("DrawMesh",[copy,&device](IDirect3DDevice9*) noexcept {
            return copy.Submit(&device);
        }));
        CHECK(tape->Push("EndScene",boundary));
        CHECK(!tape->malformed && tape->meshes==1);
        Check_Refs(device,2);
    }
    // The tape is the only remaining owner. Its command has only a raw
    // pointer into the page and the bindings have to be established afresh.
    CHECK(!lifetime.expired() && lifetime.use_count()==1);
    device.bound_indices=nullptr;
    device.bound_stream=nullptr;
    device.calls=device.draws=0;
    tape->Execute();
    CHECK(!tape->result.errors && tape->result.samples==1 && tape->result.asset_draws==1 && device.draws==1);
    CHECK(std::string_view(device.trace,device.calls)=="ISVLHD");
    Check_Refs(device,2);
    tape->Clear();
    CHECK(lifetime.expired() && !tape->geometry_page);
    Check_Refs(device,1);
}

void Translated_Lease() {
    namespace frames=engine::graphics::frames;
    Device device;
    auto source=std::make_unique<Tape>();
    auto view=std::make_unique<Tape>();
    source->frame=view->frame=17;
    source->generation=view->generation=3;
    source->serial=20;
    view->serial=21;
    const auto enabled=std::exchange(frames::share_assets,true);
    source->Start_World(.25f);
    CHECK(source->Publishing_Assets());
    auto page=std::make_shared<Geometry_Page>();
    source->geometry_page=page;
    std::weak_ptr<Geometry_Page> lifetime=page;
    auto command=Shared_Command(device,*page);
    page.reset();
    source->Close_World();
    view->view_source=source.get();
    view->view_open=true;
    CHECK(view->View_Assets()==source.get() && !view->Publishing_Assets());
    ++view->generation;
    CHECK(!view->View_Assets());
    --view->generation;
    ++view->serial;
    CHECK(!view->View_Assets());
    --view->serial;
    ++frames::resource_revision;
    CHECK(!view->View_Assets());
    --frames::resource_revision;
    frames::display_updates.Begin(&device);
    CHECK(!view->View_Assets());
    frames::display_updates.End(&device,S_OK);
    CHECK(view->View_Assets()==source.get());
    auto act=std::static_pointer_cast<Geometry_Page>(view->View_Assets()->geometry_page);
    CHECK(command.shared==&act->entries[0] && lifetime.use_count()==2);
    view->view_open=false;
    CHECK(!view->View_Assets());
    // A synchronous prefix can retire before task cleanup. Drop the
    // dependent first. ACT must still be able to complete the native pass.
    view->Clear();
    source->Clear();
    CHECK(!lifetime.expired() && lifetime.use_count()==1);
    CHECK(act->entries[0].view.Vertex_Levels.First[1]==45);
    CHECK(act->entries[0].view.Primitive_Levels.First[2]==23);
    Check_Refs(device,2);
    device.Expect(command,"ISVD",S_FALSE);
    command={};
    act.reset();
    CHECK(lifetime.expired());
    Check_Refs(device,1);
    frames::share_assets=enabled;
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
    Sky_Submission();
    Shared_Submission();
    Translated_Lease();
    std::puts("Mesh submission, shared pins, translated leases, binding order and HRESULTs passed");
}
