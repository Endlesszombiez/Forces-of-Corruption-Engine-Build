#pragma once
#include "frame_tape.hpp"
#include "sky_fetch.hpp"
#include <bit>

namespace engine::graphics::frames {
// Resolve native effect callbacks and legacy shadow reads on ACT. The
// graphics owner interprets each uninterrupted span in the sorted pass.
// Resource references retire with the tape, even the tail after a fault.
// State is deliberately continuous across draws, including cleanup writes.
class Transparent_Pass {
    // Distinct from numbered world passes and sorted state dictionaries.
    static constexpr unsigned hud=~0u,sky_layer=hud-1;
    static bool Sky_Phase(unsigned phase) noexcept {
        return phase==sky_layer || phase==8 || phase==11;
    }
    enum class Kind : DWORD {
        Reference,Render,Sampler,Stage,Fvf,Frequency,Primitive,Indexed,
        VertexF,PixelF,VertexI,PixelI,VertexB,PixelB,Material,Transform,Light,LightEnable,Viewport,
        Texture,Declaration,Stream,Indices,VertexShader,PixelShader
    };
    template<class T> static constexpr unsigned payload_size=(sizeof(T)+15u)&~15u;
    struct Pair { DWORD b,c; };
    struct Op {
        Kind kind;
        DWORD a;
        union { Pair values; IUnknown* pin; const Op* source; };
        Op(Kind k,DWORD x,DWORD y=0,DWORD z=0) noexcept : kind(k),a(x),values{y,z} {}
        Op(Kind k,DWORD x,IUnknown* p) noexcept : kind(k),a(x),pin(p) {}
        explicit Op(const Op* target) noexcept : kind(Kind::Reference),a(0),source(target) {}
        bool Resource() const noexcept { return kind>=Kind::Texture; }
        bool Draws() const noexcept { return kind==Kind::Primitive || kind==Kind::Indexed; }
        bool Issue(Pass_Bindings& bindings) const noexcept {
            ++bindings.stats->states;
            switch (kind) {
            case Kind::Material: ++bindings.stats->materials; break;
            case Kind::Transform: ++bindings.stats->transforms; break;
            case Kind::Light: case Kind::LightEnable: ++bindings.stats->lights; break;
            case Kind::Texture:
                return a>=16 || bindings.Resource(bindings.textures[a],pin);
            case Kind::VertexShader: return bindings.Resource(bindings.vs,pin);
            case Kind::PixelShader: return bindings.Resource(bindings.ps,pin);
            case Kind::Stream:
                if (!a) bindings.stream.known=false;
                break;
            case Kind::Indices: bindings.indices.known=false; break;
            case Kind::Fvf:
            case Kind::Declaration: bindings.declaration.known=false; break;
            default: break;
            }
            return true;
        }
        unsigned Extra() const noexcept {
            switch (kind) {
            case Kind::VertexF: case Kind::PixelF: case Kind::VertexI: case Kind::PixelI:
                return 16*values.b;
            case Kind::VertexB: case Kind::PixelB: return (4*values.b+15)&~15u;
            case Kind::Viewport: return payload_size<D3DVIEWPORT9>;
            case Kind::Material: return payload_size<D3DMATERIAL9>;
            case Kind::Transform: return payload_size<D3DMATRIX>;
            case Kind::Light: return payload_size<D3DLIGHT9>;
            case Kind::Indexed: case Kind::Stream: return 16;
            default: return 0;
            }
        }
        HRESULT Apply(IDirect3DDevice9* d,const std::byte* extra) const noexcept {
            switch (kind) {
            case Kind::Reference: return D3DERR_INVALIDCALL;
            case Kind::Render: return d->SetRenderState(D3DRENDERSTATETYPE(a),values.b);
            case Kind::Sampler: return d->SetSamplerState(a,D3DSAMPLERSTATETYPE(values.b),values.c);
            case Kind::Stage: return d->SetTextureStageState(a,D3DTEXTURESTAGESTATETYPE(values.b),values.c);
            case Kind::Fvf: return d->SetFVF(a);
            case Kind::Frequency: return d->SetStreamSourceFreq(a,values.b);
            case Kind::Primitive: return d->DrawPrimitive(D3DPRIMITIVETYPE(a),values.b,values.c);
            case Kind::Indexed: {
                const auto* range=reinterpret_cast<const UINT*>(extra);
                return d->DrawIndexedPrimitive(D3DPRIMITIVETYPE(a),std::bit_cast<INT>(values.b),
                                               values.c,range[0],range[1],range[2]);
            }
            case Kind::VertexF: return d->SetVertexShaderConstantF(a,reinterpret_cast<const float*>(extra),values.b);
            case Kind::PixelF: return d->SetPixelShaderConstantF(a,reinterpret_cast<const float*>(extra),values.b);
            case Kind::VertexI: return d->SetVertexShaderConstantI(a,reinterpret_cast<const int*>(extra),values.b);
            case Kind::PixelI: return d->SetPixelShaderConstantI(a,reinterpret_cast<const int*>(extra),values.b);
            case Kind::VertexB: return d->SetVertexShaderConstantB(a,reinterpret_cast<const BOOL*>(extra),values.b);
            case Kind::PixelB: return d->SetPixelShaderConstantB(a,reinterpret_cast<const BOOL*>(extra),values.b);
            case Kind::Transform:
                return d->SetTransform(D3DTRANSFORMSTATETYPE(a),reinterpret_cast<const D3DMATRIX*>(extra));
            case Kind::Light: return d->SetLight(a,reinterpret_cast<const D3DLIGHT9*>(extra));
            case Kind::LightEnable: return d->LightEnable(a,std::bit_cast<BOOL>(values.b));
            case Kind::Viewport: return d->SetViewport(reinterpret_cast<const D3DVIEWPORT9*>(extra));
            case Kind::Material: return d->SetMaterial(reinterpret_cast<const D3DMATERIAL9*>(extra));
            case Kind::Texture: return d->SetTexture(a,static_cast<IDirect3DBaseTexture9*>(pin));
            case Kind::Declaration: return d->SetVertexDeclaration(static_cast<IDirect3DVertexDeclaration9*>(pin));
            case Kind::Stream: {
                const auto* params=reinterpret_cast<const UINT*>(extra);
                return d->SetStreamSource(a,static_cast<IDirect3DVertexBuffer9*>(pin),params[0],params[1]);
            }
            case Kind::Indices: return d->SetIndices(static_cast<IDirect3DIndexBuffer9*>(pin));
            case Kind::VertexShader: return d->SetVertexShader(static_cast<IDirect3DVertexShader9*>(pin));
            case Kind::PixelShader: return d->SetPixelShader(static_cast<IDirect3DPixelShader9*>(pin));
            }
            return D3DERR_INVALIDCALL;
        }
    };
    static_assert(sizeof(Op)==16 && std::is_trivially_copyable_v<Op>);
    // Phase zero records the actual post-cache state writes of sorted
    // effects. Neither the engine shadow nor D3DX dirty bits are predicted.
    // This index contains only pointers into the immutable first-view tape.
    // A collision costs a fresh copy. Never infer a missing state transition.
    struct State_Index {
        const Op* entries[1024];
        static unsigned Slot(const Op& op,const void* payload,unsigned bytes) noexcept {
            std::uint64_t key=op.Resource() ? reinterpret_cast<std::uintptr_t>(op.pin)
                                            : std::bit_cast<std::uint64_t>(op.values);
            key^=(std::uint64_t(op.a)<<32)|unsigned(op.kind);
            if (bytes) {
                DWORD first,last;
                std::memcpy(&first,payload,4);
                std::memcpy(&last,static_cast<const std::byte*>(payload)+bytes-4,4);
                key^=(std::uint64_t(first)<<32)|last;
            }
            key^=key>>32;
            return unsigned((key*11400714819323198485ull)>>54);
        }
        const Op* Find(unsigned slot,const Op& op,const void* payload,unsigned bytes) const noexcept {
            const auto* old=entries[slot];
            if (!old || std::memcmp(old,&op,sizeof(Op)) ||
                (bytes && std::memcmp(old+1,payload,bytes))) return nullptr;
            return old;
        }
    };
    // Run-local state belongs to the graphics owner. Never carry it past
    // a generic command, another pass, or a change of replay destination.
    // Compare register bytes rather than float equality (NaNs, signed zero).
    struct State {
        struct Upload {
            const std::byte* bytes=nullptr;
            DWORD first=0,length=0;
            bool Same(const Op& op,const std::byte* values) noexcept {
                if (bytes && first==op.a && length==op.values.b &&
                    !std::memcmp(bytes,values,16*length)) return true;
                *this={values,op.a,op.values.b};
                return false;
            }
        } vertex,pixel;
        DWORD format=0;
        // A failed call terminates the run, so any previously recorded
        // candidate here has already been applied successfully.
        bool Reuse(const Op& op,const std::byte* extra) noexcept {
            switch (op.kind) {
            case Kind::Fvf:
                if (format && format==op.a) return true;
                format=op.a;
                break;
            case Kind::Declaration: format=0; break;
            // These formerly standalone commands cut the state cache.
            case Kind::Viewport: case Kind::Material: case Kind::Light: case Kind::LightEnable:
            case Kind::Transform: *this={}; break;
            case Kind::VertexF: return vertex.Same(op,extra);
            case Kind::PixelF: return pixel.Same(op,extra);
            default: break;
            }
            return false;
        }
    };
    struct alignas(16) Run : Tape::State_Run {
        Run(const std::byte* begin,unsigned pass,bool optimize) noexcept :
            State_Run{{nullptr,Execute,Release,false,false,false,false},begin,0,pass,optimize} {}
        static HRESULT Execute(Tape::Playback& out,Command* command,IDirect3DDevice9* device) noexcept {
            const auto& run=*static_cast<Run*>(command);
            auto& r=out.result;
            State state;
            const bool overlay=run.phase==hud;
            if (overlay) ++r.overlay.runs;
            else if (run.phase) {
                ++r.pass_runs;
                r.pass_bytes+=unsigned(sizeof(Run))+run.size;
            }
            for (unsigned at=0;at<run.inherited+run.size;) {
                const bool prefix=at<run.inherited;
                const auto* data=prefix ? run.prior->data+at : run.data+(at-run.inherited);
                const auto& op=*reinterpret_cast<const Op*>(data);
                at+=sizeof(Op);
                if (!run.phase) {
                    const auto& state_op=op.kind==Kind::Reference ? *op.source : op;
                    auto* pass=Pass_Bindings::active;
                    const bool borrowed=prefix || op.kind==Kind::Reference || (pass && pass->from_program);
                    const auto hr=!pass || state_op.Issue(*pass)
                        ? state_op.Apply(device,reinterpret_cast<const std::byte*>(&state_op+1)) : S_OK;
                    if (FAILED(hr)) return hr;
                    ++r.state_applied;
                    if (borrowed) {
                        ++r.state_borrowed;
                        r.state_bytes+=state_op.Extra();
                        r.state_pins+=state_op.Resource() && state_op.pin;
                    }
                    at+=op.Extra();
                    continue;
                }
                // Transparent runs never have a pinned prefix.
                const auto* payload=run.data+at;
                if (!overlay) ++r.pass_ops;
                if (run.resolve && state.Reuse(op,payload)) {
                    ++r.pass_reused;
                    at+=op.Extra();
                    continue;
                }
                if (op.Draws() && !r.first) r.first=Stamp();
                const auto hr=op.Apply(device,payload);
                if (op.Draws()) {
                    out.Note_Draw(hr);
                    if (overlay) {
                        if (SUCCEEDED(hr)) {
                            ++r.overlay.rendered;
                            r.overlay.last=r.final;
                            if (!r.overlay.first) r.overlay.first=r.final;
                        }
                    } else {
                        ++r.pass_draws;
                        r.heat_draws+=run.phase==11;
                    }
                }
                if (FAILED(hr)) return hr;
                if (overlay) ++r.overlay.applied;
                at+=op.Extra();
            }
            return S_OK;
        }
        static void Release(Command* command) noexcept {
            auto& run=*static_cast<Run*>(command);
            for (unsigned offset=0;offset<run.size;) {
                const auto& op=*reinterpret_cast<const Op*>(run.data+offset);
                if (op.Resource() && op.pin) op.pin->Release();
                offset+=unsigned(sizeof(Op))+op.Extra();
            }
            run.~Run();
        }
    };
    // Only the sky extends a run. The linked list is an index into the
    // owning tape, never another owner. Generic commands between runs
    // (including uploads) still execute in their original positions.
    struct Sky_Run : Run {
        Sky_Run* prior_run;
        const Op** code=nullptr;
        sky_fetch::Draw* draws=nullptr;
        unsigned count=0,draw_count=0,position=0,meshes=0;
        Sky_Run(const std::byte* begin,unsigned phase,bool optimize,Sky_Run* previous) noexcept :
            Run(begin,phase,optimize),prior_run(previous) {
            run=Execute_Sky;
            sky_kind=Tape::Sky_Kind::State;
        }

        bool Compile(sky_fetch::Cursor& cursor,unsigned& seen) const noexcept {
            if (!code || !count || inherited || prior || !Sky_Phase(phase)) return false;
            cursor.Begin(meshes);
            State state;
            unsigned n=0,j=0;
            for (unsigned at=0;at<size;) {
                if (size-at<sizeof(Op) || n==count) return false;
                const auto* op=reinterpret_cast<const Op*>(data+at);
                at+=sizeof(Op);
                if (op->kind==Kind::Reference || op->Extra()>size-at) return false;
                const auto* args=reinterpret_cast<const UINT*>(data+at);
                using C=sky_fetch::Cursor;
                switch (op->kind) {
                case Kind::Frequency:
                    if (op->a || op->values.b!=1) cursor.error=C::Binding;
                    break;
                case Kind::Stream:
                    if (op->a) cursor.error=C::Binding;
                    else {
                        cursor.stream=op->pin;
                        cursor.offset=args[0];
                        cursor.stride=args[1];
                    }
                    break;
                case Kind::Indices: cursor.indices=op->pin; break;
                case Kind::Fvf: cursor.format=op->a; cursor.layout=nullptr; break;
                case Kind::Declaration: cursor.layout=op->pin; cursor.format=0; break;
                case Kind::Primitive: case Kind::Indexed: {
                    if (!draws || j>=draw_count) return false;
                    auto& call=draws[j++];
                    const auto type=D3DPRIMITIVETYPE(op->a);
                    if (op->kind==Kind::Indexed)
                        call={type,std::bit_cast<INT>(op->values.b),op->values.c,args[0],args[1],args[2],0,true};
                    else call={type,0,0,0,op->values.b,op->values.c,0,false};
                    cursor.error=cursor.Check(call,position+n);
                    ++seen;
                    break;
                }
                default: break;
                }
                if (cursor.error) return false;
                code[n++]=resolve && state.Reuse(*op,data+at) ? nullptr : op;
                at+=op->Extra();
            }
            return n==count && j==draw_count;
        }
        static HRESULT Execute_Sky(Tape::Playback& out,Command* command,IDirect3DDevice9* device) noexcept {
            auto& r=out.result;
            auto& receipt=r.sky_sorted;
            if (!receipt.ready || Tape::Playback::In_Range()) {
                r.pass_bytes+=unsigned(sizeof(Sky_Run)-sizeof(Run));
                return Run::Execute(out,command,device);
            }
            const auto& stream=*static_cast<const Sky_Run*>(command);
            ++r.pass_runs;
            r.pass_bytes+=unsigned(sizeof(Sky_Run))+stream.size;
            unsigned j=0;
            for (unsigned i=0;i<stream.count;++i) {
                ++r.pass_ops;
                const auto* op=stream.code[i];
                if (!op) { ++r.pass_reused; continue; }
                if (op->Draws() && !r.first) r.first=Stamp();
                const auto hr=op->Draws() ? stream.draws[j++].Submit(device,receipt.completed)
                                          : op->Apply(device,reinterpret_cast<const std::byte*>(op+1));
                if (op->Draws()) {
                    out.Note_Draw(hr);
                    ++r.pass_draws;
                    r.heat_draws+=stream.phase==11;
                    if (SUCCEEDED(hr)) {
                        ++receipt.submitted;
                        receipt.last=r.final;
                        if (!receipt.first) receipt.first=r.final;
                    }
                }
                if (FAILED(hr)) return hr;
            }
            ++receipt.issued;
            return S_OK;
        }
    };
    static_assert(std::is_trivially_destructible_v<Sky_Run>);
    static inline thread_local Transparent_Pass* current=nullptr;
    Transparent_Pass* outer=current;
    Tape* tape=capturing;
    unsigned long long serial=Serial();
    unsigned phase;

    static bool Append(Op op,const void* payload=nullptr,unsigned bytes=0) noexcept {
        auto* p=current;
        auto* t=capturing;
        const bool local=p && t && t==p->tape && t->serial==p->serial;
        // An untyped bind between two runs would leave the cursor stale.
        // A reservation failure in the sky pass itself rejects at Seal.
        if (t && t->sky_uploads && (!local || !Sky_Phase(p->phase)) &&
            (op.kind==Kind::Stream || op.kind==Kind::Indices || op.kind==Kind::Frequency ||
             op.kind==Kind::Fvf || op.kind==Kind::Declaration)) t->sky_uploads->invalid=true;
        if (!local) return false;
        auto* run=static_cast<Run*>(t->transparent);
        if (run && !t->Last_Reservation(run->data,run->size)) run=nullptr;
        const bool sky=t->sky_pass && Sky_Phase(p->phase);
        if (run && sky!=(run->run==Sky_Run::Execute_Sky)) run=nullptr;
        State_Index* publish=nullptr;
        const Run* prior=nullptr;
        unsigned slot=0;
        if (!p->phase) {
            // Draws keep their own tape commands, timestamps and failure
            // handling. A state reference never includes a draw or callback.
            if (op.Draws()) return false;
            if (t->view_source && (!run || (!run->size && run->prior))) {
                const auto* command=run ? run->prior : Tape::Phase::Prior(*t);
                if (command && command->sorted_state && command->run==Run::Execute && t->View_Assets()) {
                    const auto* source=static_cast<const Run*>(command);
                    const auto at=run ? run->inherited : 0u;
                    if (!source->prior && !source->phase && at<source->size) {
                        const auto* candidate=reinterpret_cast<const Op*>(source->data+at);
                        // Compare only meaningful payload bytes. Stream and
                        // Boolean constants have unwritten trailing padding.
                        if (!std::memcmp(candidate,&op,sizeof op) &&
                            (!bytes || !std::memcmp(candidate+1,payload,bytes))) prior=source;
                    }
                }
            }
            if (!prior) slot=State_Index::Slot(op,payload,bytes);
            if (t->Publishing_Assets()) {
                if (!t->state_index) t->state_index=t->Optional<State_Index>();
                publish=static_cast<State_Index*>(t->state_index);
            } else if (const auto* old=t->View_Assets(); !prior && old && old->state_index &&
                       old->tick_geometry==t->tick_geometry && old->tick_material==t->tick_material) {
                const auto& index=*static_cast<const State_Index*>(old->state_index);
                if (auto* source=index.Find(slot,op,payload,bytes)) {
                    op=Op(source);
                    bytes=0;
                }
            }
        }
        const auto total=unsigned(sizeof(Op))+op.Extra();
        if (prior && run) {
            run->inherited+=total;
            ++t->count;
            ++t->packed.states;
            return true;
        }
        // Reserve the whole record before linking or taking a COM pin.
        // A full arena falls through to the normal closure and barrier.
        const auto header=sky ? sizeof(Sky_Run) : sizeof(Run);
        auto* cursor=static_cast<std::byte*>(t->Space((prior ? 0 : total)+(run ? 0 : header)));
        if (!cursor) {
            if (p->phase==hud) ++t->result.overlay.fallback;
            else if (p->phase) ++t->packed.capacity;
            else ++t->packed.state_fallback;
            return false;
        }
        if (!run) {
            if (sky) {
                run=::new(cursor) Sky_Run(cursor+header,p->phase,p->phase!=sky_layer && resolve_states,static_cast<Sky_Run*>(t->sky_sorted));
                auto* typed=static_cast<Sky_Run*>(run);
                typed->position=t->count+1;
                typed->meshes=t->meshes;
                t->sky_sorted=run;
            } else run=::new(cursor) Run(cursor+header,p->phase,p->phase && p->phase!=hud && resolve_states);
            run->sorted_state=!p->phase;
            t->Append_Command(run);
            t->transparent=run;
            if (prior) {
                run->prior=prior;
                run->inherited=total;
                ++t->count;
                ++t->packed.states;
                return true;
            }
            cursor+=header;
        }
        auto* record=::new(cursor) Op(op);
        if (bytes) std::memcpy(cursor+sizeof(Op),payload,bytes);
        run->size+=total;
        if (sky) {
            auto* typed=static_cast<Sky_Run*>(run);
            ++typed->count;
            typed->draw_count+=op.Draws();
        }
        ++t->count;
        if (publish) publish->entries[slot]=record;
        if (p->phase==hud) ++t->result.overlay.recorded;
        else if (p->phase) ++t->packed.ops;
        else ++t->packed.states;
        if (op.Draws()) {
            ++t->draws;
            if (p->phase==hud) ++t->result.overlay.draws;
            else ++t->packed.draws;
            if (t->begins!=t->ends+1) t->malformed=true;
        }
        if (op.Resource() && op.pin) op.pin->AddRef();
        return true;
    }
    template<class T> static bool Fixed(Op op,const T* value) noexcept {
        static_assert(std::is_trivially_copyable_v<T>);
        if (!current || !value) return false;
        if (current->phase && !(capturing && capturing->sky_pass &&
            Sky_Phase(current->phase))) return false;
        // Keep the actual post-cache order, float bits and alignment. No
        // prediction from current camera, mutable lights or dirty flags.
        std::byte payload[payload_size<T>]{};
        std::memcpy(payload,value,sizeof(*value));
        return Append(op,payload,sizeof payload);
    }
public:
    static inline thread_local bool enabled=false,resolve_states=false;
    // Prepare the complete transparent stream before applying any sky
    // register patches. Keep the encoded commands for a whole-group
    // fallback. No previous display or particle task is consulted here.
    class Sky {
        Sky_Run* first=nullptr;
        unsigned draws=0,ops=0,runs=0;
    public:
        sky_fetch::Catalogue uploads;
        unsigned Runs() const noexcept { return runs; }
        bool Seal(Tape& tape,unsigned expected_ops,unsigned expected_draws) noexcept {
            auto* tail=static_cast<Sky_Run*>(std::exchange(tape.sky_sorted,nullptr));
            if (expected_ops>2048 || expected_draws>expected_ops) return false;
            // This private index must follow physical playback order.
            // The tape's execution and destruction links never change.
            while (tail) {
                auto* run=tail;
                tail=run->prior_run;
                if (++runs>128 || !run->count || run->count>expected_ops-ops) return false;
                ops+=run->count;
                draws+=run->draw_count;
                run->prior_run=first;
                first=run;
            }
            if (ops!=expected_ops || draws!=expected_draws) return false;
            if (!ops) return true;
            auto** cursor=tape.Optional<const Op*>(ops);
            auto* output=draws ? tape.Optional<sky_fetch::Draw>(draws) : nullptr;
            if (!cursor || (draws && !output)) return false;
            for (auto* run=first;run;run=run->prior_run) {
                run->code=cursor;
                cursor+=run->count;
                if (run->draw_count) {
                    run->draws=output;
                    output+=run->draw_count;
                }
            }
            return true;
        }
        bool Compile(Tape::Result::Sky_Sorted& receipt) const noexcept {
            unsigned seen=0;
            sky_fetch::Cursor cursor{uploads};
            if (uploads.invalid) { receipt.fetch_error=sky_fetch::Cursor::Uploads; return false; }
            for (auto* run=first;run;run=run->prior_run)
                if (!run->Compile(cursor,seen)) {
                    receipt.fetch_error=cursor.error;
                    return false;
                }
            if (seen!=draws) return false;
            receipt.uploads=uploads.count;
            receipt.dynamic=cursor.dynamic;
            receipt.screen=cursor.screen;
            receipt.quads=cursor.quads;
            receipt.indexed=cursor.indexed;
            receipt.runs=runs;
            receipt.ops=ops;
            receipt.draws=draws;
            receipt.ready=true;
            return true;
        }
    };
    // Capture the background and composition draws outside sorted
    // buckets too. Do not elide any states in the outer scope. Nested
    // sorted buckets still have their own cuts and local state rules.
    struct Sky_Layer { bool active; };
    explicit Transparent_Pass(Sky_Layer layer) noexcept : phase(sky_layer) {
        if (layer.active && enabled && tape && tape->sky_pass && !outer) {
            tape->transparent=nullptr;
            current=this;
        }
    }
    struct Overlay { bool published; };
    static bool Can_Publish_Overlay() noexcept {
        return !current && enabled && independent_registers && capturing;
    }
    explicit Transparent_Pass(Overlay layer) noexcept : phase(hud) {
        if (layer.published && Can_Publish_Overlay()) {
            tape->transparent=nullptr;
            current=this;
        }
    }
    struct Sorted {};
    explicit Transparent_Pass(Sorted) noexcept : phase(0) {
        const bool active=tape && independent_registers && tape->tick_geometry && tape->tick_material &&
            (tape->Publishing_Assets() || tape->Endpoint_Assets() || tape->View_Assets());
        current=active ? this : outer;
        if (active) tape->transparent=nullptr;
    }
    explicit Transparent_Pass(unsigned pass) noexcept : phase(pass) {
        current=enabled && tape && (pass==8 || pass==11) ? this : nullptr;
        if (tape) tape->transparent=nullptr;
    }
    ~Transparent_Pass() {
        if (capturing && current==this) capturing->transparent=nullptr;
        current=outer;
    }
    Transparent_Pass(const Transparent_Pass&)=delete;
    Transparent_Pass& operator=(const Transparent_Pass&)=delete;
    static bool Material(const D3DMATERIAL9* value) noexcept {
        return Fixed({Kind::Material,0},value);
    }
    static bool Transform(D3DTRANSFORMSTATETYPE which,const D3DMATRIX* matrix) noexcept {
        const bool texture=which>=D3DTS_TEXTURE0 && which<=D3DTS_TEXTURE7 &&
            current && Sky_Phase(current->phase);
        if (!texture && which!=D3DTS_VIEW && which!=D3DTS_PROJECTION && which!=D3DTS_WORLD) return false;
        return Fixed({Kind::Transform,DWORD(which)},matrix);
    }
    static bool Light(DWORD index,const D3DLIGHT9* value) noexcept {
        return Fixed({Kind::Light,index},value);
    }
    static bool Light_Enable(DWORD index,BOOL enable) noexcept {
        return current && (!current->phase || (capturing && capturing->sky_pass && Sky_Phase(current->phase))) &&
            Append({Kind::LightEnable,index,std::bit_cast<DWORD>(enable)});
    }
    static bool Viewport(const D3DVIEWPORT9* viewport) noexcept {
        return current && Sky_Phase(current->phase) && Fixed({Kind::Viewport,0},viewport);
    }
    static bool Render(D3DRENDERSTATETYPE key,DWORD value) noexcept {
        return unsigned(key)<256 && Append({Kind::Render,DWORD(key),value});
    }
    static bool Sampler(DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value) noexcept {
        return stage<16 && unsigned(key)<14 && Append({Kind::Sampler,stage,DWORD(key),value});
    }
    static bool Stage(DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value) noexcept {
        return Append({Kind::Stage,stage,DWORD(key),value});
    }
    static bool Fvf(DWORD format) noexcept { return Append({Kind::Fvf,format}); }
    static bool Frequency(UINT stream,UINT value) noexcept { return Append({Kind::Frequency,stream,value}); }
    static bool Draw(D3DPRIMITIVETYPE type,UINT first,UINT count) noexcept {
        return Append({Kind::Primitive,DWORD(type),first,count});
    }
    static bool Indexed(D3DPRIMITIVETYPE type,INT base,UINT low,UINT size,UINT first,UINT count) noexcept {
        const UINT range[]={size,first,count};
        return Append({Kind::Indexed,DWORD(type),std::bit_cast<DWORD>(base),low},range,sizeof range);
    }
    static bool Constants(bool pixel,UINT first,const float* data,UINT n) noexcept {
        return data && n && n<=256 && Append({pixel ? Kind::PixelF : Kind::VertexF,first,n},data,16*n);
    }
    static bool Integers(bool pixel,UINT first,const int* data,UINT n) noexcept {
        return data && n && n<=256 && Append({pixel ? Kind::PixelI : Kind::VertexI,first,n},data,16*n);
    }
    static bool Booleans(bool pixel,UINT first,const BOOL* data,UINT n) noexcept {
        return data && n && n<=256 && Append({pixel ? Kind::PixelB : Kind::VertexB,first,n},data,4*n);
    }
    static bool Texture(DWORD stage,IDirect3DBaseTexture9* texture) noexcept {
        return Append({Kind::Texture,stage,texture});
    }
    static bool Declaration(IDirect3DVertexDeclaration9* declaration) noexcept {
        return Append({Kind::Declaration,0,declaration});
    }
    static bool Stream(UINT index,IDirect3DVertexBuffer9* data,UINT offset,UINT stride) noexcept {
        const UINT params[]={offset,stride};
        return Append({Kind::Stream,index,data},params,sizeof params);
    }
    static bool Indices(IDirect3DIndexBuffer9* indices) noexcept { return Append({Kind::Indices,0,indices}); }
    static bool Vertex(IDirect3DVertexShader9* shader) noexcept { return Append({Kind::VertexShader,0,shader}); }
    static bool Pixel(IDirect3DPixelShader9* shader) noexcept { return Append({Kind::PixelShader,0,shader}); }
};
}
