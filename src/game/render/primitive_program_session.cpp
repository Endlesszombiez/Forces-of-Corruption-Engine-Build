#include "primitive_program_session.hpp"
#include "primitive_program.hpp"
#include "effect_bindings.hpp"
#include "effect_object.hpp"
#include "effect_state_manager.hpp"
#include "frame_tape.hpp"
#include "material_frame.hpp"
#include "mesh_submission.hpp"
#include <cstdio>
#include <new>
#include <wrl/client.h>

namespace engine::graphics::programs {
namespace {
template<class Fn> Fn Slot(void* self,unsigned slot) noexcept {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}
struct Counts {
    unsigned calls=0,captured=0,compared=0,replayed=0,ops=0;
    unsigned skipped=0,inputs=0,unsupported=0,unstable=0,failed=0;
};

// D3DX parameter handles are scoped to the retained compiled effect. Read
// after Apply_Effect_Bindings, including shared parameters and non-UI values.
struct Recipe {
    Microsoft::WRL::ComPtr<IUnknown> raw;
    void* technique=nullptr;
    unsigned generation=0,controls=0;
    struct Parameter { void* handle; unsigned bytes; };
    Parameter parameters[32];
    unsigned count=0;
    alignas(16) std::byte values[2048];
    Program program;
    unsigned age=0;
    bool disabled=false;

    bool Matches(const alD3dEffect* owner) const noexcept {
        return materials::effect.Matches(owner) && raw.Get()==owner->Effect &&
               technique==owner->Technique && generation==owner->File_Generation;
    }
    bool Identify(const alD3dEffect& owner) noexcept {
        if (raw) return raw.Get()==owner.Effect && technique==owner.Technique &&
            generation==owner.File_Generation && controls==(_mm_getcsr()&0xffc0);
        auto* effect=owner.Effect;
        struct Desc { const char* creator; unsigned params,techniques,functions; } info{};
        if (Slot<HRESULT(*)(void*,Desc*)>(effect,3)(effect,&info)!=S_OK || info.params>256) return false;
        unsigned total=0;
        for (unsigned i=0;i<info.params;++i) {
            auto* handle=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,i);
            if (!handle) return false;
            if (!Slot<BOOL(*)(void*,void*,void*)>(effect,62)(effect,handle,owner.Technique)) continue;
            Effect_Parameter_Description d{};
            if (Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&d)!=S_OK ||
                d.Class>3 || d.Type<1 || d.Type>3 || d.StructMembers || !d.Bytes ||
                d.Bytes>sizeof values-total || count==32) {
                static thread_local unsigned reported=0;
                if (reported++<4) std::fprintf(stderr,"Fork primitive parameter unsupported class=%u type=%u bytes=%u\n",d.Class,d.Type,d.Bytes);
                return false;
            }
            parameters[count++]={handle,d.Bytes};
            total+=d.Bytes;
        }
        raw=effect;
        generation=owner.File_Generation;
        technique=owner.Technique;
        controls=_mm_getcsr()&0xffc0;
        return true;
    }
    bool Read(std::byte* buffer) const noexcept {
        auto* effect=raw.Get();
        if (Slot<void*(*)(void*)>(effect,59)(effect)!=technique) return false;
        unsigned offset=0;
        for (unsigned i=0;i<count;++i) {
            const auto& p=parameters[i];
            if (Slot<HRESULT(*)(void*,void*,void*,unsigned)>(effect,21)(effect,p.handle,buffer+offset,p.bytes)!=S_OK)
                return false;
            offset+=p.bytes;
        }
        return buffer==values || !std::memcmp(values,buffer,offset);
    }
};
}

struct Session {
    frames::Tape* tape=frames::capturing;
    unsigned long long serial=tape->serial, generation=tape->generation;
    unsigned sync=tape->frame;
    IDirect3DDevice9* device=Device();
    Recipe entries[2];
    Program scratch;
    alignas(16) std::byte buffer[2048];
    Counts stats;
    bool busy=false,tainted=false;
    bool Current() const noexcept {
        return !tainted && frames::capturing==tape && serial==tape->serial &&
               generation==tape->generation && Device()==device && !submission::active;
    }
};
static thread_local Session* active=nullptr;

Bucket::Bucket(unsigned pass) noexcept : previous(std::exchange(active,nullptr)) {
    if (previous) previous->tainted=true;
    else if (mode && pass==8 && frames::capturing && !recording)
        active=new(std::nothrow) Session;
}
Bucket::~Bucket() {
    auto* state=std::exchange(active,nullptr);
    if (state) {
        const auto& s=state->stats;
        if (s.calls) std::fprintf(stderr,
            "Fork programs sync=%u serial=%llu calls=%u captured=%u compared=%u replayed=%u ops=%u skipped=%u inputs=%u unsupported=%u unstable=%u failed=%u\n",
            state->sync,state->serial,s.calls,s.captured,s.compared,s.replayed,s.ops,s.skipped,s.inputs,s.unsupported,s.unstable,s.failed);
        delete state;
    }
    active=previous;
}

HRESULT Draw::Begin(unsigned index,alD3dEffect* effect) {
    auto* s=active;
    if (!s || index<1 || index>2) return effect->Begin_Pass(0);
    auto& stats=s->stats;
    ++stats.calls;
    if (s->busy || recording) s->tainted=true;
    static thread_local unsigned seen=0;
    if (!(seen&(1u<<index)) && materials::effect.Matches(effect)) {
        seen|=1u<<index;
        std::fprintf(stderr,"Fork primitive layout kind=%u native=%u passes=%u visible=%u cleanup=%d cpu=%d sw=%d lod=%d skin=%u alternate=%u\n",
            index,unsigned(materials::d3dx.Matches(effect->Effect)),effect->Passes,effect->Visible_Passes,
            effect->Cleanup_Pass,effect->CPU_Skinning,effect->Software_Processing,effect->Lod,
            unsigned(effect->Cache!=nullptr),unsigned(*Alternate_Effect_Bindings_Storage()));
    }
    if (!s->Current() || !materials::effect.Matches(effect) || !materials::d3dx.Matches(effect->Effect) ||
        !effect->Technique || effect->Visible_Passes!=1 || effect->Passes!=1 ||
        effect->Cleanup_Pass!=-1 || effect->CPU_Skinning || effect->Software_Processing ||
        // LOD zero flushes fixed-function transforms in the original
        // Apply_Effect_Bindings before this point, even on replay.
        effect->Cache || *Alternate_Effect_Bindings_Storage() || !Effect_Manager()) {
        ++stats.skipped;
        return effect->Begin_Pass(0);
    }
    auto& entry=s->entries[index-1];
    if (entry.disabled || !entry.Identify(*effect)) {
        entry.disabled=true;
        ++stats.unsupported;
        return effect->Begin_Pass(0);
    }
    if (!entry.Read(entry.age ? s->buffer : entry.values)) {
        ++stats.inputs;
        return effect->Begin_Pass(0);
    }
    session=s;
    owner=effect;
    kind=index;
    s->busy=true;
    if (mode==2 && entry.age>=2 && entry.age%32!=0) {
        // Never mix a partial program with a native pass on error.
        action=Action::Replay;
        return begin=entry.program.Apply(*Effect_Manager());
    }
    action=entry.age ? Action::Check : Action::Learn;
    auto& out=entry.age ? s->scratch : entry.program;
    out.Clear();
    Capture capture(&out);
    return begin=effect->Begin_Pass(0);
}

HRESULT Draw::End(alD3dEffect* effect) {
    if (!session) return effect->End_Pass();
    auto& entry=session->entries[kind-1];
    const bool same=effect==owner && entry.Matches(effect);
    const Audit audit{action==Action::Replay,entry.age>=2};
    if (!same) {
        begin=E_FAIL;
        session->tainted=true;
    }
    if (!audit.Native_Close(same)) {
        clean=true;
        return S_OK;
    }
    if (!same) return effect->End_Pass();
    // Only admit passes with no EndPass state writes. The outer D3DX
    // End and the engine fog/mode cleanup still run on every draw.
    // No storage from either program escapes the bucket.
    Program closing;
    Capture capture(&closing);
    const auto hr=effect->End_Pass();
    if (hr!=S_OK) begin=hr;
    clean=hr==S_OK && closing.Valid() && !closing.Size();
    return hr;
}

void Draw::Finish(alD3dEffect* effect,HRESULT status) noexcept {
    auto* s=std::exchange(session,nullptr);
    if (!s) return;
    auto& entry=s->entries[kind-1];
    auto& stats=s->stats;
    s->busy=false;
    const Audit audit{action==Action::Replay,entry.age>=2};
    const bool exact=action!=Action::Check || entry.program.Same(s->scratch);
    const bool current=s->Current();
    if (begin!=S_OK || FAILED(status) ||
        audit.Failed(effect==owner,current,clean,exact)) {
        ++stats.failed;
        s->tainted=true;
    } else if (action==Action::Replay) {
        ++stats.replayed;
        stats.ops+=entry.program.Size();
        ++entry.age;
    } else if (!clean || !current || !entry.program.Valid() || !entry.program.Size()) {
        ++stats.unsupported;
        entry.disabled=true;
    } else if (action==Action::Learn) {
        ++stats.captured;
        ++entry.age;
    } else if (!exact) {
        // Dirty tracking in the runtime may make a pass history dependent.
        // The native pass already executed, so keep it and retire this entry.
        ++stats.unstable;
        entry.disabled=true;
    } else {
        ++stats.compared;
        ++entry.age;
    }
}
Draw::~Draw() { if (session) Finish(nullptr,E_FAIL); }
}
