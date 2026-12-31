// Standalone MSVC x64 /std:c++20 /O2 /EHsc /MT /DNOMINMAX /Isrc.
// Link src/game/render/dynamic_buffers.cpp. Only the native output buffer,
// statistics and unused engine services are simulated.
#include "game/render/dynamic_buffers.hpp"
#include "game/render/frame_handoff.hpp"
#include "game/render/frame_upload.hpp"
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
HRESULT Check_Submission(HRESULT status) noexcept { return status; }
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
struct Buffer final : IDirect3DVertexBuffer9 {
    const DWORD owner=GetCurrentThreadId();
    ULONG refs=1;
    unsigned locks=0,unlocks=0;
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
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return D3DRTYPE_VERTEXBUFFER; }
    HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Lock(UINT offset,UINT length,void** out,DWORD flags) override {
        assert((GetCurrentThreadId()==owner)==frames::capacity);
        assert(!frames::capacity || (frames::continued==1 && frames::flushed==1));
        assert(!offset && length==bytes && flags==D3DLOCK_DISCARD);
        assert(!locks++ && refs==2);
        *out=pixels.data();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Unlock() override { assert(locks && !unlocks++);return S_OK; }
};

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
    for(auto c:{Case::Direct,Case::Wide,Case::Cancel,Case::Incomplete,Case::Changed,Case::MissingRelease,Case::Batch})
        Check(c);
    Check(Case::Batch,true);
    Check(Case::MissingRelease,true);
    Check(Case::Batch,false,true);
    Check(Case::MissingRelease,false,true);
    std::puts("Dynamic buffer direct, abort, invalidated, copied, adopted, redirected and capacity uploads passed");
}
