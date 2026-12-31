// Standalone MSVC x64 /std:c++20 /O2 /EHsc /MT /DNOMINMAX /Isrc.
// Link src/game/render/dynamic_buffers.cpp. Only the native output buffer,
// statistics and unused engine services are simulated.
#include "game/render/dynamic_buffers.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/overlay_snapshot.hpp"
#include "game/render/frame_handoff.hpp"
#include "game/render/frame_upload.hpp"
#include "game/render/sky_fetch.hpp"
#include "game/render/quad_snapshot.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/device.hpp"
#include "game/render/diagnostic_names.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cassert>
#include <thread>
#include <vector>
#ifdef NDEBUG
#error Enable assertions
#endif

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }
namespace foundation {
void* Allocate(std::size_t) { std::abort(); }
void Deallocate_Sized(void*,std::uint64_t) noexcept { std::abort(); }
}
namespace engine::graphics {
IDirect3DDevice9* Device() noexcept { std::abort(); }
const char* Diagnostic_Name(std::int32_t) noexcept { std::abort(); }
Render_Statistics& Statistics() noexcept { static Render_Statistics state{}; return state; }
namespace frames {
static HRESULT fault=S_OK;
HRESULT Check_Submission(HRESULT status) noexcept { fault=status; return status; }
static bool capacity=false;
static unsigned flushed=0,continued=0;
void Synchronize(const char* reason) noexcept {
    assert(capacity && capturing && !std::strcmp(reason,"capacity"));
    auto* prefix=std::exchange(capturing,nullptr);
    assert(prefix->count==1);
    prefix->Execute();
}
IDirect3DDevice9* Native_Device() noexcept {
    assert(capacity && !capturing && flushed==1 && !continued++);
    // Upload_Command locks the pinned buffer directly. No device method
    // may be needed to finish this interrupted mapping.
    return reinterpret_cast<IDirect3DDevice9*>(&continued);
}
}
}

namespace {
using namespace engine::graphics;
constexpr unsigned quads=768, vertices=4*quads, bytes=quads*sizeof(effects::Quad);
template<class Interface,class Description,D3DRESOURCETYPE Type>
struct Mock_Buffer final : Interface {
    const DWORD owner=GetCurrentThreadId();
    ULONG refs=1;
    unsigned locks=0,unlocks=0;
    UINT expected_offset=0,expected_length=bytes;
    DWORD expected_flags=D3DLOCK_DISCARD;
    bool direct=false,null_map=false;
    HRESULT lock_status=S_OK,unlock_status=S_OK;
    std::vector<std::byte> pixels=std::vector<std::byte>(bytes);
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**) override { return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { assert(owner==GetCurrentThreadId());return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { assert(owner==GetCurrentThreadId());return --refs; }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID,const void*,DWORD,DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID,void*,DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) override { return E_NOTIMPL; }
    DWORD STDMETHODCALLTYPE SetPriority(DWORD) override { return 0; }
    DWORD STDMETHODCALLTYPE GetPriority() override { return 0; }
    void STDMETHODCALLTYPE PreLoad() override {}
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return Type; }
    HRESULT STDMETHODCALLTYPE GetDesc(Description*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Lock(UINT offset,UINT length,void** out,DWORD flags) override {
        assert((GetCurrentThreadId()==owner)==(frames::capacity || direct));
        assert(!frames::capacity || (frames::continued==1 && frames::flushed==1));
        assert(offset==expected_offset && length==expected_length && flags==expected_flags);
        assert(offset+length<=pixels.size());
        assert(!locks++ && refs==(direct ? 1u : 2u));
        if (FAILED(lock_status)) return lock_status;
        *out=null_map ? nullptr : pixels.data()+offset;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Unlock() override { assert(locks && !unlocks++);return unlock_status; }
};

using Buffer=Mock_Buffer<IDirect3DVertexBuffer9,D3DVERTEXBUFFER_DESC,D3DRTYPE_VERTEXBUFFER>;
using Index_Buffer=Mock_Buffer<IDirect3DIndexBuffer9,D3DINDEXBUFFER_DESC,D3DRTYPE_INDEXBUFFER>;

enum class Partial { Vertex, Index, EmptyIndex, Success };
void Check_Partial(Partial kind) {
    Buffer v;
    Index_Buffer i;
    v.direct=i.direct=true;
    v.expected_length=96;
    i.expected_length=12;
    i.expected_flags=D3DLOCK_NOOVERWRITE;
    i.expected_offset=16;
    Dynamic_Vertex_Buffer vb{};
    Dynamic_Index_Buffer ib{};
    vb.Capacity=ib.Capacity=65535;
    vb.Buffer=&v;
    ib.Buffer=&i;
    vb.Discard=1;
    ib.Position=8;
    if (kind==Partial::Vertex) v.lock_status=D3DERR_DEVICELOST;
    if (kind==Partial::Index) i.lock_status=D3DERR_DEVICELOST;
    if (kind==Partial::EmptyIndex) i.null_map=true;
    frames::fault=S_OK;
    assert(!frames::capturing && !frames::Has_Open_Uploads());
    void* vp=&vb;
    void* ip=&ib;
    if (kind==Partial::Success) {
        assert(overlay::Map_Stream(vb,ib,4,6,vp,ip));
        assert(vp==v.pixels.data() && ip==i.pixels.data()+16 && vb.Pending==4 && ib.Pending==6);
        assert(Unlock_Dynamic_Vertex_Buffer(&vb)==S_OK && Unlock_Dynamic_Index_Buffer(&ib)==S_OK);
        assert(v.locks==1 && v.unlocks==1 && i.locks==1 && i.unlocks==1);
    } else {
        assert(!overlay::Map_Stream(vb,ib,4,6,vp,ip));
        assert(!vp && !ip && !vb.Pending && !ib.Pending && vb.Discard);
        assert(v.locks==1 && v.unlocks==unsigned(kind!=Partial::Vertex));
        assert(i.locks==unsigned(kind!=Partial::Vertex) && i.unlocks==unsigned(kind==Partial::EmptyIndex));
        assert(frames::fault==(kind==Partial::EmptyIndex ? D3DERR_INVALIDCALL : D3DERR_DEVICELOST));
    }
    assert(!frames::Has_Open_Uploads());
}

void Check_Chunks() {
    overlay::Chunk fans;
    for (unsigned i=0;i<2730;++i) assert(fans.Append(0));
    assert(!fans.Append(0) && fans.vertices==27300 && fans.indices==65520);
    assert(fans.Append(100) && fans.Append(100) && !fans.Append(99));
    assert(fans.vertices==27308 && fans.indices==65532);
    overlay::Chunk quads;
    for (unsigned i=0;i<10922;++i) assert(quads.Append(100));
    assert(!quads.Append(100) && quads.vertices==43688 && quads.indices==65532);
    overlay::Chunk mixed;
    assert(mixed.Append(0) && mixed.Append(99) && mixed.Append(100) && !mixed.Append(101));
    assert(mixed.vertices==17 && mixed.indices==33);
}
void Check_Fan() {
    overlay::Tile tiles[]={
        {1,2,7,8,4,0,0,1,1,1,0,255,1,2,3,1,1,0,25},
        {0,0,0,2,2,0,0,1,1,1,~0u,255,1,2,3,0,0,1},
        {1,2,7,8,4,0,0,1,1,1,0,255,1,2,3,1,1,0,95}
    };
    Buffer v;
    Index_Buffer i;
    v.expected_length=(8+4+3)*24;
    i.expected_length=(18+6+3)*2;
    i.expected_offset=12;
    i.expected_flags=D3DLOCK_NOOVERWRITE;
    Dynamic_Vertex_Buffer vb{};
    Dynamic_Index_Buffer ib{};
    vb.Capacity=ib.Capacity=65535;
    vb.Buffer=&v;
    ib.Buffer=&i;
    vb.Discard=1;
    ib.Position=6;
    auto tape=std::make_unique<frames::Tape>();
    assert(tape->Init(4096));
    tape->controls=_mm_getcsr();
    frames::capturing=tape.get();
    tiles[0].percent=101;
    assert(!overlay::Publish_Stream(vb,ib,tiles,3) && tape->result.overlay.unsafe==1);
    tiles[0].percent=25;
    assert(overlay::Publish_Stream(vb,ib,tiles,3));
    frames::capturing=nullptr;
    assert(vb.Position==15 && ib.Position==33 && !vb.Pending && !ib.Pending);
    tiles[0].percent=100;
    std::thread worker([&]{tape->Execute();});
    worker.join();
    assert(!tape->result.errors && tape->result.overlay.groups==2 && tape->result.overlay.submitted==1 && tape->result.overlay.fans==2);
    constexpr std::uint16_t indices[]={0,1,2,0,2,3,0,3,4,0,4,5,0,5,6,0,6,7,8,9,10,9,10,11,0,1,2};
    assert(!std::memcmp(i.pixels.data()+12,indices,sizeof indices));
    effects::Vertex out[15];
    std::memcpy(out,v.pixels.data(),sizeof out);
    for (const auto& p:out) assert(p.color==0xff010203 && p.position[2]==0);
    assert(out[0].position[0]==1 && out[0].position[1]==2 && out[0].u==.5f && out[0].v==.5f);
    assert(out[1].position[0]==5 && out[1].position[1]==2 && out[1].u==1 && out[1].v==.5f);
    assert(out[7].position[0]==1 && out[7].position[1]==4 && out[8].position[0]==-1);
    assert(out[13].position[0]==-3.f+4.f*.6f && out[13].u==.3f && out[13].v==0);
    assert(out[14].position[0]==1 && out[14].position[1]==4);
    tape->Clear();
    assert(v.refs==1 && i.refs==1);
}

enum class Stream { Discard, Append, First, Gap, PendingVB, PendingIB, LimitVB, LimitIB,
                    Capacity, LockVB, LockIB, UnlockIB, NullLost };
void Check_Stream(Stream kind) {
    // Two groups of two and one. Exercise negative pixel snapping, alpha
    // clamp, RGB modulation and the unmodified 0xffffffff sentinel.
    overlay::Tile tiles[]={
        {-.125f,.75f,-0.f,4,2,.25f,.5f,.75f,1,.5f,127,200,0x12,0x34,0x56,1,0,0},
        {3,2,.25f,2,1,0,.125f,.5f,.25f,1.5f,128,64,255,127,2,0,1,1},
        {0,-1,1,4,4,1,1,0,0,1,~0u,0x34,0x56,0x78,0x9a,0,1,0}
    };
    constexpr effects::Vertex expected[]={
        {{-1.5f,.5f,0},0x7f123456,.25f,.5f}, {{.5f,.5f,0},0x7f123456,.75f,.5f},
        {{-1.5f,-.5f,0},0x7f123456,.25f,1}, {{.5f,-.5f,0},0x7f123456,.75f,1},
        {{1.5f,2.75f,.25f},0x40803f01,0,.125f}, {{4.5f,2.75f,.25f},0x40803f01,.5f,.125f},
        {{1.5f,1.25f,.25f},0x40803f01,0,.25f}, {{4.5f,1.25f,.25f},0x40803f01,.5f,.25f},
        {{-2,1,1},0x3456789a,1,1}, {{2,1,1},0x3456789a,0,1},
        {{-2,-3,1},0x3456789a,1,0}, {{2,-3,1},0x3456789a,0,0}
    };
    constexpr std::uint16_t indices[]={0,1,2,1,2,3,4,5,6,5,6,7,0,1,2,1,2,3};
    Buffer vertices_out;
    Index_Buffer indices_out;
    Dynamic_Vertex_Buffer vb{};
    Dynamic_Index_Buffer ib{};
    vb.Buffer=&vertices_out;
    vb.Format=0x142;
    ib.Buffer=&indices_out;
    vb.Capacity=ib.Capacity=65535;
    vb.Position=kind==Stream::LimitVB ? 65535-12 : 8;
    ib.Position=kind==Stream::LimitIB ? 65535-18 : 24;
    if (kind==Stream::First) tiles[0].local=1;
    if (kind==Stream::Gap) tiles[1].local=2;
    if (kind==Stream::PendingVB) vb.Pending=4;
    if (kind==Stream::PendingIB) ib.Pending=6;
    if (kind==Stream::LockVB) vertices_out.lock_status=D3DERR_DEVICELOST;
    if (kind==Stream::LockIB) indices_out.lock_status=D3DERR_DEVICELOST;
    if (kind==Stream::UnlockIB || kind==Stream::NullLost) indices_out.unlock_status=D3DERR_DEVICELOST;
    if (kind==Stream::NullLost) indices_out.null_map=true;
    vertices_out.expected_length=sizeof expected;
    indices_out.expected_length=sizeof indices;
    const bool discard=kind==Stream::Discard;
    if (discard) vb.Discard=ib.Discard=1;
    else {
        vertices_out.expected_offset=vb.Position*24;
        indices_out.expected_offset=ib.Position*2;
        vertices_out.expected_flags=indices_out.expected_flags=D3DLOCK_NOOVERWRITE;
    }
    const auto prior_vb=vb;
    const auto prior_ib=ib;
    auto tape=std::make_unique<frames::Tape>();
    assert(tape->Init(4096));
    if (kind==Stream::Capacity) assert(tape->Space(4096-((sizeof tiles+15u)&~15u)));
    const auto used=tape->used;
    tape->controls=_mm_getcsr();
    tape->serial=9;
    tape->generation=4;
    frames::capturing=tape.get();
    const auto accepted=overlay::Publish_Stream(vb,ib,tiles,3);
    assert(frames::capturing==tape.get() && !frames::Has_Open_Uploads());
    frames::capturing=nullptr;
    const auto& receipt=tape->result.overlay;
    assert(receipt.offered==1 && !receipt.submitted && !receipt.quads);
    assert(!vertices_out.locks && !indices_out.locks);
    const bool unsafe=kind==Stream::First || kind==Stream::Gap || kind==Stream::PendingVB || kind==Stream::PendingIB;
    const bool capacity=kind==Stream::LimitVB || kind==Stream::LimitIB || kind==Stream::Capacity;
    assert(!receipt.cold && receipt.unsafe==unsigned(unsafe) && receipt.capacity==unsigned(capacity));
    if (unsafe || capacity) {
        assert(!accepted && !receipt.planned && !receipt.groups && tape->used==used && !tape->count);
        assert(vertices_out.refs==1 && indices_out.refs==1);
        assert(!std::memcmp(&prior_vb,&vb,sizeof vb) && !std::memcmp(&prior_ib,&ib,sizeof ib));
        return;
    }
    assert(accepted && receipt.planned==1 && receipt.groups==2);
    assert(vertices_out.refs==2 && indices_out.refs==2);
    assert(vb.Position==(discard ? 12 : 20) && !vb.Pending && !vb.Discard);
    assert(ib.Position==(discard ? 18 : 42) && !ib.Pending && !ib.Discard);
    vb={};
    ib={};
    std::memset(tiles,0,sizeof tiles);
    auto packet=tape->Commands();
    std::thread consumer([&]{ packet.Execute(); });
    consumer.join();
    assert(tape->result.thread && tape->result.thread!=vertices_out.owner);
    assert(vertices_out.refs==2 && indices_out.refs==2);
    // Every successful lock needs an unlock, even if its partner failed.
    assert(vertices_out.locks==vertices_out.unlocks+unsigned(kind==Stream::LockVB));
    assert(indices_out.locks==indices_out.unlocks+unsigned(kind==Stream::LockIB));
    if (kind==Stream::LockVB || kind==Stream::LockIB || kind==Stream::UnlockIB || kind==Stream::NullLost) {
        assert(kind!=Stream::UnlockIB || indices_out.unlocks==1);
        assert(tape->result.errors==1 && tape->result.lost==D3DERR_DEVICELOST);
        assert(!receipt.submitted && !receipt.quads);
    } else {
        assert(!tape->result.errors && receipt.submitted==1 && receipt.quads==3);
        assert(vertices_out.locks==1 && indices_out.locks==1);
        assert(!std::memcmp(vertices_out.pixels.data()+vertices_out.expected_offset,expected,sizeof expected));
        assert(!std::memcmp(indices_out.pixels.data()+indices_out.expected_offset,indices,sizeof indices));
    }
    tape->Clear();
    assert(vertices_out.refs==1 && indices_out.refs==1);
}

enum class Hud { Discard, Append, Cold, Locked, Mismatch, Boundary, Capacity, Command, Lost };
void Check_Overlay(Hud kind) {
    // Use skewed corners and independently derived ARGB words. The native
    // additive path truncates each channel before scaling by opacity.
    overlay::Input inputs[2]{};
    for (auto& input:inputs) {
        constexpr float xy[]={.125f,.875f,.75f,1.f,.625f,.25f,0.f,.125f};
        constexpr float upper[]={1.f,.5f,.1f,1.f},lower[]={.25f,1.f,.1f,.5f};
        std::memcpy(input.xy,xy,sizeof xy);
        std::memcpy(input.upper,upper,sizeof upper);
        std::memcpy(input.lower,lower,sizeof lower);
        input.left=.25f;
        input.right=.75f;
        input.top=.125f;
        input.bottom=.625f;
    }
    inputs[0].opacity=.5f;
    inputs[1].opacity=.75f;
    inputs[1].additive=1;
    constexpr effects::Vertex expected[]={
        {{.125f,.125f,0},0x3f3fff19,.25f,.625f}, {{.75f,0,0},0x3f3fff19,.75f,.625f},
        {{.625f,.75f,0},0x7fff7f19,.75f,.125f}, {{0,.875f,0},0x7fff7f19,.25f,.125f},
        {{.125f,.125f,0},0x5f2fbf12,.25f,.625f}, {{.75f,0,0},0x5f2fbf12,.75f,.625f},
        {{.625f,.75f,0},0xbfbf5f12,.75f,.125f}, {{0,.875f,0},0xbfbf5f12,.25f,.125f}
    };
    Buffer target;
    const int offset=kind==Hud::Boundary ? 65535-8 : kind==Hud::Append || kind==Hud::Mismatch ? 12 : 0;
    target.expected_offset=offset*24;
    target.expected_length=sizeof expected;
    if (offset) target.expected_flags=D3DLOCK_NOOVERWRITE;
    if (kind==Hud::Lost) target.unlock_status=D3DERR_DEVICELOST;
    Dynamic_Vertex_Buffer stream{};
    stream.Format=0x142;
    stream.Capacity=65535;
    stream.Buffer=&target;
    stream.Discard=!offset;
    stream.Position=offset ? 4 : 0;
    stream.Pending=offset-stream.Position;
    if (kind==Hud::Mismatch) ++stream.Pending;
    Primitive_Vertex_Pool pool{};
    Dynamic_Vertex_Buffer* slot=&stream;
    if (kind!=Hud::Cold) pool.Buffers={&slot,&slot+1,&slot+1};
    pool.Format=stream.Format;
    pool.Offset=pool.End=pool.Count=pool.Cursor=offset;
    if (kind==Hud::Locked) pool.Locked=inputs;
    const auto original=pool;
    const auto initial=stream;
    auto tape=std::make_unique<frames::Tape>();
    assert(tape->Init(4096));
    if (kind==Hud::Capacity) assert(tape->Space(4096));
    // Leave just enough room to freeze both inputs. Failing to reserve
    // the command must rewind the arena and release the temporary pin.
    if (kind==Hud::Command) assert(tape->Space(4096-sizeof inputs));
    const auto used=tape->used;
    tape->controls=_mm_getcsr();
    tape->serial=8;
    tape->generation=4;
    frames::capturing=tape.get();
    const bool accepted=overlay::Publish(&pool,inputs,2);
    assert(frames::capturing==tape.get() && !frames::Has_Open_Uploads());
    frames::capturing=nullptr;
    const auto& receipt=tape->result.overlay;
    assert(receipt.offered==1 && !target.locks && !receipt.submitted && !receipt.quads);
    const bool cold=kind==Hud::Cold;
    const bool capacity=kind==Hud::Capacity || kind==Hud::Command || kind==Hud::Boundary;
    const bool unsafe=kind==Hud::Locked || kind==Hud::Mismatch;
    assert(receipt.cold==unsigned(cold) && receipt.capacity==unsigned(capacity) && receipt.unsafe==unsigned(unsafe));
    if (cold || capacity || unsafe) {
        assert(!accepted && !receipt.planned && !tape->count && tape->used==used && target.refs==1);
        assert(!std::memcmp(&pool,&original,sizeof pool) && !std::memcmp(&stream,&initial,sizeof stream));
        return;
    }
    assert(accepted && receipt.planned==1 && target.refs==2);
    assert(!pool.Locked && pool.Offset==offset+8 && pool.End==pool.Offset && pool.Count==8 && pool.Cursor==8);
    assert(stream.Position==offset && stream.Pending==8 && !stream.Discard);
    // Neither the input allocation nor the pool survives publication.
    std::memset(inputs,0,sizeof inputs);
    pool={};
    stream={};
    slot=nullptr;
    // Replay the append with a second display's receipts.
    auto sink=std::make_unique<frames::Tape>();
    auto packet=tape->Commands();
    auto redirected=sink->Commands();
    redirected.head=packet.head;
    redirected.serial=packet.serial;
    redirected.generation=packet.generation;
    redirected.controls=packet.controls;
    const bool redirect=kind==Hud::Append;
    std::thread consumer([&]{ (redirect ? redirected : packet).Execute(); });
    consumer.join();
    const auto& result=redirect ? sink->result : tape->result;
    assert(result.thread && result.thread!=target.owner);
    if (redirect) assert(!receipt.submitted && !receipt.quads && !tape->result.thread);
    assert(target.locks==1 && target.unlocks==1 && target.refs==2);
    assert(!std::memcmp(target.pixels.data()+target.expected_offset,expected,sizeof expected));
    if (kind==Hud::Lost) {
        assert(tape->result.errors==1 && tape->result.lost==D3DERR_DEVICELOST);
        assert(!receipt.submitted && !receipt.quads);
    } else {
        assert(!result.errors && result.overlay.submitted==1 && result.overlay.quads==2);
    }
    tape->Clear();
    assert(target.refs==1);
}

enum class Sky { Complete, Fallback, LockVB, UnlockIB, NullIB, Short, Reordered };
void Check_Sky(Sky kind) {
    namespace fetch=frames::sky_fetch;
    Buffer v;
    Index_Buffer i;
    Dynamic_Vertex_Buffer vb{};
    Dynamic_Index_Buffer ib{};
    vb.Buffer=&v;
    vb.Format=0x142;
    vb.Discard=1;
    ib.Buffer=&i;
    ib.Position=8;
    vb.Capacity=ib.Capacity=65535;
    constexpr std::uint16_t indices[]={1,2,3,3,4,1};
    v.expected_length=96;
    i.expected_length=sizeof indices;
    i.expected_flags=D3DLOCK_NOOVERWRITE;
    i.expected_offset=16;
    if (kind==Sky::LockVB) v.lock_status=D3DERR_DEVICELOST;
    if (kind==Sky::UnlockIB) i.unlock_status=D3DERR_DEVICELOST;
    i.null_map=kind==Sky::NullIB;
    auto tape=std::make_unique<frames::Tape>();
    assert(tape->Init(4096));
    tape->controls=_mm_getcsr();
    tape->serial=42;
    tape->generation=9;
    fetch::Catalogue page;
    tape->sky_uploads=&page;
    frames::capturing=tape.get();
    auto* vp=Lock_Dynamic_Vertex_24(&vb,4);
    auto* ip=Lock_Dynamic_Index_Buffer(&ib,6);
    assert(vp && ip && frames::Has_Open_Uploads());
    std::memset(vp,0x65,96);
    std::memcpy(ip,indices,sizeof indices);
    const auto old_v=reinterpret_cast<std::uintptr_t>(vp),old_i=reinterpret_cast<std::uintptr_t>(ip);
    assert(Unlock_Dynamic_Vertex_Buffer(&vb)==S_OK && page.count==1 && frames::Has_Open_Uploads());
    assert(tape->Push("BetweenUploads",[](frames::Tape::Playback& out,IDirect3DDevice9*) noexcept {
        const auto& r=out.result.sky_sorted;
        assert(r.completed==unsigned(r.ready));
        return S_OK;
    }));
    assert(Unlock_Dynamic_Index_Buffer(&ib)==S_OK && page.count==2 && !frames::Has_Open_Uploads());
    tape->sky_uploads=nullptr;
    frames::capturing=nullptr;
    assert(!page.invalid && !tape->adopted && tape->count==3);
    assert(page.writes[0].order==1 && page.writes[0].discard && !page.writes[0].index);
    assert(page.writes[1].order==3 && !page.writes[1].discard && page.writes[1].index);
    // Direct mappings die at unlock. Only the command-owned copies survive.
    const auto* frozen_v=page.Find(1,&v,false,0,96);
    const auto* frozen_i=page.Find(2,&i,true,16,sizeof indices);
    assert(frozen_v && frozen_i && !page.Find(1,&i,true,16,sizeof indices));
    assert(reinterpret_cast<std::uintptr_t>(frozen_v)!=old_v && reinterpret_cast<std::uintptr_t>(frozen_i)!=old_i);
    assert(!std::memcmp(frozen_i,indices,sizeof indices));
    for (unsigned j=0;j<96;++j) assert(frozen_v[j]==std::byte{0x65});
    vb={};
    ib={};
    assert(v.refs==2 && i.refs==2 && !v.locks && !i.locks);
    auto& receipt=tape->result.sky_sorted;
    auto packet=tape->Commands();
    std::thread consumer([&] {
        fetch::Cursor cursor{page};
        cursor.stream=&v;
        cursor.indices=&i;
        cursor.format=0x142;
        cursor.stride=24;
        fetch::Draw draw{D3DPT_TRIANGLELIST,-1,1,4,8,2,0,true};
        assert(cursor.Check(draw,4)==fetch::Cursor::None && draw.uploads==2 && cursor.indexed==1);
        receipt.ready=kind!=Sky::Fallback;
        receipt.uploads=kind==Sky::Short ? 1 : draw.uploads;
        if (kind==Sky::Reordered) packet.head=packet.head->next->next;
        packet.Execute();
    });
    consumer.join();
    assert(tape->result.thread && tape->result.thread!=v.owner && v.refs==2 && i.refs==2);
    const bool vertex=kind!=Sky::Reordered && kind!=Sky::LockVB;
    const bool index=vertex && kind!=Sky::Short;
    const bool success=kind==Sky::Complete || kind==Sky::Fallback;
    assert(v.locks==unsigned(kind!=Sky::Reordered) && v.unlocks==unsigned(vertex));
    assert(i.locks==unsigned(index) && i.unlocks==unsigned(index));
    if (vertex) assert(!std::memcmp(v.pixels.data(),frozen_v,96));
    if (success) assert(!std::memcmp(i.pixels.data()+16,indices,sizeof indices));
    assert(receipt.completed==(kind==Sky::Complete ? 2u : !success && vertex ? 1u : 0u));
    assert(tape->result.errors==unsigned(!success));
    if (kind==Sky::LockVB || kind==Sky::UnlockIB)
        assert(tape->result.lost==D3DERR_DEVICELOST && tape->result.failure==D3DERR_DEVICELOST);
    else if (!success) assert(tape->result.failure==D3DERR_INVALIDCALL);
    tape->Clear();
    assert(v.refs==1 && i.refs==1 && !receipt.completed && !receipt.ready);
}

enum class Case { Direct, Wide, Cancel, Incomplete, Changed, MissingRelease, Batch };
void Check(Case kind,bool detached=false,bool interrupt=false) {
    Buffer target;
    Dynamic_Vertex_Buffer pool{};
    pool.Buffer=&target;
    pool.Capacity=65535;
    pool.Discard=1;
    auto tape=std::make_unique<frames::Tape>();
    assert(tape->Init(1024*1024));
    tape->controls=_mm_getcsr();
    tape->serial=7;
    tape->generation=4;
    frames::capturing=tape.get();
    const bool direct=kind==Case::Direct || kind==Case::Wide;
    void* address=kind==Case::Wide ? Lock_Dynamic_Vertex_36(&pool,bytes/36) :
        direct ? Lock_Dynamic_Vertex_24(&pool,vertices) : Lock_Batch_Vertex_24(&pool,vertices);
    assert(address && frames::Has_Open_Uploads());
    assert(!frames::Stage_Quads(static_cast<std::byte*>(address)+1,1,.5f,1));
    assert(!frames::Stage_Quads(address,quads+1,.5f,1));
    assert(frames::Stage_Quads(address,quads,.5f,1)==!direct);
    std::vector<std::byte> expected(bytes,std::byte{0x57});
    if (direct) std::memcpy(address,expected.data(),bytes);
    else {
        effects::Quad input{};
        input.identity=44;
        input.current.xyz[0]=8;
        input.color=0xfad3c6bb;
        for(unsigned i=0;i<quads;++i) {
            const auto offset=i*sizeof(input);
            std::memcpy(static_cast<std::byte*>(address)+offset,&input,sizeof input);
            input.Expand(.5f,expected.data()+offset);
        }
    }
    if(kind==Case::Cancel) {
        assert(frames::Discard_Upload(&target) && !frames::Has_Open_Uploads());
        assert(!tape->used && !tape->count && !tape->adopted && target.refs==1 && !target.locks);
        frames::capturing=nullptr;
        return;
    }
    if(kind==Case::Changed) {
        ++tape->serial;
        assert(!frames::Stage_Quads(address,1,.5f,1));
    }
    if (interrupt) {
        assert(kind==Case::Batch || kind==Case::MissingRelease);
        frames::capacity=true;
        frames::flushed=frames::continued=0;
        assert(tape->Push("Prefix",[](IDirect3DDevice9*) noexcept {
            assert(!frames::capturing && !frames::flushed++);
            return S_OK;
        }));
        // Exactly enough room for the run and any copied bytes. Only the
        // final command reservation can fail.
        const auto reserved=sizeof(effects::Run)+(kind==Case::Batch ? 0 : bytes);
        const auto used=(tape->used+15u)&~std::size_t(15);
        assert(tape->Space(1024*1024-used-((reserved+15u)&~std::size_t(15))));
    }
    const auto status=direct || kind==Case::Incomplete ? Unlock_Dynamic_Vertex_Buffer(&pool) :
        Unlock_Batch_Vertex_24(&pool,kind==Case::MissingRelease ? nullptr : address);
    if (interrupt) {
        assert(!frames::capturing && frames::flushed==1 && frames::continued==1);
        assert(status==S_OK && !frames::Has_Open_Uploads() && target.refs==1);
        assert(target.locks==1 && target.unlocks==1 && expected==target.pixels);
        assert(tape->adopted==(kind==Case::Batch ? bytes : 0));
        assert(!tape->result.errors && !tape->result.quads && !tape->result.samples);
        tape->Clear();
        frames::capacity=false;
        return;
    }
    frames::capturing=nullptr;
    assert(status==S_OK && !frames::Has_Open_Uploads() && target.refs==2 && !target.locks);
    assert(tape->adopted==(kind==Case::Batch ? bytes : 0));
    // Redirect the receipts without moving the command or its adopted
    // allocation. A captured pointer to the recording result must fail.
    auto sink=std::make_unique<frames::Tape>();
    auto packet=tape->Commands();
    auto outputs=sink->Commands();
    outputs.head=packet.head;
    outputs.serial=packet.serial;
    outputs.generation=packet.generation;
    outputs.controls=packet.controls;
    std::thread consumer([&]{ (detached ? outputs : packet).Execute(); });
    consumer.join();
    const auto& stats=detached ? sink->result : tape->result;
    const auto& unused=detached ? tape->result : sink->result;
    assert(stats.thread && !unused.thread && !unused.quads && !unused.errors);
    assert(!stats.errors && target.refs==2 && target.locks==1 && target.unlocks==1);
    assert(stats.quads==(direct ? 0 : quads) && expected==target.pixels);
    tape->Clear();
    assert(target.refs==1);
}
}
int main() {
    for(auto kind:{Sky::Complete,Sky::Fallback,Sky::LockVB,Sky::UnlockIB,Sky::NullIB,Sky::Short,Sky::Reordered})
        Check_Sky(kind);
    std::puts("Frozen sky VB and IB, successful prefixes, rejection, legacy playback and retirement passed");
    Check_Chunks();
    Check_Fan();
    std::puts("Variable fan topology, fractional perimeter, adjacent quad and index restart passed");
    for(auto kind:{Partial::Vertex,Partial::Index,Partial::EmptyIndex,Partial::Success}) Check_Partial(kind);
    std::puts("Paired overlay fallback lock failure, unwinding and mixed flags passed");
    for(auto c:{Case::Direct,Case::Wide,Case::Cancel,Case::Incomplete,Case::Changed,Case::MissingRelease,Case::Batch})
        Check(c);
    Check(Case::Batch,true);
    Check(Case::MissingRelease,true);
    Check(Case::Batch,false,true);
    Check(Case::MissingRelease,false,true);
    std::puts("Dynamic buffer direct, abort, invalidated, copied, adopted, redirected and capacity uploads passed");
    for(auto kind:{Hud::Discard,Hud::Append,Hud::Cold,Hud::Locked,Hud::Mismatch,Hud::Boundary,
                   Hud::Capacity,Hud::Command,Hud::Lost})
        Check_Overlay(kind);
    std::puts("HUD discard, redirected append, cold, unsafe, boundary, capacity and device-loss uploads passed");
    for(auto kind:{Stream::Discard,Stream::Append,Stream::First,Stream::Gap,Stream::PendingVB,
                   Stream::PendingIB,Stream::LimitVB,Stream::LimitIB,Stream::Capacity,Stream::LockVB,
                   Stream::LockIB,Stream::UnlockIB,Stream::NullLost})
        Check_Stream(kind);
    std::puts("Tactical HUD tile geometry, local groups, paired streams, rejection and failure cleanup passed");
}
