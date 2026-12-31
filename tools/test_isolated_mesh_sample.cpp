// Standalone native MSVC x64 C++20 tests for isolated_mesh_sample.hpp.
// Build with /std:c++20 /O2 /EHsc /Isrc /DNOMINMAX.
#ifdef NDEBUG
#error Compile this test with assertions enabled
#endif
#include "game/render/isolated_mesh_sample.hpp"
#include "game/render/frame_consumer.hpp"
#include <cassert>
#include <cmath>
#include <concepts>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <type_traits>
#include <vector>

using namespace engine::graphics::frames;
using namespace engine::graphics::frames::isolated_sample;

namespace {

void Check(bool ok, int line) noexcept {
    if (ok) return;
    std::fprintf(stderr, "Isolated mesh sample check failed at line %d\n", line);
    std::abort();
}
#define CHECK(cond) Check((cond), __LINE__)

// Compile-time registration proof: ONLY Isolated_Mesh_Draw is approved.
struct Arbitrary_Draw_Functor {
    HRESULT operator()(IDirect3DDevice9*) const noexcept { return S_OK; }
};
static_assert(is_approved_draw_v<Isolated_Mesh_Draw>);
static_assert(!is_approved_draw_v<Mesh>);
static_assert(!is_approved_draw_v<Arbitrary_Draw_Functor>);
static_assert(!is_approved_draw_v<decltype([](IDirect3DDevice9*) noexcept { return S_OK; })>);
template<class T>
concept Recordable = requires(Isolated_World_Recorder& r,Tape& t,T&& item) {
    { r.Record(t,std::forward<T>(item)) } -> std::same_as<Eligibility>;
};
static_assert(!std::is_constructible_v<Isolated_Sample_Plan,Tape::Slice,Isolated_Sample_Token,float>);
static_assert(Recordable<Isolated_Mesh_Draw>);
static_assert(!Recordable<Arbitrary_Draw_Functor&>);
static_assert(!Recordable<Mesh>);

// Stack-allocated mock D3D9 COM resources matching tools/test_frame_mesh.cpp.
template<class Interface> struct Mock_Resource : Interface {
    explicit Mock_Resource(IDirect3DDevice9* device) : owner(device) {}
    IDirect3DDevice9* owner;
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** out) override {
        if (!out || !owner) return D3DERR_INVALIDCALL;
        owner->AddRef();
        *out = owner;
        return S_OK;
    }
};

template<class Interface, class Desc, D3DRESOURCETYPE Kind>
struct Mock_Buffer final : Mock_Resource<Interface> {
    Desc desc{};
    bool readable = true;
    Mock_Buffer(IDirect3DDevice9* device, D3DFORMAT format, UINT bytes) : Mock_Resource<Interface>(device) {
        desc.Type = Kind;
        desc.Format = format;
        desc.Size = bytes;
        desc.Usage = D3DUSAGE_WRITEONLY;
        desc.Pool = D3DPOOL_DEFAULT;
    }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) override { return E_NOTIMPL; }
    DWORD STDMETHODCALLTYPE SetPriority(DWORD) override { return 0; }
    DWORD STDMETHODCALLTYPE GetPriority() override { return 0; }
    void STDMETHODCALLTYPE PreLoad() override {}
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return Kind; }
    HRESULT STDMETHODCALLTYPE Lock(UINT, UINT, void**, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Unlock() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDesc(Desc* out) override {
        if (!out || !readable) return D3DERR_INVALIDCALL;
        *out = desc;
        return S_OK;
    }
};

struct Mock_Declaration final : Mock_Resource<IDirect3DVertexDeclaration9> {
    using Mock_Resource<IDirect3DVertexDeclaration9>::Mock_Resource;
    HRESULT STDMETHODCALLTYPE GetDeclaration(D3DVERTEXELEMENT9*, UINT*) override { return E_NOTIMPL; }
};

// Complete host-only IDirect3DDevice9 mock capturing only mesh draw operations.
struct Mock_Device final : IDirect3DDevice9 {
    ULONG refs = 1;
    unsigned begins = 0, ends = 0, draws = 0;
    IDirect3DIndexBuffer9* last_indices = nullptr;
    IDirect3DVertexBuffer9* last_stream = nullptr;
    IDirect3DVertexDeclaration9* last_decl = nullptr;
    UINT last_stride = 0;
    UINT last_vertices = 0, last_triangles = 0;
    float c1[4]{}, c73[4]{};
    std::vector<float> observed_x;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
    HRESULT STDMETHODCALLTYPE TestCooperativeLevel() override { return S_OK; }
    UINT STDMETHODCALLTYPE GetAvailableTextureMem() override { return 0; }
    HRESULT STDMETHODCALLTYPE EvictManagedResources() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDirect3D(IDirect3D9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3DCAPS9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDisplayMode(UINT, D3DDISPLAYMODE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT, UINT, IDirect3DSurface9*) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE SetCursorPosition(int, int, DWORD) override {}
    BOOL STDMETHODCALLTYPE ShowCursor(BOOL) override { return FALSE; }
    HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS*, IDirect3DSwapChain9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSwapChain(UINT, IDirect3DSwapChain9**) override { return E_NOTIMPL; }
    UINT STDMETHODCALLTYPE GetNumberOfSwapChains() override { return 0; }
    HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Present(const RECT*, const RECT*, HWND, const RGNDATA*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT, UINT, D3DBACKBUFFER_TYPE, IDirect3DSurface9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetRasterStatus(UINT, D3DRASTER_STATUS*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetDialogBoxMode(BOOL) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE SetGammaRamp(UINT, DWORD, const D3DGAMMARAMP*) override {}
    void STDMETHODCALLTYPE GetGammaRamp(UINT, D3DGAMMARAMP*) override {}
    HRESULT STDMETHODCALLTYPE CreateTexture(UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DTexture9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DVolumeTexture9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DCubeTexture9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT, DWORD, DWORD, D3DPOOL, IDirect3DVertexBuffer9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DIndexBuffer9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT, UINT, D3DFORMAT, D3DMULTISAMPLE_TYPE, DWORD, BOOL, IDirect3DSurface9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT, UINT, D3DFORMAT, D3DMULTISAMPLE_TYPE, DWORD, BOOL, IDirect3DSurface9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE UpdateSurface(IDirect3DSurface9*, const RECT*, IDirect3DSurface9*, const POINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE UpdateTexture(IDirect3DBaseTexture9*, IDirect3DBaseTexture9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetRenderTargetData(IDirect3DSurface9*, IDirect3DSurface9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetFrontBufferData(UINT, IDirect3DSurface9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE StretchRect(IDirect3DSurface9*, const RECT*, IDirect3DSurface9*, const RECT*, D3DTEXTUREFILTERTYPE) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE ColorFill(IDirect3DSurface9*, const RECT*, D3DCOLOR) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateOffscreenPlainSurface(UINT, UINT, D3DFORMAT, D3DPOOL, IDirect3DSurface9**, HANDLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetRenderTarget(DWORD, IDirect3DSurface9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetRenderTarget(DWORD, IDirect3DSurface9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetDepthStencilSurface(IDirect3DSurface9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(IDirect3DSurface9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE BeginScene() override { ++begins; return S_OK; }
    HRESULT STDMETHODCALLTYPE EndScene() override { ++ends; return S_OK; }
    HRESULT STDMETHODCALLTYPE Clear(DWORD, const D3DRECT*, DWORD, D3DCOLOR, float, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE, const D3DMATRIX*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE, D3DMATRIX*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE, const D3DMATRIX*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetLight(DWORD, const D3DLIGHT9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetLight(DWORD, D3DLIGHT9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE LightEnable(DWORD, BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD, BOOL*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD, const float*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD, float*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetRenderState(D3DRENDERSTATETYPE, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetRenderState(D3DRENDERSTATETYPE, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE, IDirect3DStateBlock9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE BeginStateBlock() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE EndStateBlock(IDirect3DStateBlock9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetTexture(DWORD, IDirect3DBaseTexture9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetTexture(DWORD, IDirect3DBaseTexture9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD, D3DTEXTURESTAGESTATETYPE, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD, D3DTEXTURESTAGESTATETYPE, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSamplerState(DWORD, D3DSAMPLERSTATETYPE, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetSamplerState(DWORD, D3DSAMPLERSTATETYPE, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT, const PALETTEENTRY*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT, PALETTEENTRY*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetScissorRect(const RECT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetScissorRect(RECT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetSoftwareVertexProcessing(BOOL) override { return E_NOTIMPL; }
    BOOL STDMETHODCALLTYPE GetSoftwareVertexProcessing() override { return FALSE; }
    HRESULT STDMETHODCALLTYPE SetNPatchMode(float) override { return E_NOTIMPL; }
    float STDMETHODCALLTYPE GetNPatchMode() override { return 0.f; }
    HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE, UINT, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT base, UINT min_v,
                                                   UINT verts, UINT start_i, UINT tris) override {
        CHECK(type == D3DPT_TRIANGLELIST && !base && !min_v && !start_i);
        ++draws;
        last_vertices = verts;
        last_triangles = tris;
        observed_x.push_back(c1[0]);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE, UINT, const void*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE, UINT, UINT, UINT, const void*, D3DFORMAT, const void*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE ProcessVertices(UINT, UINT, UINT, IDirect3DVertexBuffer9*, IDirect3DVertexDeclaration9*, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateVertexDeclaration(const D3DVERTEXELEMENT9*, IDirect3DVertexDeclaration9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetVertexDeclaration(IDirect3DVertexDeclaration9* p) override {
        last_decl = p;
        return p ? S_OK : D3DERR_INVALIDCALL;
    }
    HRESULT STDMETHODCALLTYPE GetVertexDeclaration(IDirect3DVertexDeclaration9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetFVF(DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetFVF(DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD*, IDirect3DVertexShader9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetVertexShader(IDirect3DVertexShader9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetVertexShader(IDirect3DVertexShader9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantF(UINT first, const float* data, UINT count) override {
        if (!data || !count) return D3DERR_INVALIDCALL;
        if (first <= 1 && first + count > 1)
            std::memcpy(c1, data + 4u * (1u - first), sizeof(c1));
        if (first <= 73 && first + count > 73)
            std::memcpy(c73, data + 4u * (73u - first), sizeof(c73));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantF(UINT, float*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantI(UINT, const int*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantI(UINT, int*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetVertexShaderConstantB(UINT, const BOOL*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetVertexShaderConstantB(UINT, BOOL*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetStreamSource(UINT slot, IDirect3DVertexBuffer9* p, UINT offset, UINT stride) override {
        CHECK(!slot && !offset);
        last_stream = p;
        last_stride = stride;
        return p ? S_OK : D3DERR_INVALIDCALL;
    }
    HRESULT STDMETHODCALLTYPE GetStreamSource(UINT, IDirect3DVertexBuffer9**, UINT*, UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetStreamSourceFreq(UINT, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetStreamSourceFreq(UINT, UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetIndices(IDirect3DIndexBuffer9* p) override {
        last_indices = p;
        return p ? S_OK : D3DERR_INVALIDCALL;
    }
    HRESULT STDMETHODCALLTYPE GetIndices(IDirect3DIndexBuffer9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD*, IDirect3DPixelShader9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPixelShader(IDirect3DPixelShader9*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPixelShader(IDirect3DPixelShader9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantF(UINT, const float*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantF(UINT, float*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantI(UINT, const int*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantI(UINT, int*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPixelShaderConstantB(UINT, const BOOL*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPixelShaderConstantB(UINT, BOOL*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT, const float*, const D3DRECTPATCH_INFO*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT, const float*, const D3DTRIPATCH_INFO*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DeletePatch(UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateQuery(D3DQUERYTYPE, IDirect3DQuery9**) override { return E_NOTIMPL; }
};

struct Fixture {
    Mock_Device device;
    Mock_Buffer<IDirect3DIndexBuffer9, D3DINDEXBUFFER_DESC, D3DRTYPE_INDEXBUFFER> ib{
        &device, D3DFMT_INDEX16, 3 * sizeof(WORD)};
    Mock_Buffer<IDirect3DVertexBuffer9, D3DVERTEXBUFFER_DESC, D3DRTYPE_VERTEXBUFFER> vb{
        &device, D3DFMT_VERTEXDATA, 3 * 20};
    Mock_Declaration decl{&device};

    Mesh Make_Mesh() noexcept {
        Mesh m{};
        m.indices = &ib;
        m.stream = &vb;
        m.declaration = &decl;
        m.change_indices = true;
        m.change_stream = true;
        m.stride = 20;
        m.base = {3, 1};
        m.levels = 0; // Matches Check_Isolation's value-initialized Mesh!
        m.low = 2;
        m.high_first = 73;
        m.high_count = 1;
        return m;
    }

    Isolated_Mesh_Draw Make_Draw(float base_alpha = .25f) noexcept {
        Isolated_Mesh_Draw d{};
        d.mesh = Make_Mesh();
        d.pose = engine::graphics::rigid::Pose{
            1,
            {{1, 0, 0, -.5f, 0, 1, 0, 0, 0, 0, 1, 0}},
            {{1, 0, 0, 1.5f, 0, 1, 0, 0, 0, 0, 1, 0}}
        };
        d.base_alpha = base_alpha;
        d.translation_slot = 1;
        d.constants[8] = 1.f;
        d.constants[9] = 1.f;
        d.constants[10] = 1.f;
        d.constants[11] = 1.f;
        return d;
    }

    std::unique_ptr<Tape> Make_Tape(unsigned long long serial, unsigned long long gen = 3, unsigned frame = 7) {
        auto t = std::make_unique<Tape>();
        CHECK(t->Init(8192));
        t->device = &device;
        t->serial = serial;
        t->generation = gen;
        t->frame = frame;
        t->controls = _mm_getcsr();
        CHECK(t->Push("BeginScene", [](IDirect3DDevice9* d) noexcept { return d->BeginScene(); }));
        return t;
    }

    void Close_And_Execute(Tape& t) {
        CHECK(t.Push("EndScene", [](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));
        t.Execute();
        CHECK(!t.result.errors && t.result.samples == 1);
    }

    void Record_Valid_Source(std::unique_ptr<Tape>& src, Isolated_Sample_Token& token,
                             Tape::Slice& slice, float base_alpha = .25f) {
        src = Make_Tape(1);
        Isolated_World_Recorder rec;
        CHECK(rec.Begin(*src, base_alpha) == Eligibility::Ok);
        CHECK(rec.Record(*src, Make_Draw(base_alpha)) == Eligibility::Ok);
        CHECK(rec.Close(*src, token) == Eligibility::Ok);
        Close_And_Execute(*src);
        slice = src->Freeze(false);
        CHECK(slice.first && slice.first == slice.last && slice.draws == 1 && slice.original == base_alpha);
    }

    void Check_Refs(ULONG expected) const noexcept {
        CHECK(ib.refs == expected && vb.refs == expected && decl.refs == expected);
        CHECK(device.refs == 1);
    }
};

void Test_Happy_Path_And_Sealed_Worker_Playback() {
    Fixture f;
    f.Check_Refs(1);

    // Allocate src on a page boundary so we can VirtualProtect its producer
    // header during worker playback to prove zero live pointer reads of src.
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    const std::size_t page = info.dwPageSize;
    auto probe = std::make_unique<Tape>();
    const auto result_offset = reinterpret_cast<std::uintptr_t>(&probe->result) -
                               reinterpret_cast<std::uintptr_t>(probe.get());
    const std::size_t pad = (page - result_offset % page) % page;
    const std::size_t length = sizeof(Tape) + pad;
    auto* raw_src = static_cast<std::byte*>(VirtualAlloc(nullptr, length, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    CHECK(raw_src != nullptr);
    auto* src = ::new(raw_src + pad) Tape{};
    CHECK(src->Init(8192));
    src->device = &f.device;
    src->serial = 10;
    src->generation = 5;
    src->frame = 42;
    src->controls = _mm_getcsr();
    CHECK(src->Push("BeginScene", [](IDirect3DDevice9* d) noexcept { return d->BeginScene(); }));

    Isolated_World_Recorder rec;
    Isolated_Sample_Token token;
    CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
    {
        // Local draw + ComPtrs go out of scope right after Record; Tape arena
        // alone must pin the COM resources until Clear().
        auto draw = f.Make_Draw(.25f);
        CHECK(rec.Record(*src, std::move(draw)) == Eligibility::Ok);
    }
    f.Check_Refs(2);
    CHECK(rec.Close(*src, token) == Eligibility::Ok);
    CHECK(token.Sealed() && token.Kind() == Command_Kind::Isolated_Mesh_Draw &&
          token.Geometry_Pinned() && token.Lease_Alive());

    CHECK(src->Push("EndScene", [](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));
    Consumer worker;
    CHECK(worker.Start());
    worker.Submit(src->Commands());
    worker.Join_Frame();
    CHECK(!src->result.errors && src->result.samples == 1 && src->result.thread != GetCurrentThreadId());
    CHECK(f.device.draws == 1 && f.device.observed_x.size() == 1 && f.device.observed_x[0] == 0.f);
    CHECK(f.device.c73[0] == 1.f && f.device.c73[3] == 1.f);

    const auto slice = src->Freeze(false);
    auto dst = f.Make_Tape(11, 5, 42);
    dst->source = src;
    Isolated_Sample_Plan plan;
    CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) == Eligibility::Ok);

    auto unowned=f.Make_Tape(11,5,42);
    CHECK(Validate_Playback(plan,unowned->Commands(),&f.device)==Eligibility::Destination_Invalid);
    unsigned callback_count = 0;
    Eligibility playback_status = Eligibility::Unregistered_Command;
    CHECK(dst->Push("SampleScene", [plan, &callback_count, &playback_status](Tape::Playback& out, IDirect3DDevice9* d) noexcept {
        return Invoke_Isolated_Sample(
            plan, out, d,
            [&callback_count](Tape::Playback& pb, IDirect3DDevice9*, const Tape::Slice& s, float a) noexcept {
                ++callback_count;
                return pb.Resample(s, a);
            },
            &playback_status);
    }));
    CHECK(dst->Push("EndScene", [](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));

    // Seal the ENTIRE source Tape object inaccessible during worker execution.
    // The command arena remains readable; neither plan nor playback may touch src.
    DWORD prior = 0, ignored = 0;
    CHECK(VirtualProtect(raw_src, length, PAGE_NOACCESS, &prior) != 0);
    worker.Submit(dst->Commands());
    worker.Join_Frame();
    CHECK(VirtualProtect(raw_src, length, prior, &ignored) != 0);

    CHECK(playback_status == Eligibility::Ok && callback_count == 1);
    CHECK(!dst->result.errors && dst->result.samples == 1 && dst->result.thread == src->result.thread);
    CHECK(f.device.draws == 2 && f.device.observed_x.size() == 2 && f.device.observed_x[1] == 1.f);
    CHECK(f.device.last_indices == &f.ib && f.device.last_stream == &f.vb &&
          f.device.last_decl == &f.decl && f.device.last_stride == 20 &&
          f.device.last_vertices == 3 && f.device.last_triangles == 1);
    f.Check_Refs(2);

    worker.Stop();
    dst->Clear();
    src->Clear();
    CHECK(!token.Lease_Alive());
    f.Check_Refs(1);
    src->~Tape();
    CHECK(VirtualFree(raw_src, 0, MEM_RELEASE) != 0);
}

void Test_Label_Spoofing_And_Unregistered_Commands() {
    Fixture f;

    // 1. Raw "DrawMesh" lambda pushed directly into Start_World..Close_World
    //    without compile-time registration: must NEVER be accepted.
    {
        auto src = f.Make_Tape(1);
        src->Start_World(.25f);
        CHECK(src->Push("DrawMesh", [](IDirect3DDevice9*) noexcept { return S_OK; }));
        src->Close_World();
        f.Close_And_Execute(*src);
        const auto slice = src->Freeze(false);

        auto dst = f.Make_Tape(2);
        dst->source = src.get();
        Isolated_Sample_Token empty_token;
        Isolated_Sample_Plan plan;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, empty_token, .75f, plan) ==
              Eligibility::Unregistered_Command);

        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &f.device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        CHECK(status == Eligibility::Unregistered_Command);
        CHECK(called == 0);
    }

    // 2. Spoofed "DrawMesh" lambda pushed inside recorder Begin..Close.
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(src->Push("DrawMesh", [](IDirect3DDevice9*) noexcept { return S_OK; }));
        CHECK(rec.Close(*src, token) == Eligibility::Unregistered_Command);
        CHECK(!token.Sealed());
    }

    // 3. Cross-tape replay attack: valid token from src1 paired with spoofed
    //    "DrawMesh" lambda slice from src2.
    {
        std::unique_ptr<Tape> src1;
        Isolated_Sample_Token token1;
        Tape::Slice slice1;
        f.Record_Valid_Source(src1, token1, slice1);

        auto src2 = f.Make_Tape(1);
        src2->Start_World(.25f);
        CHECK(src2->Push("DrawMesh", [](IDirect3DDevice9*) noexcept { return S_OK; }));
        src2->Close_World();
        f.Close_And_Execute(*src2);
        const auto slice2 = src2->Freeze(false);

        auto dst = f.Make_Tape(2);
        dst->source = src2.get();
        Isolated_Sample_Plan plan;
        CHECK(Prepare_Isolated_Sample(*src2, *dst, slice2, token1, .75f, plan) ==
              Eligibility::Source_Mismatch);

        // Copying a different slice onto a valid plan cannot change its token.
        dst->source=src1.get();
        CHECK(Eligible(Prepare_Isolated_Sample(*src1,*dst,slice1,token1,.75f,plan)));
        plan.slice=slice2;
        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &f.device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        CHECK(status == Eligibility::Chain_Node_Mismatch && called == 0);
    }
}

void Test_Actual_Chain_And_Arbitrary_Command_Rejection() {
    Fixture f;

    // 1. Arbitrary command pushed BEFORE Record inside world scope.
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(src->Push("SetRenderState", [](IDirect3DDevice9*) noexcept { return S_OK; }));
        CHECK(rec.Record(*src, f.Make_Draw(.25f)) == Eligibility::Chain_Not_Empty);
        CHECK(rec.Close(*src, token) == Eligibility::Chain_Not_Empty);
        CHECK(!token.Sealed());
    }

    // 2. Arbitrary command pushed AFTER Record inside world scope.
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(rec.Record(*src, f.Make_Draw(.25f)) == Eligibility::Ok);
        CHECK(src->Push("SetRenderTarget", [](IDirect3DDevice9*) noexcept { return S_OK; }));
        CHECK(rec.Close(*src, token) == Eligibility::Chain_Extra_Commands);
        CHECK(!token.Sealed());
    }

    // 3. Duplicate Record in the same world scope.
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(rec.Record(*src, f.Make_Draw(.25f)) == Eligibility::Ok);
        CHECK(rec.Record(*src, f.Make_Draw(.25f)) == Eligibility::Duplicate_Record);
        CHECK(rec.Close(*src, token) == Eligibility::Duplicate_Record);
        CHECK(!token.Sealed());
    }

    // 4. Empty world scope.
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(rec.Close(*src, token) == Eligibility::Empty_World_Scope);
        CHECK(!token.Sealed());
    }

    // 5. Phase_Block wrapping the draw replaces the node in optional_storage.
    {
        auto src = f.Make_Tape(1);
        src->tick_geometry = std::make_shared<int>(1);
        src->tick_material = std::make_shared<int>(1);
        const bool prev_indep = independent_registers;
        independent_registers = true;
        capturing = src.get();
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        {
            Tape::Phase phase(src.get(), 1, 0);
            CHECK(rec.Record(*src, f.Make_Draw(.25f)) == Eligibility::Ok);
            CHECK(phase.Close());
        }
        capturing = nullptr;
        independent_registers = prev_indep;
        const auto close_status = rec.Close(*src, token);
        CHECK(!Eligible(close_status) && !token.Sealed());
    }

    // 6. Whole-body slice (Freeze(true)) must be rejected.
    {
        auto src = f.Make_Tape(1);
        src->Start_Body(1);
        Isolated_World_Recorder rec;
        // Start_Body open must already be rejected at Begin!
        CHECK(rec.Begin(*src, .25f) == Eligibility::Scope_Contaminated);
        src->Close_Body();
    }
    {
        std::unique_ptr<Tape> src;
        Isolated_Sample_Token token;
        Tape::Slice slice;
        f.Record_Valid_Source(src, token, slice);

        auto dst = f.Make_Tape(2);
        dst->source = src.get();
        Tape::Slice fake_whole = slice;
        fake_whole.whole = true;
        fake_whole.world_first = slice.first;
        fake_whole.world_last = slice.last;
        Isolated_Sample_Plan plan;
        CHECK(Prepare_Isolated_Sample(*src, *dst, fake_whole, token, .75f, plan) ==
              Eligibility::Scope_Whole_Body);

        // Multi-draw forged slice (first != last or draws != 1) rejected before callback.
        Tape::Slice bad_draws = slice;
        bad_draws.draws = 2;
        CHECK(Prepare_Isolated_Sample(*src, *dst, bad_draws, token, .75f, plan) ==
              Eligibility::Chain_Node_Mismatch);
        CHECK(Eligible(Prepare_Isolated_Sample(*src,*dst,slice,token,.75f,plan)));
        plan.slice=bad_draws;
        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &f.device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        CHECK(status == Eligibility::Chain_Node_Mismatch && called == 0);
    }
}

void Test_Lifetime_Ownership_And_Clear_Reuse() {
    Fixture f;
    std::unique_ptr<Tape> src;
    Isolated_Sample_Token token;
    Tape::Slice slice;
    f.Record_Valid_Source(src, token, slice);

    // 1. Missing dst->source ownership.
    auto dst = f.Make_Tape(2);
    Isolated_Sample_Plan plan;
    CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
          Eligibility::Destination_Missing_Owner);

    // 2. Self-sampling rejected.
    CHECK(Prepare_Isolated_Sample(*src, *src, slice, token, .75f, plan) ==
          Eligibility::Destination_Self);

    // 3. Valid prepare, then src->Clear() BEFORE playback (dangling slice +
    //    even re-populating src at the exact same arena address!).
    dst->source = src.get();
    CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) == Eligibility::Ok);

    src->Clear();
    CHECK(!token.Lease_Alive());
    // Re-populate src with an arbitrary command at the exact same arena offset
    // and serial to prove pointer-reuse cannot fool the weak_ptr lifetime lease.
    src->device = &f.device;
    src->serial = 1;
    src->generation = 3;
    src->frame = 7;
    src->controls = _mm_getcsr();
    CHECK(src->Push("BeginScene", [](IDirect3DDevice9* d) noexcept { return d->BeginScene(); }));
    src->Start_World(.25f);
    CHECK(src->Push("DrawMesh", [](IDirect3DDevice9*) noexcept { return S_OK; }));
    src->Close_World();

    unsigned called = 0;
    Eligibility status = Eligibility::Ok;
    auto pb = dst->Commands();
    CHECK(Invoke_Isolated_Sample(
              plan, pb, &f.device,
              [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                  ++called;
                  return S_OK;
              },
              &status) == D3DERR_INVALIDCALL);
    CHECK(status == Eligibility::Source_Lifetime_Expired && called == 0);
}

void Test_Device_Generation_Frame_Serial_Controls_And_Destination() {
    Fixture f;
    Mock_Device other_device;
    std::unique_ptr<Tape> src;
    Isolated_Sample_Token token;
    Tape::Slice slice;
    f.Record_Valid_Source(src, token, slice);

    auto make_dst = [&]() {
        auto d = f.Make_Tape(2);
        d->source = src.get();
        return d;
    };

    Isolated_Sample_Plan plan;

    // Device mismatch on destination & playback.
    {
        auto dst = make_dst();
        dst->device = &other_device;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Device_Mismatch);
    }
    {
        auto dst = make_dst();
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) == Eligibility::Ok);
        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &other_device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        CHECK(status == Eligibility::Device_Mismatch && called == 0);
    }

    // Generation mismatch.
    {
        auto dst = make_dst();
        dst->generation = 4;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Generation_Mismatch);
    }

    // Frame mismatch.
    {
        auto dst = make_dst();
        dst->frame = 8;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Frame_Mismatch);
    }

    // Serial non-adjacent (same serial, skipped serial).
    {
        auto dst = make_dst();
        dst->serial = 1;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Serial_Not_Adjacent);
        dst->serial = 3;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Serial_Not_Adjacent);
    }

    // FP controls mismatch (rounding mode bit).
    {
        auto dst = make_dst();
        dst->controls = slice.controls ^ _MM_ROUND_DOWN;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Fp_Controls_Mismatch);
    }

    // Destination state invalidations (closed EndScene, faulted, view_source, offer).
    {
        auto dst = make_dst();
        CHECK(dst->Push("EndScene", [](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Destination_Invalid);
    }
    {
        auto dst = make_dst();
        dst->result.errors = 1;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Destination_Invalid);
    }
    {
        auto dst = make_dst();
        dst->view_source = src.get();
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Destination_Invalid);
    }
    {
        auto dst = make_dst();
        dst->Start_World(.5f);
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Destination_Invalid);
        dst->Close_World();
    }

    // Source scope mutations after recording: resource_revision, display_updates, sky, nested.
    {
        auto dst = make_dst();
        ++resource_revision;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Resource_Revision_Changed);
        --resource_revision;

        int dummy_tex = 1;
        display_updates.Begin(&dummy_tex);
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Display_Updates_Open);
        display_updates.End(&dummy_tex, S_OK);

        src->sky_collecting = true;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) ==
              Eligibility::Scope_Contaminated);
        src->sky_collecting = false;

        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) == Eligibility::Ok);
        // Simulate nested Resample active on playback thread.
        Tape::Result outer_result{};
        sample_result = &outer_result;
        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &f.device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        sample_result = nullptr;
        CHECK(status == Eligibility::Nested_Sample && called == 0);
    }
}

void Test_Geometry_Device_And_Buffer_Descriptions() {
    Mock_Device foreign;
    auto reject = [&](auto mutate) {
        Fixture f;
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        const auto used = src->used;
        {
            auto draw = f.Make_Draw();
            mutate(f, draw.mesh);
            CHECK(rec.Record(*src, std::move(draw)) == Eligibility::Geometry_Not_Pinned);
        }
        CHECK(rec.Close(*src, token) == Eligibility::Geometry_Not_Pinned);
        CHECK(!token.Sealed() && !src->world.count && src->used == used);
        f.Check_Refs(1);
        CHECK(foreign.refs == 1);
    };

    reject([&](Fixture& f, Mesh&) { f.ib.owner = &foreign; });
    reject([&](Fixture& f, Mesh&) { f.vb.owner = &foreign; });
    reject([&](Fixture& f, Mesh&) { f.decl.owner = &foreign; });
    reject([](Fixture& f, Mesh&) { f.decl.owner = nullptr; });
    reject([](Fixture& f, Mesh&) { f.ib.readable = false; });
    reject([](Fixture& f, Mesh&) { f.vb.readable = false; });
    reject([](Fixture& f, Mesh&) { f.ib.desc.Usage |= D3DUSAGE_DYNAMIC; });
    reject([](Fixture& f, Mesh&) { f.vb.desc.Usage |= D3DUSAGE_DYNAMIC; });
    reject([](Fixture& f, Mesh&) { --f.ib.desc.Size; });
    reject([](Fixture& f, Mesh&) { --f.vb.desc.Size; });
    reject([](Fixture& f, Mesh&) { f.ib.desc.Format = D3DFMT_UNKNOWN; });
    reject([](Fixture& f, Mesh&) {
        f.ib.desc.Format = D3DFMT_INDEX32;
        f.ib.desc.Size = 3 * sizeof(DWORD) - 1;
    });
    // Both byte requirements would wrap below the buffer size in 32 bits.
    reject([](Fixture&, Mesh& mesh) { mesh.base.vertices = 0x40000000; });
    reject([](Fixture&, Mesh& mesh) { mesh.base.triangles = 0x2aaaaaab; });

    // A full three-index 32-bit buffer is also valid at the exact boundary.
    Fixture f;
    f.ib.desc.Format = D3DFMT_INDEX32;
    f.ib.desc.Size = 3 * sizeof(DWORD);
    std::unique_ptr<Tape> src;
    Isolated_Sample_Token token;
    Tape::Slice slice;
    f.Record_Valid_Source(src, token, slice);
    f.Check_Refs(2);
    src->Clear();
    f.Check_Refs(1);
}

void Test_Alpha_Geometry_Pinning_And_Payload_Validation() {
    Fixture f;
    const float qnan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();

    // 1. Source alpha validation at Begin / Record.
    for (float bad : {-0.1f, 1.f, 1.5f, qnan, inf}) {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        CHECK(rec.Begin(*src, bad) == Eligibility::Invalid_Alpha);
    }
    {
        auto src = f.Make_Tape(1);
        Isolated_World_Recorder rec;
        Isolated_Sample_Token token;
        CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
        CHECK(rec.Record(*src, f.Make_Draw(.50f)) == Eligibility::Alpha_Mismatch);
        CHECK(rec.Close(*src, token) == Eligibility::Alpha_Mismatch);
        CHECK(!token.Sealed());
    }

    // 2. Requested sample alpha validation (Prepare + Playback).
    {
        std::unique_ptr<Tape> src;
        Isolated_Sample_Token token;
        Tape::Slice slice;
        f.Record_Valid_Source(src, token, slice, .25f);
        auto dst = f.Make_Tape(2);
        dst->source = src.get();

        for (float bad : {-1.f, 0.f, .24f, .25f, 1.f, 1.25f, qnan, inf}) {
            Isolated_Sample_Plan plan;
            CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, bad, plan) ==
                  Eligibility::Invalid_Alpha);
        }

        // Tampered plan.alpha after Prepare rejected before playback callback.
        Isolated_Sample_Plan plan;
        CHECK(Prepare_Isolated_Sample(*src, *dst, slice, token, .75f, plan) == Eligibility::Ok);
        plan.alpha = 1.f;
        unsigned called = 0;
        Eligibility status = Eligibility::Ok;
        auto pb = dst->Commands();
        CHECK(Invoke_Isolated_Sample(
                  plan, pb, &f.device,
                  [&called](Tape::Playback&, IDirect3DDevice9*, const Tape::Slice&, float) noexcept {
                      ++called;
                      return S_OK;
                  },
                  &status) == D3DERR_INVALIDCALL);
        CHECK(status == Eligibility::Invalid_Alpha && called == 0);
    }

    // 3. Geometry pinning & raw pointer rejections.
    {
        auto check_draw_rejected = [&](auto mutate, Eligibility expected) {
            auto src = f.Make_Tape(1);
            Isolated_World_Recorder rec;
            Isolated_Sample_Token token;
            CHECK(rec.Begin(*src, .25f) == Eligibility::Ok);
            auto d = f.Make_Draw(.25f);
            mutate(d);
            CHECK(rec.Record(*src, std::move(d)) == expected);
            CHECK(rec.Close(*src, token) == expected);
            CHECK(!token.Sealed());
        };

        engine::graphics::mesh_inputs::Pins external_pins{};
        const Mesh::Level external_lod[] = {{3, 1}};
        const float external_consts[12]{};

        check_draw_rejected([&](Isolated_Mesh_Draw& d) { d.mesh.shared = &external_pins; },
                            Eligibility::Unsafe_Raw_Pointer);
        check_draw_rejected([&](Isolated_Mesh_Draw& d) { d.mesh.table = external_lod; d.mesh.count = 1; },
                            Eligibility::Unsafe_Raw_Pointer);
        check_draw_rejected([&](Isolated_Mesh_Draw& d) { d.mesh.constants = external_consts; },
                            Eligibility::Unsafe_Raw_Pointer);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.indices.Reset(); },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.stream.Reset(); },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.declaration.Reset(); },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.change_indices = false; },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.change_stream = false; },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.sky = true; },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.paid = true; },
                            Eligibility::Geometry_Not_Pinned);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.stride = 0; },
                            Eligibility::Invalid_Geometry);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.base = {3, 0}; },
                            Eligibility::Invalid_Geometry);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.levels = -1; },
                            Eligibility::Invalid_Geometry);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.levels = 4; d.mesh.selected = 0; },
                            Eligibility::Invalid_Geometry);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.pose.current = d.pose.previous; },
                            Eligibility::Invalid_Pose);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.pose.current.row[3] = 100.f; },
                            Eligibility::Invalid_Pose);
        check_draw_rejected([](Isolated_Mesh_Draw& d) {
            d.pose.current=d.pose.previous;
            auto& r=d.pose.current.row;
            r[0]=r[5]=.96f;
            r[1]=-.28f;
            r[4]=.28f;
            engine::graphics::rigid::Matrix probe{};
            CHECK(d.pose.Interpolate(.25f,probe));
        }, Eligibility::Invalid_Pose);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.pose.facing = 1; },
                            Eligibility::Invalid_Pose);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.pose.laser = 1; },
                            Eligibility::Invalid_Pose);
        check_draw_rejected([qnan](Isolated_Mesh_Draw& d) { d.constants[8] = qnan; },
                            Eligibility::Invalid_Payload);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.translation_slot = 3; },
                            Eligibility::Invalid_Payload);
        check_draw_rejected([](Isolated_Mesh_Draw& d) { d.mesh.high_first = 1; },
                            Eligibility::Invalid_Payload);
    }
}

} // namespace

int main() {
    Test_Happy_Path_And_Sealed_Worker_Playback();
    Test_Label_Spoofing_And_Unregistered_Commands();
    Test_Actual_Chain_And_Arbitrary_Command_Rejection();
    Test_Lifetime_Ownership_And_Clear_Reuse();
    Test_Device_Generation_Frame_Serial_Controls_And_Destination();
    Test_Geometry_Device_And_Buffer_Descriptions();
    Test_Alpha_Geometry_Pinning_And_Payload_Validation();
    std::puts("PASS isolated mesh sample eligibility: compile-time registration, lifetime lease, chain proof, adjacency, alpha and geometry pinning");
    return 0;
}
