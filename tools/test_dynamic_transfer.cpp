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
void Synchronize(const char*) noexcept { std::abort(); }
IDirect3DDevice9* Native_Device() noexcept { std::abort(); }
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
        assert(GetCurrentThreadId()!=owner && !offset && length==bytes && flags==D3DLOCK_DISCARD);
        assert(!locks++ && refs==2);
        *out=pixels.data();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Unlock() override { assert(locks && !unlocks++);return S_OK; }
};

enum class Case { Direct, Wide, Cancel, Incomplete, Changed, MissingRelease, Batch };
void Check(Case kind) {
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
    const auto status=direct || kind==Case::Incomplete ? Unlock_Dynamic_Vertex_Buffer(&pool) :
        Unlock_Batch_Vertex_24(&pool,kind==Case::MissingRelease ? nullptr : address);
    frames::capturing=nullptr;
    assert(status==S_OK && !frames::Has_Open_Uploads() && target.refs==2 && !target.locks);
    assert(tape->adopted==(kind==Case::Batch ? bytes : 0));
    std::thread consumer([&]{ tape->Execute(); });
    consumer.join();
    assert(!tape->result.errors && target.refs==2 && target.locks==1 && target.unlocks==1);
    assert(tape->result.quads==(direct ? 0 : quads) && expected==target.pixels);
    tape->Clear();
    assert(target.refs==1);
}
}
int main() {
    for(auto c:{Case::Direct,Case::Wide,Case::Cancel,Case::Incomplete,Case::Changed,Case::MissingRelease,Case::Batch})
        Check(c);
    std::puts("Dynamic buffer direct, abort, invalidated, copied and adopted uploads passed");
}
