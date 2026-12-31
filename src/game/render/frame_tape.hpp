#pragma once
#include <d3d9.h>
#include "display_publication.hpp"
#include "motion_check.hpp"
#include "pass_bindings.hpp"
#include "vertex_registers.hpp"
#include "world_command_profile.hpp"
#include <chrono>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <xmmintrin.h>

namespace engine::graphics::mesh_world { struct Draw; struct Sky_Pass; struct Endpoint_Pass; }
namespace engine::graphics::frames {
namespace sky_fetch { struct Catalogue; }
inline long long Stamp() noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}
// Owner-only write leases for the existing radar and visibility texture
// update ABI. A new display sees the last closed version of these surfaces.
// Every writer first fences a pending reader, including resampled packets.
struct Display_Updates {
    const void* mapped[16]{};
    unsigned pending=0;
    unsigned long long version=0;
    bool failed=false;
    void Begin(const void* texture) noexcept {
        if (!texture || pending==16) { failed=true; return; }
        for (unsigned i=0;i<pending;++i)
            if (mapped[i]==texture) { failed=true; return; }
        mapped[pending++]=texture;
    }
    void End(const void* texture,HRESULT status) noexcept {
        for (unsigned i=0;i<pending;++i) if (mapped[i]==texture) {
            mapped[i]=mapped[--pending];
            if (FAILED(status)) failed=true;
            else ++version;
            return;
        }
    }
    bool Closed() const noexcept { return !failed && !pending; }
};
inline thread_local Display_Updates display_updates;
inline thread_local bool body_frames=false;

// One immutable packet owns all command closures and variable length inputs.
// Only the owner constructs/destroys a tape. The consumer may touch the
// command values, retained D3D references and declared output spans. A
// first-view register output becomes read-only at the worker join.
inline thread_local unsigned long long resource_revision=0,body_revision=0;
inline thread_local bool share_assets=false,independent_registers=false,tick_assets=false;
inline thread_local float sample_alpha=-1.f;

class Tape {
public:
    struct Playback;
    enum class Sky_Kind : unsigned char { Unknown, Mesh, Fixed, World, Upload, State };
private:
    friend class Transparent_Pass;
    struct Command {
        Command* next;
        HRESULT (*run)(Playback&,Command*,IDirect3DDevice9*) noexcept;
        void (*destroy)(Command*) noexcept;
        bool draw,begin,end,cleanup;
        bool track_vertex=false,sorted_state=false;
        Sky_Kind sky_kind:3=Sky_Kind::Unknown;
        bool phase_start:1=false,phase_end:1=false,world_draw:1=false,primary_only:1=false;
    };
    // A sorted state run can inherit only a contiguous prefix of a
    // pinned run. Its producer has already compared the op payloads.
    struct State_Run : Command {
        const std::byte* data;
        unsigned size,phase;
        bool resolve;
        unsigned inherited=0;
        const State_Run* prior=nullptr;
        bool Exact(const Command* other) const noexcept {
            return prior && prior==other && inherited && inherited==prior->size && !size;
        }
    };
    template<class F> struct Item : Command {
        F action;
        Item(bool draw,bool begin,bool end,bool cleanup,F fn) noexcept : Command{nullptr,
            [](Playback& out,Command* c,IDirect3DDevice9* real) noexcept -> HRESULT {
                auto& action=static_cast<Item*>(c)->action;
                if constexpr (std::is_invocable_r_v<HRESULT,F&,Playback&,IDirect3DDevice9*>)
                    return action(out,real);
                else return action(real);
            },
            [](Command* c) noexcept { static_cast<Item*>(c)->~Item(); },draw,begin,end,cleanup},
            action(std::move(fn)) {}
    };
    std::unique_ptr<std::byte[]> storage;
    std::shared_ptr<std::byte[]> optional_storage;
    Command* head=nullptr;
    Command* last=nullptr;
    // Only extend an uninterrupted typed pass at the exact tail. World
    // boundaries are cuts even when they do not emit a command.
    Command* transparent=nullptr;
    Command* sky_before=nullptr;
    Command* sky_sorted=nullptr; // Recorder-only head of this layer's typed runs.
    std::size_t limit=0;
    // The pointer is set only while executing admitted commands. Nested
    // tapes cut the outer run even if they return without drawing.
    inline static thread_local Vertex_Registers* active_vertex=nullptr;
    static void Invalidate_Vertex() noexcept {
        if (auto* file=std::exchange(active_vertex,nullptr)) file->Reset();
    }
public:
    struct Result {
        long long start=0,first=0,final=0,end=0;
        unsigned thread=0,errors=0;
        bool movie_written=false,body_applied=false;
        Vertex_Registers::Stats vs{};
        Pass_Bindings::Counts phase{},sampled_phase{};
        struct Blocks {
            unsigned compiled=0,capacity=0,submitted=0;
        } blocks;
        struct Programs {
            unsigned offered=0,missing=0,shape=0,empty=0,matched=0,submitted=0;
            unsigned states=0,calls=0,patches=0,meshes=0;
            long long first=0,last=0;
        } programs;
        struct Slots {
            unsigned planned=0,submitted=0,fixed=0,projected=0,failed=0,bytes=0;
            long long first=0,last=0,projected_first=0,projected_last=0,moving_first=0,moving_last=0;
            unsigned moved=0;
            bool pending=false,projection=false,motion=false;
            void Complete(long long at) noexcept {
                ++submitted;
                fixed+=!projection;
                projected+=projection;
                moved+=motion;
                if (!first) first=at;
                last=at;
                if (projection) {
                    if (!projected_first) projected_first=at;
                    projected_last=at;
                }
                if (motion) {
                    if (!moving_first) moving_first=at;
                    moving_last=at;
                }
                pending=false;
            }
        } slots;
        struct Rigid_Layouts {
            unsigned planned=0,exact=0,fallback=0,capacity=0;
            unsigned bound=0,submitted=0,failed=0;
            bool Complete() const noexcept { return planned==exact+fallback && bound==submitted+failed; }
        } rigid_layouts;
        struct Opaque {
            unsigned thread=0,sealed=0,offered=0,attempts=0,accepted=0,groups=0,tasks=0,sorted=0;
            unsigned busy=0,unsupported=0,late=0,invalid=0,changed=0,capacity=0,local=0,closed=0;
            unsigned phase=0,skin=0,material=0,technique=0,registry=0;
        } opaque;
        struct Section_Order {
            unsigned published=0,reused=0,changed=0,missing=0,tasks=0,direct=0,permuted=0,stale=0;
        } section_order;
        unsigned endpoint_orders=0;
        unsigned order_saved=0,order_reused=0,order_changed=0,order_missed=0;
        unsigned state_applied=0,state_borrowed=0,state_bytes=0,state_pins=0;
        unsigned pass_runs=0,pass_ops=0,pass_bytes=0,pass_draws=0,heat_draws=0,pass_reused=0;
        HRESULT failure=S_OK,lost=S_OK;
        unsigned long long cycles=0;
        struct Overlay {
            unsigned offered=0,planned=0,submitted=0,quads=0,groups=0;
            unsigned cold=0,capacity=0,unsafe=0,runs=0,recorded=0,applied=0;
            unsigned draws=0,rendered=0,fallback=0,fans=0;
            long long first=0,last=0;
        } overlay;
        unsigned samples=0,quads=0,interpolated=0,billboards=0;
        unsigned retimed_worlds=0,retimed_quads=0;
        unsigned shared_uploads=0,shared_bytes=0,shared_quads=0;
        struct Skin {
            unsigned attempts=0,unbound=0,layout=0,overwritten=0,capacity=0,recorded=0;
            unsigned draws=0,bones=0,unique=0,replayed=0,roots=0,root_only=0;
            unsigned grouped=0,compiled=0,submitted=0,repeated=0,exhausted=0;
            long long worker_first=0,worker_last=0;
            long long first=0,last=0;
        } skin;
        unsigned asset_bindings=0,asset_draws=0,tick_bindings=0,tick_draws=0;
        unsigned sky_bindings=0,sky_submitted=0,sky_fixed=0;
        unsigned sky_planned=0,sky_compiled=0,sky_status=0;
        struct Sky_Sorted {
            unsigned runs=0,ops=0,draws=0,issued=0,submitted=0;
            unsigned uploads=0,completed=0,dynamic=0,screen=0,quads=0,indexed=0,fetch_error=0;
            unsigned steps=0,executed=0,transforms=0;
            long long first=0,last=0;
            bool ready=false;
        } sky_sorted;
        unsigned sky_projected=0,sky_relative=0,sky_fallback=0;
        long long sky_first=0,sky_last=0,sky_begin=0,sky_end=0;
        unsigned view_meshes=0,view_poses=0,view_moved=0;
        struct Fresh {
            struct Objects {
                unsigned complete=0,phase=0,matrices=0,affine=0,eyes=0,lights=0,triples=0;
                unsigned dynamic=0,retained=0,unsupported=0,unresolved=0;
                long long first=0,last=0;
            } objects;
            unsigned planned=0,compiled=0,submitted=0,layout=0,identity=0,capacity=0;
            long long begin=0,end=0,first=0,last=0;
        } fresh;
        unsigned pose_draws=0,pose_endpoints=0;
        unsigned deferred_sources=0,cached_sources=0,source_draws=0;
        unsigned object_outputs=0,object_draws=0;
        long long projected_at=0;
        unsigned projected_planned=0,projected_submitted=0,projected_exact=0,projected_moved=0,projected_fallback=0;
        struct Admission {
            unsigned moving=0,private_mesh=0,unsealed=0,program=0,semantics=0;
            unsigned layout=0,pose=0,clip=0,object=0,registers=0,capacity=0;
        } admission;
        struct Shader_Channels {
            unsigned planned=0,exact=0,fallback=0,matrices=0,eyes=0,lights=0;
            unsigned translated=0,moved=0,retimed=0;
            bool Complete() const noexcept { return planned==exact+fallback; }
        } channels;
        struct Packed_Channels {
            unsigned planned=0,submitted=0,moved=0,failed=0,capacity=0,native=0,static_bytes=0;
            long long first=0;
        } compact;
        struct Source_Resolution {
            unsigned pose=0,clip=0,object=0,registers=0,native=0,packed=0;
        } source_resolution;
        long long independent_at=0;
        unsigned independent_expected=0,independent_draws=0,independent_views=0,independent_moved=0;
        unsigned mapped_draws=0,mapped_expected=0;
        unsigned mapped_samples=0,mapped_retimed=0;
        unsigned mapped_view_expected=0,mapped_view_draws=0,mapped_view_moved=0,mapped_view_fallback=0;
        unsigned mapped_candidates=0,mapped_unmatched=0,mapped_rejected=0,mapped_capacity=0;
        unsigned long long endpoint_id=0;
        bool paid_endpoint=false;
        unsigned world_draws=0,world_rejected=0,tick_worlds=0,sky_draws=0,derived_worlds=0,attachment_draws=0,clip_draws=0;
    };
    inline static thread_local Result* executing=nullptr;
    template<class Device>
    static HRESULT Upload_Vertex(Device* device,unsigned first,const float* data,unsigned count) noexcept {
        if (active_vertex && sample_alpha<0)
            return active_vertex->Upload(device,first,data,count,executing->vs);
        if (active_vertex) Invalidate_Vertex();
        return device->SetVertexShaderConstantF(first,data,count);
    }
    // A second submission owns its own results and timestamps. Source
    // commands are read-only and remain pinned through the second GPU event.
    struct Pass_Totals {
        unsigned ops=0,draws=0,capacity=0,states=0,state_fallback=0;
        void Include(const Pass_Totals& p) noexcept {
            ops+=p.ops;
            draws+=p.draws;
            capacity+=p.capacity;
            states+=p.states;
            state_fallback+=p.state_fallback;
        }
    } packed;
    struct Range {
        Command *before=nullptr,*through=nullptr;
        unsigned draws=0,meshes=0,other=0,count=0;
        float alpha=0;
        Pass_Totals packed;
    } world;
    std::optional<World_Command_Profile> world_commands;
    // An additional presentation covers everything between BeginScene and
    // EndScene. Only the primary execution creates caches and entry states.
    struct Body {
        Range range{};
        Display_Publication display;
        unsigned long long resources=0,buffers=0,input=0;
        unsigned uploads=0,prefix=0,suffix=0;
        bool open=false,sampled=false;
        const char* veto=nullptr;
    } body;
    void Start_Body(unsigned long long input) noexcept {
        transparent=nullptr;
        body.open=true;
        body.range.before=last;
        body.range.count=count;
        body.resources=resource_revision;
        body.buffers=body_revision;
        body.input=input;
    }
    void Close_Body() noexcept {
        if (!body.open) return;
        transparent=nullptr;
        body.open=false;
        auto& range=body.range;
        range.through=last;
        range.count=count-range.count;
        range.draws=draws;
        range.meshes=meshes;
        range.other=legacy_meshes;
        range.packed=packed;
        range.alpha=world.alpha;
        body.suffix=draws-body.prefix-world.draws;
    }
    bool offer=false,uploaded=false;
    const char* rejected=nullptr;
    Tape* source=nullptr;
    // A fresh view can borrow immutable resources from one earlier tape.
    // It has its own visibility, draw order, camera, state and completion.
    Tape* view_source=nullptr;
    bool view_open=false;
    // Single-use endpoint pages belong to this display only. Close ACT
    // lookups after task drainage, keep the pins until the GPU retires.
    // Only ACT uses this receipt. It conveys no commands, pixels or
    // ownership of a previous display, even if that slot has retired.
    struct Movie_Receipt {
        std::weak_ptr<void> geometry,material;
        IDirect3DDevice9* device=nullptr;
        unsigned long long generation=0,serial=0,revision=0,sequence=0;
        unsigned frame=0;
        std::weak_ptr<const void> sky,sky_values;
        bool Matches(const Tape& dest,unsigned long long paid,unsigned long long before,
                     const std::shared_ptr<void>& mesh,const std::shared_ptr<void>& values) const noexcept {
            if (!serial || serial+1!=dest.serial || !dest.serial || frame!=dest.frame ||
                generation!=dest.generation || device!=dest.device || !sequence || sequence!=paid ||
                !revision || revision!=resource_revision || before+1!=revision) return false;
            const auto same=[](const auto& weak,const auto& page) {
                return page && !weak.owner_before(page) && !page.owner_before(weak) && weak.lock()==page;
            };
            return same(geometry,mesh) && same(material,values);
        }
    } previous_movie;
    Command* movie_command=nullptr;
    std::weak_ptr<const void> movie_sky_values;
    unsigned long long paid_sequence=0;
    // The caller just appended the owned upload and checked the target
    // against every pinned texture in the paid material catalogue.
    void Movie_Write(bool disjoint,bool sky_disjoint=false) noexcept {
        movie_command=disjoint && !movie_command && paid_sequence && revision==resource_revision &&
            display_updates.Closed() && begins==1 && !ends && !source && !view_source && !offer &&
            !endpoint_only && !rejected && world.before && world.through && last!=world.through &&
            tick_geometry && tick_material ? last : nullptr;
        movie_sky_values.reset();
        if (movie_command && sky_disjoint && sky_geometry) movie_sky_values=sky_material;
        ++resource_revision;
    }
    bool endpoint_only=false,endpoint_open=false;
    bool Endpoint_Assets() const noexcept {
        return share_assets && endpoint_only && endpoint_open && tick_geometry && tick_material &&
            !offer && !source && !view_source && !world.before && !rejected &&
            revision==resource_revision && display_updates.Closed();
    }
    void Close_Endpoint(unsigned long long owner) noexcept {
        if (serial==owner) endpoint_open=false;
    }
    // One bounded immutable table per asset kind on an offered world.
    // The ACT extraction also owns its page until task cleanup, including
    // any synchronous prefix flush inside a native material callback.
    std::shared_ptr<void> geometry_page,material_page;
    std::shared_ptr<void> tick_geometry,tick_material,effect_order;
    // Independent from the retained RTS range. Commands can share the
    // simple scene's immutable pins until this exact tape is retired.
    std::shared_ptr<const void> sky_geometry,sky_material;
    // Recorder-only state. Unknown vertex state never proves fixed function.
    const void* sky_transform=nullptr;
    mesh_world::Endpoint_Pass* endpoint_pass=nullptr;
    mesh_world::Sky_Pass* sky_pass=nullptr;
    sky_fetch::Catalogue* sky_uploads=nullptr;
    bool sky_collecting=false,sky_claimed=false;
    bool fixed_vertex=false;
    std::shared_ptr<const void> section_plan;
    unsigned section_mask=0;
    void* state_index=nullptr;
    struct Phase_Block;
    struct Phase_Library {
        const Phase_Block* passes[12]{};
        unsigned seen=0;
    } library;
    const Phase_Block* Program(unsigned pass) const noexcept;
    bool Publishing_Assets() const noexcept {
        return share_assets && !endpoint_only && offer && !rejected && !source && !view_source &&
            revision==resource_revision && display_updates.Closed();
    }
    const Tape* View_Assets() const noexcept {
        const auto* old=view_source;
        if (!share_assets || endpoint_only || !view_open || !old || old->endpoint_only || source || old->source || old->view_source ||
            old->rejected || old->offer || old->generation!=generation || old->frame!=frame ||
            old->serial+1!=serial || old->device!=device || old->revision!=resource_revision ||
            !display_updates.Closed()) return nullptr;
        return old;
    }
    const void* visibility=nullptr;
    // Only the frozen visibility slice is readable through this alias.
    // Clear detaches a still-pinned arena before resetting the bump cursor.
    std::shared_ptr<const void> Pin_Visibility() const noexcept {
        if (!visibility || !optional_storage) return {};
        return {optional_storage,visibility};
    }
    void *upload_index=nullptr,*mesh_index=nullptr,*view_camera=nullptr,*pose_camera=nullptr;
    // Per-destination accounting only. Reusing the same source range twice
    // transfers twice the bytes, but pins only one copy of that payload.
    struct Borrowed_Geometry {
        std::uint64_t seen[2]{};
        unsigned uploads=0,bytes=0,unique=0,quads=0;
        void Record(unsigned slot,unsigned size,unsigned count) noexcept {
            auto& word=seen[slot/64];
            const auto bit=std::uint64_t{1}<<(slot%64);
            if (!(word&bit)) unique+=size;
            word|=bit;
            ++uploads;
            bytes+=size;
            quads+=count;
        }
    } borrowed;
    unsigned long long sampled_serial=0,revision=0;
    std::size_t world_bytes=0,world_optional=0,world_upload=0;
    void Reject_Reuse(const char* reason) noexcept {
        if (offer && !rejected) rejected=reason;
    }
    void Start_World(float alpha) noexcept {
        transparent=nullptr;
        if (body.open) body.prefix=draws;
        world={last,nullptr,draws,meshes,legacy_meshes,count,alpha};
        world.packed=packed;
        offer=true;
        revision=resource_revision;
        world_bytes=used;
        world_optional=optional_used;
        world_upload=adopted;
    }
    void Close_World() noexcept {
        offer=false;
        transparent=nullptr;
        world.through=last;
        world_bytes=used-world_bytes;
        world_optional=optional_used-world_optional;
        world_upload=adopted-world_upload;
        world.draws=draws-world.draws;
        world.meshes=meshes-world.meshes;
        world.other=legacy_meshes-world.other;
        world.count=count-world.count;
        world.packed={packed.ops-world.packed.ops,packed.draws-world.packed.draws,
                      packed.capacity-world.packed.capacity,packed.states-world.packed.states,
                      packed.state_fallback-world.packed.state_fallback};
    }
    lasers::View scene_view{};
    unsigned long long view_identity=0,view_epoch=0;
    unsigned begins=0,ends=0,meshes=0,legacy_meshes=0;
    bool malformed=false;
    unsigned count=0,draws=0,controls=0,frame=0,producer=0;
    std::size_t used=0,adopted=0,optional_used=0;
    unsigned long long serial=0,generation=0;
    long long queued=0,baseline=0;
    IDirect3DDevice9* device=nullptr; // lifetime pinned by the owner until drain
    // Keep receipt storage separate from the producer header. Neither
    // submission nor a retained range needs that header to stay readable.
    Result result{};
    // Instrument only successful calls, never a gap between state changes.
    long long completed[8192];
    // Aligned by actual successful command index. Zero for any draw
    // except a one-use mesh reconstructed at the simulation endpoint.
    unsigned long long endpoint_ids[8192];
    std::uint8_t paid_endpoints[8192];
    // Numeric draw receipts only. The owner projects these after joining,
    // using the exact camera of the source range. Never read a live camera.
    struct Receipt { unsigned long long id; long long at; float xyz[3]; };
    Receipt receipts[2048];
    unsigned points=0;
    // Transform descriptors are optional. An unusually large visible set
    // must not force an otherwise complete scene to flush a prefix.
    template<class T> T* Optional(unsigned count=1) noexcept {
        static_assert(alignof(T)<=16 && std::is_trivially_destructible_v<T>);
        constexpr std::size_t capacity=1024*1024;
        auto at=(optional_used+15)&~std::size_t(15);
        if (!count || at>capacity || count>(capacity-at)/sizeof(T)) return nullptr;
        if (!optional_storage) {
            try { optional_storage=std::make_shared_for_overwrite<std::byte[]>(capacity); }
            catch (const std::bad_alloc&) { return nullptr; }
        }
        if (!optional_storage) return nullptr;
        auto* value=::new(optional_storage.get()+at) T[count]{};
        optional_used=at+sizeof(T)*count;
        return value;
    }
    // Independently bound owned large uploads. Their closures, COM pins,
    // range tables and small uploads must still fit in the command arena.
    bool Admit_Upload(std::size_t bytes) noexcept {
        if (!bytes || bytes>limit-adopted) return false;
        adopted+=bytes;
        return true;
    }
    // Leave all links intact until a complete closed interval is proven.
    // A device barrier can execute any prefix during a native callback.
    class Phase {
        Tape* tape;
        unsigned expected,index,position=0,meshes=0;
        bool unsupported=false;
        Command *start=nullptr,*finish=nullptr;
        char reason[48]{};
        unsigned long long serial=0,generation=0;
        Command* before=nullptr;
        bool nested=false;
        inline static thread_local Phase* open=nullptr;
        Phase* parent=nullptr;
    public:
        // Match the physical ordered command slot, independent of
        // logical op count. A sorted run can hold many state writes.
        static const Command* Prior(const Tape& t) noexcept;
        // The tag is set by Store from the actual closure type. Tracking
        // vertex bindings alone does not distinguish skin or mapped draws.
        static const mesh_world::Draw* World_Draw(const Tape& t) noexcept;
        static void Advance(const Tape& t) noexcept {
            if (!open || open->tape!=&t || open->serial!=t.serial) return;
            ++open->position;
            open->meshes+=t.last->track_vertex;
            open->unsupported|=!t.last->track_vertex && !t.last->sorted_state;
        }
        static void Unsupported(const Tape& t,const char* method) noexcept {
            if (!open || open->tape!=&t || open->serial!=t.serial || open->reason[0]) return;
            // ACT-only rejection detail. Never store borrowed strings on a tape.
            for (unsigned i=0;i+1<sizeof open->reason && method[i];++i)
                open->reason[i]=method[i];
        }
        Phase(Tape* t,unsigned count,unsigned pass=0) noexcept : tape(t),expected(count),index(pass) {
            if (!t || !independent_registers || !t->tick_geometry || !t->tick_material) {
                tape=nullptr;
                return;
            }
            serial=t->serial;
            generation=t->generation;
            before=t->last;
            start=t->world.before;
            finish=t->world.through;
            t->transparent=nullptr;
            parent=std::exchange(open,this);
            if (parent) nested=parent->nested=true;
        }
        Phase(const Phase&)=delete;
        Phase& operator=(const Phase&)=delete;
        ~Phase() { if (open==this) open=parent; }
        bool Close() noexcept;
    };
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
        head=last=transparent=sky_sorted=sky_before=nullptr;
        count=draws=begins=ends=meshes=legacy_meshes=0;
        world={};
        world_commands.reset();
        body={};
        packed={};
        offer=uploaded=false;
        source=view_source=nullptr;
        effect_order.reset();
        section_plan.reset();
        section_mask=0;
        state_index=nullptr;
        library={};
        sky_geometry.reset();
        sky_material.reset();
        sky_transform=nullptr;
        endpoint_pass=nullptr;
        sky_pass=nullptr;
        sky_uploads=nullptr;
        sky_collecting=sky_claimed=false;
        fixed_vertex=false;
        tick_geometry.reset();
        tick_material.reset();
        geometry_page.reset();
        material_page.reset();
        previous_movie={};
        movie_command=nullptr;
        movie_sky_values.reset();
        paid_sequence=0;
        view_open=endpoint_open=endpoint_only=false;
        borrowed={};
        visibility=nullptr;
        if (optional_storage.use_count()>1) optional_storage.reset();
        upload_index=mesh_index=view_camera=pose_camera=nullptr;
        sampled_serial=0;
        rejected=nullptr;
        malformed=false;
        used=adopted=optional_used=0;
        points=0;
        view_identity=view_epoch=0;
        result={};
        device=nullptr;
    }
    bool Last_Reservation(const void* data,std::size_t bytes) const noexcept {
        return storage && bytes<=used && data==storage.get()+(used-bytes);
    }
    void* Space(std::size_t bytes) noexcept {
        const auto at=(used+15u)&~std::size_t(15);
        if (!storage || at>limit || bytes>limit-at) return nullptr;
        used=at+bytes;
        return storage.get()+at;
    }
private:
    // Account for each physical slot once, after the final type is known.
    // Extending a typed state run never appends another slot.
    void Append_Command(Command* item) noexcept {
        if (last) last->next=item;
        else head=item;
        last=item;
        transparent=nullptr;
        Phase::Advance(*this);
    }
public:
    template<class Fn> auto* Store(const char* method,Fn&& fn) noexcept {
        using F=std::decay_t<Fn>;
        static_assert(alignof(Item<F>)<=16);
        auto* mem=Space(sizeof(Item<F>));
        if (!mem) return static_cast<F*>(nullptr);
        const bool draw=!std::strncmp(method,"Draw",4);
        const bool begin=!std::strcmp(method,"BeginScene"),end=!std::strcmp(method,"EndScene");
        const bool cleanup=ends && (!std::strcmp(method,"SetRenderTarget") || !std::strcmp(method,"SetDepthStencilSurface"));
        if ((begin && begins!=ends) || ((end || draw) && begins!=ends+1)) malformed=true;
        begins+=begin;
        ends+=end;
        auto* item=::new(mem) Item<F>(draw,begin,end,cleanup,std::forward<Fn>(fn));
        ++count;
        draws+=draw;
        const bool mesh=draw && !std::strcmp(method,"DrawMesh");
        meshes+=mesh;
        // Snapshot the opt-in on ACT. A tape can acquire a paid lease
        // partway through recording, after an unrelated scene or overlay.
        item->track_vertex=mesh && independent_registers && tick_geometry;
        item->world_draw=item->track_vertex && std::is_same_v<F,mesh_world::Draw>;
        if constexpr (requires { F::sky_command; }) item->sky_kind=F::sky_command;
        else if (sky_pass) {
            static thread_local unsigned reported=0;
            if (reported<2) {
                ++reported;
                std::fprintf(stderr,"Fork untyped sky serial=%llu method=%s\n",serial,method);
            }
        }
        Append_Command(item);
        if (world_commands && world_commands->recording) {
            // Admit_Upload precedes fallible reservations. Count only the
            // allocation actually owned by a committed upload closure.
            bool external=false;
            if constexpr (requires { F::sky_command; item->action.adopted.get(); })
                external=F::sky_command==Sky_Kind::Upload && item->action.adopted.get()!=nullptr;
            world_commands->Record(method,draw,mesh,external);
        }
        if (!item->track_vertex) Phase::Unsupported(*this,method);
        return &item->action;
    }
    template<class Fn> bool Push(const char* method,Fn&& fn) noexcept {
        return Store(method,std::forward<Fn>(fn))!=nullptr;
    }
    template<class Fn> bool Primary(const char* method,Fn&& fn) noexcept {
        return Store_Primary(method,std::forward<Fn>(fn))!=nullptr;
    }
    template<class Fn> auto* Store_Primary(const char* method,Fn&& fn) noexcept {
        auto* payload=Store(method,std::forward<Fn>(fn));
        if (payload) last->primary_only=true;
        return payload;
    }
    // Freeze both cursors before submission. Neither the source header
    // nor its device query is needed to walk the retained commands.
    struct Slice {
        Command *first=nullptr,*last=nullptr,*world_first=nullptr,*world_last=nullptr;
        IDirect3DDevice9* device=nullptr;
        unsigned long long generation=0,serial=0;
        unsigned frame=0,controls=0,draws=0;
        float original=0;
        bool whole=false;
    };
    Slice Freeze(bool whole) const noexcept;
    // This is the entire mailbox payload. The owner retains the arena,
    // GPU fence, source pin and publication indices. Only receipt storage
    // and explicit command outputs may be written until the consumer joins.
    struct Playback {
        Command* head;
        Command* movie_command;
        IDirect3DDevice9* device;
        unsigned long long generation,serial;
        unsigned frame,controls;
        Result& result;
        decltype(Tape::completed)& completed;
        decltype(Tape::endpoint_ids)& endpoint_ids;
        decltype(Tape::paid_endpoints)& paid_endpoints;
        decltype(Tape::receipts)& receipts;
        unsigned& points;
        static bool In_Range() noexcept;
        void Execute() noexcept;
        HRESULT Resample(const Slice& range,float alpha) noexcept;
        void Observe(unsigned long long id,const float* rows,long long at) const noexcept {
            if (points<2048) receipts[points++]={id,at,{rows[3],rows[7],rows[11]}};
        }
        void Note_Draw(HRESULT hr) noexcept {
            result.final=Stamp();
            // Attribute the same successful return to every observer. A tick
            // boundary can occur even between two consecutive clock reads.
            if (result.slots.pending) {
                if (SUCCEEDED(hr)) result.slots.Complete(result.final);
                else result.slots.pending=false;
            }
            if (SUCCEEDED(hr) && result.samples<sizeof(completed)/sizeof(*completed)) {
                endpoint_ids[result.samples]=result.endpoint_id;
                // Attribute a return to a closed phase at the actual call,
                // never by timing it between two possibly disjoint blocks.
                const auto* pass=Pass_Bindings::active;
                paid_endpoints[result.samples]=!result.paid_endpoint ? 0 :
                    pass && pass->stats==&result.phase ? 2 : 1;
                completed[result.samples++]=result.final;
            }
            result.endpoint_id=0;
            result.paid_endpoint=false;
        }
    };
    Playback Commands() noexcept {
        return {head,movie_command,device,generation,serial,frame,controls,result,
                completed,endpoint_ids,paid_endpoints,receipts,points};
    }
    void Note_Draw(HRESULT hr) noexcept { Commands().Note_Draw(hr); }
    HRESULT Resample(const Tape& previous,float alpha,bool whole=false) noexcept;
    // A nested device submission owns its receipts even if the caller
    // is replaying a range into a different destination.
    struct Sample_Scope {
        Playback* outer;
        Result* output;
        float alpha;
        Sample_Scope() noexcept;
        ~Sample_Scope();
    };
    // A closed opaque bucket replaces its entire linked interval. Children
    // stay at stable addresses for the pinned mesh and state dictionaries.
    // This block alone owns their destruction, even on a failed submission.
    struct Phase_Block : Command {
        // Only a primary publisher reserves an index. Graphics fills
        // it as each child is submitted. Readers require the completed
        // submission and worker join. A view needs no writable table.
        Command* owned;
        Command** steps;
        const Phase_Block* program;
        unsigned length;
        bool Match(Result::Programs& receipt) const noexcept {
            if (!program) return false;
            // Validate every slot before substituting even one state.
            // A shortened run or changed suffix remains a local command.
            auto* c=owned;
            bool shared=false;
            if (program->length!=length) { ++receipt.shape; return false; }
            for (unsigned i=0;i<length;++i,c=c->next) {
                const auto* old=program->steps[i];
                if (!old || c->track_vertex!=old->track_vertex || c->sorted_state!=old->sorted_state) {
                    ++receipt.shape;
                    return false;
                }
                if (c->sorted_state && static_cast<const State_Run*>(c)->Exact(old)) shared=true;
            }
            if (!shared) { ++receipt.empty; return false; }
            ++receipt.matched;
            return true;
        }
        static void Release(Command* command) noexcept {
            auto& block=*static_cast<Phase_Block*>(command);
            for (auto* child=block.owned;child;) {
                auto* next=child->next;
                child->destroy(child);
                child=next;
            }
            block.~Phase_Block();
        }
        static HRESULT Run(Playback& out,Command* command,IDirect3DDevice9* real) noexcept {
            const auto& block=*static_cast<const Phase_Block*>(command);
            const bool sampled=Playback::In_Range();
            auto& stats=out.result;
            // Retimed uploads restore physical registers outside the file.
            // Only a primary submission can use the enclosing vertex cache.
            auto* file=sampled ? nullptr : active_vertex;
            Pass_Bindings bindings;
            bindings.Begin(sampled ? stats.sampled_phase : stats.phase);
            HRESULT hr=S_OK;
            auto& receipt=stats.programs;
            const auto initial=bindings.stats->states;
            unsigned inherited=0,calls=0,draws=0;
            long long first=0,last=0;
            const bool matched=block.Match(receipt);
            auto* local=block.owned;
            for (unsigned i=0;i<block.length;++i,local=local->next) {
                if (block.steps && !sampled) block.steps[i]=local;
                const bool from_program=matched && local->sorted_state &&
                    static_cast<const State_Run*>(local)->Exact(block.program->steps[i]);
                auto* child=from_program ? block.program->steps[i] : local;
                bindings.from_program=from_program;
                if (child->track_vertex) {
                    active_vertex=file;
                    if (!stats.first) stats.first=Stamp();
                } else Invalidate_Vertex();
                const auto before=bindings.stats->states;
                const auto skipped=bindings.stats->inherited;
                hr=child->run(out,child,real);
                if (from_program && SUCCEEDED(hr)) {
                    const auto n=bindings.stats->states-before;
                    inherited+=n;
                    calls+=n-(bindings.stats->inherited-skipped);
                }
                if (child->track_vertex) {
                    out.Note_Draw(hr);
                    if (SUCCEEDED(hr)) {
                        auto& phase=*bindings.stats;
                        phase.last=stats.final;
                        if (!phase.first) phase.first=phase.last;
                        if (matched) {
                            ++draws;
                            last=phase.last;
                            if (!first) first=last;
                        }
                    }
                }
                if (FAILED(hr)) break;
            }
            Pass_Bindings::active=nullptr;
            if (SUCCEEDED(hr)) {
                ++bindings.stats->ended;
                if (!sampled) ++stats.blocks.submitted;
                if (matched) {
                    ++receipt.submitted;
                    receipt.states+=inherited;
                    receipt.calls+=calls;
                    receipt.patches+=bindings.stats->states-initial-inherited;
                    receipt.meshes+=draws;
                    if (!receipt.first) receipt.first=first;
                    receipt.last=last;
                }
            }
            return hr;
        }
    };
    // A single physical dispatch owns the children between PrepareSky
    // and the end of the queue. They keep their original links for failure
    // playback and destruction. No caller visits the detached tail twice.
    struct Sky_Block : Command {
        Command* owned;
        Command** steps;
        unsigned length,transforms;
        static void Release(Command* node) noexcept {
            auto& block=*static_cast<Sky_Block*>(node);
            for (auto* c=block.owned;c;) {
                auto* following=c->next;
                c->destroy(c);
                c=following;
            }
            block.~Sky_Block();
        }
        static HRESULT Run(Playback& out,Command* node,IDirect3DDevice9* real) noexcept {
            const auto& block=*static_cast<const Sky_Block*>(node);
            auto& stats=out.result;
            auto& stream=stats.sky_sorted;
            const bool ready=stream.ready && !Playback::In_Range();
            if (ready) {
                stream.steps=block.length;
                stream.transforms=block.transforms;
            }
            // Sky does not share the world register cache. The first
            // graphics submission binds its own pinned geometry.
            auto* original=block.owned;
            for (unsigned i=0;i<block.length;++i) {
                auto* child=ready ? block.steps[i] : original;
                if (child->draw && !stats.first) stats.first=Stamp();
                const auto hr=child->run(out,child,real);
                if (child->draw) out.Note_Draw(hr);
                if (FAILED(hr)) return hr;
                if (ready) ++stream.executed;
                else original=original->next;
            }
            if (ready && (stream.completed!=stream.uploads || stream.issued!=stream.runs ||
                          stream.submitted!=stream.draws)) return D3DERR_INVALIDCALL;
            return S_OK;
        }
    };
    void Begin_Sky_Block() noexcept { sky_before=last; }
    bool Close_Sky_Block(unsigned programs,unsigned fixed,unsigned uploads,unsigned runs,bool& capacity) noexcept {
        auto* before=std::exchange(sky_before,nullptr);
        if (!before || !before->primary_only || !before->next || !last || last->next) return false;
        unsigned n=0,meshed=0,static_meshes=0,writes=0,states=0,transforms=0;
        for (auto* c=before->next;c;c=c->next) {
            if (++n>256 || c->primary_only || c->begin || c->end || c->phase_start || c->phase_end ||
                c->cleanup || c==movie_command || c->sorted_state || (c==last)!=(!c->next) ||
                c->draw!=(c->sky_kind==Sky_Kind::Mesh || c->sky_kind==Sky_Kind::Fixed)) return false;
            switch (c->sky_kind) {
            case Sky_Kind::Mesh: ++meshed; break;
            case Sky_Kind::Fixed: ++static_meshes; break;
            case Sky_Kind::World: ++transforms; break;
            case Sky_Kind::Upload: ++writes; break;
            case Sky_Kind::State: ++states; break;
            default: return false;
            }
        }
        if (programs!=meshed || static_meshes!=fixed || writes!=uploads || states!=runs ||
            transforms<fixed || transforms>32) return false;
        const auto saved=optional_used;
        auto* block=Optional<Sky_Block>();
        auto** steps=block ? Optional<Command*>(n) : nullptr;
        if (!steps) {
            optional_used=saved;
            capacity=true;
            return false;
        }
        unsigned i=0;
        for (auto* c=before->next;c;c=c->next) steps[i++]=c;
        block->owned=before->next;
        block->steps=steps;
        block->length=n;
        block->transforms=transforms;
        block->run=Sky_Block::Run;
        block->destroy=Sky_Block::Release;
        before->next=last=block;
        transparent=nullptr;
        return true;
    }
    void Execute() noexcept { Commands().Execute(); }
};
static_assert(std::is_trivially_copyable_v<Tape::Playback> && sizeof(Tape::Playback)<=128);
inline void Tape::Playback::Execute() noexcept {
    Sample_Scope standalone;
    auto saved=_mm_getcsr();
    _mm_setcsr(controls);
    result.thread=GetCurrentThreadId();
    ULONG64 before=0,after=0;
    QueryThreadCycleTime(GetCurrentThread(),&before);
    result.start=Stamp();
    auto* outer=std::exchange(executing,&result);
    Invalidate_Vertex();
    Vertex_Registers file; // Per execution, never inherited across generations.
    auto* previous=Pass_Bindings::active;
    Pass_Bindings::Interrupt();
    Pass_Bindings bindings;
    bool open=false;
    for (auto* c=head;c;c=c->next) {
        if (result.errors && !c->cleanup && !(c->end && open)) continue;
        if (c->draw && !result.first) result.first=Stamp();
        if ((c->track_vertex || c->run==Phase_Block::Run) && !outer && sample_alpha<0) active_vertex=&file;
        else if (active_vertex) Invalidate_Vertex();
        if (c->phase_start) bindings.Begin(result.phase);
        const auto hr=c->run(*this,c,device);
        if (c==movie_command) result.movie_written=hr==S_OK;
        if (Pass_Bindings::active && c->track_vertex && SUCCEEDED(hr)) {
            auto& p=result.phase;
            p.last=Stamp();
            if (!p.first) p.first=p.last;
        }
        if (FAILED(hr) || c->phase_end) {
            if (c->phase_end && SUCCEEDED(hr)) ++result.phase.ended;
            Pass_Bindings::active=nullptr;
        }
        if (FAILED(hr)) Invalidate_Vertex();
        if (c->draw) Note_Draw(hr);
        if (c->begin) open=SUCCEEDED(hr);
        if (c->end) open=false;
        if (hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET) result.lost=hr;
        if (FAILED(hr) && !result.errors++) result.failure=hr;
    }
    active_vertex=nullptr;
    Pass_Bindings::active=previous;
    executing=outer;
    result.end=Stamp();
    if (before && QueryThreadCycleTime(GetCurrentThread(),&after) && after>=before) result.cycles=after-before;
    _mm_setcsr(saved);
}
inline thread_local Tape::Playback* sampling=nullptr;
inline bool Tape::Playback::In_Range() noexcept { return sampling!=nullptr; }
inline void Observe_Retimed(unsigned long long id,const float* rows,long long at) noexcept {
    if (sampling) sampling->Observe(id,rows,at);
}
inline thread_local Tape::Result* sample_result=nullptr;
inline Tape::Sample_Scope::Sample_Scope() noexcept :
    outer(std::exchange(sampling,nullptr)),output(std::exchange(sample_result,nullptr)),
    alpha(std::exchange(sample_alpha,-1.f)) {}
inline Tape::Sample_Scope::~Sample_Scope() {
    sampling=outer;
    sample_result=output;
    sample_alpha=alpha;
}
inline Tape::Slice Tape::Freeze(bool whole) const noexcept {
    const auto& range=whole ? body.range : world;
    if (source || view_source || endpoint_only || !range.before || !range.through || !range.draws ||
        (whole && (body.open || body.veto || body.sampled || !world.before ||
                   !world.through || !world.draws || !body.suffix ||
                   range.draws!=draws || range.draws!=result.samples))) return {};
    return {range.before->next,range.through,whole ? world.before->next : nullptr,
            whole ? world.through : nullptr,device,generation,serial,frame,controls,range.draws,range.alpha,whole};
}
inline HRESULT Tape::Resample(const Tape& previous,float alpha,bool whole) noexcept {
    return Commands().Resample(previous.Freeze(whole),alpha);
}
inline HRESULT Tape::Playback::Resample(const Slice& range,float alpha) noexcept {
    // Retimed draws can issue direct register restores outside Submit_View.
    // Keep the entire resample, including failure cleanup, untracked.
    Invalidate_Vertex();
    const bool whole=range.whole;
    if (sample_result || !range.first || !range.last || !range.draws ||
        (whole && (!range.world_first || !range.world_last || range.serial+1!=serial)) ||
        range.device!=device || range.generation!=generation || range.frame!=frame ||
        ((range.controls^controls)&~63u) ||
        !(range.original>=0 && alpha>range.original && alpha<=1)) return D3DERR_INVALIDCALL;
    // Retimed samples retain the original device calls.
    auto* previous_pass=Pass_Bindings::active;
    Pass_Bindings::Interrupt();
    // An exhausted optional arena keeps inline phase markers. Rebind
    // their first geometry exactly as on the primary submission, even
    // when the producer omitted a redundant bind in the original view.
    Pass_Bindings inline_phase;
    sampling=this;
    sample_result=&result;
    // The sky and HUD use their captured clocks. Attribute all receipts
    // to this display, but retime only the enclosed tactical world.
    sample_alpha=whole ? -1.f : alpha;
    HRESULT hr=D3DERR_INVALIDCALL;
    for (auto* c=range.first;c;c=c->next) {
        if (c->begin || c->end) { hr=D3DERR_INVALIDCALL; break; }
        if (whole && c==range.world_first) sample_alpha=alpha;
        if (c->primary_only) {
            if (c==range.last) { hr=S_OK; break; }
            continue;
        }
        if (c->draw && !result.first) result.first=Stamp();
        if (c->phase_start) inline_phase.Begin(result.sampled_phase);
        hr=c->run(*this,c,device);
        if (c->draw) Note_Draw(hr);
        if (Pass_Bindings::active && c->track_vertex && SUCCEEDED(hr)) {
            auto& p=result.sampled_phase;
            p.last=result.final;
            if (!p.first) p.first=p.last;
        }
        if (c->phase_end || FAILED(hr)) {
            if (c->phase_end && SUCCEEDED(hr)) ++result.sampled_phase.ended;
            Pass_Bindings::active=nullptr;
        }
        if (whole && c==range.world_last) sample_alpha=-1.f;
        if (FAILED(hr) || c==range.last) break;
        hr=D3DERR_INVALIDCALL;
    }
    Pass_Bindings::active=previous_pass;
    sampling=nullptr;
    sample_alpha=-1.f;
    sample_result=nullptr;
    return hr;
}
inline thread_local Tape* capturing=nullptr;

// One primary observation per tape. Opening a probe never cuts a typed run,
// alters allocation policy, or grants a lease. Unwinding leaves no receipt.
class World_Command_Observation {
    Tape* tape=nullptr;
    unsigned long long serial=0,generation=0;
    World_Command_Profile* Active() const noexcept {
        if (!tape || tape!=capturing || tape->serial!=serial || tape->generation!=generation ||
            !tape->world_commands || !tape->world_commands->recording) return nullptr;
        return &*tape->world_commands;
    }
public:
    World_Command_Observation()=default;
    World_Command_Observation(const World_Command_Observation&)=delete;
    static void Interrupt(Tape& t) noexcept {
        if (t.world_commands) t.world_commands->recording=false;
    }
    void Begin(Tape& t) noexcept {
        if (&t!=capturing || !t.serial || !t.generation || t.source || t.view_source || t.world.before ||
            t.begins!=1 || t.ends || t.world_commands) return;
        tape=&t;
        serial=t.serial;
        generation=t.generation;
        t.world_commands.emplace(t);
    }
    void Close() noexcept {
        if (auto* profile=Active()) profile->Close(*tape);
    }
    ~World_Command_Observation() {
        if (auto* profile=Active()) profile->recording=false;
    }
};
inline const Tape::Phase_Block* Tape::Program(unsigned pass) const noexcept {
    const auto* old=View_Assets();
    if (!old || pass>=12 || (library.seen&(1u<<pass)) || !old->world.through || !tick_geometry || !tick_material ||
        tick_geometry!=old->tick_geometry || tick_material!=old->tick_material ||
        old->result.errors || old->result.blocks.submitted!=old->result.blocks.compiled ||
        ((controls^old->controls)&~63u)) return nullptr;
    return old->library.passes[pass];
}
inline const Tape::Command* Tape::Phase::Prior(const Tape& t) noexcept {
    if (!open || open->nested || open->tape!=&t || open->serial!=t.serial ||
        open->generation!=t.generation) return nullptr;
    const auto* program=t.Program(open->index);
    return program && open->position<program->length ? program->steps[open->position] : nullptr;
}
inline bool Tape::Phase::Close() noexcept {
    if (open!=this) return false;
    open=parent;
    if (!tape || tape!=capturing || tape->serial!=serial || tape->generation!=generation) return false;
    tape->transparent=nullptr;
    auto& stats=tape->result.phase;
    ++stats.offered;
    if (nested) { ++stats.nested; return false; }
    auto* first=before ? before->next : tape->head;
    // Append_Command accounts for membership so ACT never rescans a
    // bucket at close. Nested closures and world cuts cannot be folded.
    if (unsupported || reason[0] || start!=tape->world.before || finish!=tape->world.through) {
        std::fprintf(stderr,"Fork phase rejection serial=%llu pass=%u meshes=%u expected=%u command=%s\n",
                     serial,index,meshes,expected,reason[0] ? reason : "untyped_run");
        ++stats.unknown;
        return false;
    }
    if (!meshes || meshes!=expected) { ++stats.partial; return false; }
    if (index==6) {
        ++stats.biased;
        stats.near_meshes+=meshes;
    }
    // Install only after the full interval fits. A saturated optional
    // arena keeps the original ordered commands and binding boundaries.
    auto& blocks=tape->result.blocks;
    const auto saved=tape->optional_used;
    auto* block=tape->Optional<Phase_Block>();
    const bool publish=index<12 && tape->Publishing_Assets();
    auto** steps=block && publish ? tape->Optional<Command*>(position) : nullptr;
    const bool fresh=index<12 && !(tape->library.seen&(1u<<index));
    // An inline fallback is still an occurrence of the pass. Do not
    // expose an older table under the same pass number after saturation.
    if (publish) tape->library.passes[index]=fresh && steps ? block : nullptr;
    if (block && (!publish || steps)) {
        block->owned=first;
        block->steps=steps;
        block->length=position;
        if (tape->view_source) {
            auto& programs=tape->result.programs;
            ++programs.offered;
            block->program=tape->Program(index);
            if (!block->program) ++programs.missing;
        }
        block->run=Phase_Block::Run;
        block->destroy=Phase_Block::Release;
        if (before) before->next=block;
        else tape->head=block;
        tape->last=block;
        ++blocks.compiled;
    } else {
        tape->optional_used=saved;
        first->phase_start=true;
        tape->last->phase_end=true;
        ++blocks.capacity;
    }
    if (index<12 && (publish || tape->view_source)) tape->library.seen|=1u<<index;
    ++stats.closed;
    stats.expected+=meshes;
    return true;
}

inline thread_local bool awaiting=false;
inline bool Recording() noexcept { return capturing!=nullptr; }
inline unsigned long long Serial() noexcept { return capturing ? capturing->serial : 0; }
void Synchronize(const char* reason) noexcept;
inline void Barrier(const char* reason) noexcept {
    if (reason && !std::strcmp(reason,"texture_write")) ++resource_revision;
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
unsigned long long Device_Generation() noexcept;
template<class Fn> HRESULT Record(const char* method,Fn&& fn) noexcept {
    if (capturing && capturing->Push(method,std::forward<Fn>(fn))) return S_OK;
    Barrier(capturing ? "capacity" : method);
    auto* real=Native_Device();
    return real ? fn(real) : D3DERR_INVALIDCALL;
}
}
