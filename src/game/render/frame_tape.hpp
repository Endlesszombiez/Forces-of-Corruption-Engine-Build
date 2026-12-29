#pragma once
#include <d3d9.h>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <memory>
#include <type_traits>
#include <utility>
#include <xmmintrin.h>

namespace engine::graphics::frames {
inline long long Stamp() noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}
// One immutable packet owns all command closures and variable length inputs.
// Only the owner constructs/destroys a tape. The consumer may touch the
// command values, retained D3D references and its own timing result only.
class Tape {
    struct Command {
        Command* next;
        HRESULT (*run)(Command*,IDirect3DDevice9*) noexcept;
        void (*destroy)(Command*) noexcept;
        bool draw,begin,end,cleanup;
    };
    template<class F> struct Item : Command {
        F action;
        Item(bool draw,bool begin,bool end,bool cleanup,F fn) noexcept : Command{nullptr,
            [](Command* c,IDirect3DDevice9* real) noexcept -> HRESULT {
                return static_cast<Item*>(c)->action(real);
            },
            [](Command* c) noexcept { static_cast<Item*>(c)->~Item(); },draw,begin,end,cleanup},
            action(std::move(fn)) {}
    };
    std::unique_ptr<std::byte[]> storage;
    std::unique_ptr<std::byte[]> optional_storage;
    Command* head=nullptr;
    Command* last=nullptr;
    std::size_t limit=0;
public:
    struct Result {
        long long start=0,first=0,final=0,end=0;
        unsigned thread=0,errors=0;
        HRESULT failure=S_OK,lost=S_OK;
        unsigned long long cycles=0;
        unsigned samples=0,quads=0,interpolated=0,billboards=0;
        unsigned world_draws=0,world_rejected=0,tick_worlds=0,derived_worlds=0;
    } result;
    // Instrument only successful calls, never a gap between state changes.
    long long completed[8192];
    unsigned begins=0,ends=0,meshes=0,legacy_meshes=0;
    bool malformed=false;
    unsigned count=0,draws=0,controls=0,frame=0,producer=0;
    std::size_t used=0,adopted=0,optional_used=0;
    // Transform descriptors are optional. An unusually large visible set
    // must not force an otherwise complete scene to flush a prefix.
    template<class T> T* Optional() noexcept {
        static_assert(alignof(T)<=16 && std::is_trivially_destructible_v<T>);
        constexpr std::size_t capacity=1024*1024;
        auto at=(optional_used+15)&~std::size_t(15);
        if (sizeof(T)>capacity-at) return nullptr;
        if (!optional_storage) optional_storage.reset(new(std::nothrow) std::byte[capacity]);
        if (!optional_storage) return nullptr;
        auto* value=::new(optional_storage.get()+at) T{};
        optional_used=at+sizeof(T);
        return value;
    }
    // Independently bound owned large uploads. Their closures, COM pins,
    // range tables and small uploads must still fit in the command arena.
    bool Admit_Upload(std::size_t bytes) noexcept {
        if (!bytes || bytes>limit-adopted) return false;
        adopted+=bytes;
        return true;
    }
    unsigned long long serial=0,generation=0;
    long long queued=0,baseline=0;
    IDirect3DDevice9* device=nullptr; // lifetime pinned by the owner until drain
    Tape()=default;
    Tape(const Tape&)=delete;
    ~Tape() { Clear(); }
    bool Init(std::size_t bytes) noexcept {
        if (!storage) {
            storage.reset(new(std::nothrow) std::byte[bytes]);
            if (storage) limit=bytes;
        }
        return storage!=nullptr;
    }
    void Clear() noexcept {
        for (auto* p=head;p;) {
            auto* next=p->next;
            p->destroy(p);
            p=next;
        }
        head=last=nullptr;
        count=draws=begins=ends=meshes=legacy_meshes=0;
        malformed=false;
        used=adopted=optional_used=0;
        result={};
        device=nullptr;
    }
    void* Space(std::size_t bytes) noexcept {
        const auto at=(used+15u)&~std::size_t(15);
        if (!storage || at>limit || bytes>limit-at) return nullptr;
        used=at+bytes;
        return storage.get()+at;
    }
    template<class Fn> bool Push(const char* method,Fn&& fn) noexcept {
        using F=std::decay_t<Fn>;
        static_assert(alignof(Item<F>)<=16);
        auto* mem=Space(sizeof(Item<F>));
        if (!mem) return false;
        const bool draw=!std::strncmp(method,"Draw",4);
        const bool begin=!std::strcmp(method,"BeginScene"),end=!std::strcmp(method,"EndScene");
        const bool cleanup=ends && (!std::strcmp(method,"SetRenderTarget") || !std::strcmp(method,"SetDepthStencilSurface"));
        if ((begin && begins!=ends) || ((end || draw) && begins!=ends+1)) malformed=true;
        begins+=begin;
        ends+=end;
        auto* item=::new(mem) Item<F>(draw,begin,end,cleanup,std::forward<Fn>(fn));
        if (last) last->next=item;
        else head=item;
        last=item;
        ++count;
        draws+=draw;
        meshes+=draw && !std::strcmp(method,"DrawMesh");
        return true;
    }
    void Execute() noexcept {
        auto saved=_mm_getcsr();
        _mm_setcsr(controls);
        result.thread=GetCurrentThreadId();
        ULONG64 before=0,after=0;
        QueryThreadCycleTime(GetCurrentThread(),&before);
        result.start=Stamp();
        bool open=false;
        for (auto* c=head;c;c=c->next) {
            if (result.errors && !c->cleanup && !(c->end && open)) continue;
            if (c->draw && !result.first) result.first=Stamp();
            const auto hr=c->run(c,device);
            if (c->draw) {
                result.final=Stamp();
                if (SUCCEEDED(hr) && result.samples<sizeof(completed)/sizeof(*completed))
                    completed[result.samples++]=result.final;
            }
            if (c->begin) open=SUCCEEDED(hr);
            if (c->end) open=false;
            if (hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET) result.lost=hr;
            if (FAILED(hr) && !result.errors++) result.failure=hr;
        }
        result.end=Stamp();
        if (before && QueryThreadCycleTime(GetCurrentThread(),&after) && after>=before) result.cycles=after-before;
        _mm_setcsr(saved);
    }
};
inline thread_local Tape* capturing=nullptr;
inline thread_local bool awaiting=false;
inline bool Recording() noexcept { return capturing!=nullptr; }
inline unsigned long long Serial() noexcept { return capturing ? capturing->serial : 0; }
void Synchronize(const char* reason) noexcept;
inline void Barrier(const char* reason) noexcept {
    if (capturing || awaiting) Synchronize(reason);
}
inline void* Reserve(std::size_t bytes) noexcept {
    if (!capturing) return nullptr;
    auto* result=capturing->Space(bytes);
    if (!result) Barrier("capacity");
    return result;
}
inline void* Copy(const void* src,std::size_t bytes) noexcept {
    if (!src && bytes) { Barrier("missing_input"); return nullptr; }
    auto* dst=Reserve(bytes);
    if (dst && bytes) std::memcpy(dst,src,bytes);
    return dst;
}
IDirect3DDevice9* Native_Device() noexcept;
template<class Fn> HRESULT Record(const char* method,Fn&& fn) noexcept {
    if (capturing && capturing->Push(method,std::forward<Fn>(fn))) return S_OK;
    Barrier(capturing ? "capacity" : method);
    auto* real=Native_Device();
    return real ? fn(real) : D3DERR_INVALIDCALL;
}
}
