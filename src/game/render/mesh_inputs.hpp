#pragma once
#include "mesh_render.hpp"
#include "rigid_parameters.hpp"
#include "mesh_batch.hpp"
#include "opaque_groups.hpp"
#include "mesh_lifetime.hpp"
#include "skin_inputs.hpp"
#include "geometry_inputs.hpp"
#include "frame_tape.hpp"
#include "task_context.hpp"
#include <cstdio>
#include <memory>
#include <type_traits>
namespace engine::graphics::materials { class Frame; }

namespace engine::graphics::mesh_inputs {
// Main and shadow collection can both refresh a hierarchy. Freeze once,
// after the last collection and before building depth keys or entering
// any geometry/material callbacks. The native task layout is unchanged.
struct Values {
    std::uint32_t matrix[12];
    float bounds[6];
    float lighting[27];
};
struct Local {
    // Opaque identity for ACT history and verification only. Never read
    // through these addresses or publish this directory to the consumer.
    std::uintptr_t key,task;
    mesh_lifetime::Ticket ticket;
    skin_inputs::Range palette{};
    skin_inputs::Pool* pool=nullptr;
    const void* skeleton=nullptr;
    const void* indices=nullptr;
    unsigned* reads=nullptr;
    const Geometry* geometry=nullptr;
    std::uintptr_t mesh_key=0;
    const void* page=nullptr;
    unsigned long long sky_revision=0;
    unsigned* uses=nullptr;
    unsigned* bypass=nullptr;
    bool lit=false;
    unsigned ordinal=opaque::Packet::capacity;
};
class Frame {
    static constexpr unsigned limit=8192;
    struct Storage {
        Values data[limit];
        Local local[limit];
        Geometry geometry[limit];
        Levels levels;
        std::shared_ptr<skin_inputs::Pool> pool;
    };
    inline static thread_local std::unique_ptr<Storage> spare;
    inline static thread_local Frame* current=nullptr;
    Frame* outer=nullptr;
    std::unique_ptr<Storage> storage;
    unsigned count=0,draws=0,skipped=0,lights=0;
    unsigned runs=0,batched=0,recorded=0,retained=0,cut=0;
    unsigned singles=0,single_recorded=0;
    unsigned skin_runs=0,skin_tasks=0,skin_recorded=0,skin_held=0,skin_cut=0;
    unsigned long long serial=0,sky_serial=0;
    skin_inputs::Builder builder;
    unsigned skin_reads=0,skin_misses=0,skin_sources[8]{};
    unsigned orders=0,order_misses=0;
    unsigned pinned=0,uses=0,bypass=0,invalid=0,disabled=0;
    // Hold the typed owner through ACT task cleanup even if an early
    // prefix flush retires the source tape inside a native callback.
    std::shared_ptr<Geometry_Page> page;
    std::shared_ptr<Geometry_Supplement> supplement;
    std::shared_ptr<const Geometry_Page> tick;
    std::shared_ptr<const Sky_Page> sky_page;
    unsigned tick_hits=0,tick_distinct=0,tick_misses=0,direct=0;
    std::uint64_t seen[8]{};
    bool publish=false;
    unsigned shared=0,misses=0,allocation=0;
    void Acquire_Page() noexcept {
        auto* tape=frames::capturing;
        if (!tape || !serial || tape->serial!=serial || outer) return;
        if (tape->Publishing_Assets() && !tape->geometry_page) publish=true;
        else if (const auto* source=tape->View_Assets()) {
            // The source determines the erased payload type. A fresh view
            // can lose its own paid lease after a membership change.
            if (source->tick_geometry)
                supplement=std::static_pointer_cast<Geometry_Supplement>(source->geometry_page);
            else page=std::static_pointer_cast<Geometry_Page>(source->geometry_page);
        } else if (!tape->Endpoint_Assets()) return;
        tick=std::static_pointer_cast<const Geometry_Page>(tape->tick_geometry);
        if (publish && !tick) Supplement();
    }
    void Supplement() noexcept {
        auto* tape=frames::capturing;
        if (page || supplement || allocation || !publish || !tape || tape->serial!=serial ||
            !tape->Publishing_Assets() || tape->geometry_page || tape->tick_geometry.get()!=tick.get()) return;
        try {
            if (tick) {
                supplement=std::make_shared_for_overwrite<Geometry_Supplement>();
                tape->geometry_page=supplement;
            } else {
                page=std::make_shared_for_overwrite<Geometry_Page>();
                tape->geometry_page=page;
            }
        } catch (const std::bad_alloc&) { ++allocation; }
    }
    bool Capture_Geometry(Local& local,const Mesh_Geometry& mesh,IDirect3DVertexDeclaration9* layout,unsigned hint) noexcept {
        local.mesh_key=reinterpret_cast<std::uintptr_t>(&mesh);
        if (sky_page) {
            unsigned slot;
            const auto* entry=hint && hint<=sky_page->used ? &sky_page->entries[hint-1] : nullptr;
            if (!entry || !entry->Matches(mesh,layout)) entry=sky_page->Find(mesh,layout,slot);
            if (entry) {
                local.geometry=entry;
                local.page=sky_page.get();
                local.sky_revision=frames::resource_revision;
                ++shared;
                return true;
            }
        }
        if (tick) {
            unsigned vacant;
            const auto* entry=hint && hint<=tick->used ? &tick->entries[hint-1] : nullptr;
            if (entry && entry->Matches(mesh,layout)) ++direct;
            else entry=tick->Find(mesh,layout,vacant);
            if (entry) {
                const auto index=unsigned(entry-tick->entries);
                auto& word=seen[index/64];
                const auto bit=std::uint64_t(1)<<(index%64);
                tick_distinct+=!(word&bit);
                word|=bit;
                local.geometry=entry;
                local.page=tick.get();
                ++tick_hits;
                ++shared;
                return true;
            }
            ++tick_misses;
            if (publish && !supplement) Supplement();
            if (!publish && !page && !supplement) ++misses;
        }
        if (supplement || page) {
            unsigned vacant;
            if (supplement)
                local.geometry=publish ? supplement->Intern(mesh,layout,allocation) : supplement->Find(mesh,layout);
            else local.geometry=publish ? page->Intern(mesh,layout) : page->Find(mesh,layout,vacant);
            if (local.geometry) {
                local.page=supplement ? static_cast<const void*>(supplement.get()) : page.get();
                ++shared;
                return true;
            }
            ++misses;
        }
        auto& entry=storage->geometry[pinned];
        if (!entry.Capture(storage->levels,mesh,layout)) return false;
        local.geometry=&entry;
        ++pinned;
        return true;
    }
public:
    struct Programs {
        unsigned maps=0,pairs=0,compatible=0,distinct=0,inherited=0;
        unsigned invalid=0,state=0,registers=0,mismatch=0,compact=0,bytes=0;
    } programs;
    materials::Numeric_Run::Stats numeric;
    // Sky tasks use their own paid pins or a private per-task fallback.
    // Keep the main-world serial zero. Only an exact sky attachment
    // can supply material values or hints to this layer.
    template<class Bind=std::nullptr_t>
    bool Seal_Sky(Render_Task_Context& context,const void* table,unsigned long long id,
                  IDirect3DVertexDeclaration9*(*layout)(std::size_t) noexcept,
                  const std::shared_ptr<const Sky_Page>& approved={},Bind bind=nullptr,
                  const mesh_batch::Index* routes=nullptr) noexcept {
        if (!id || current || storage) return false;
        sky_serial=id;
        // A tape can still own a page for commands from an earlier visit.
        // That pin never grants permission to share on a subsequent visit.
        if (approved) {
            const auto* tape=frames::capturing;
            if (!tape || tape->serial!=id || tape->sky_geometry!=approved ||
                approved.owner_before(tape->sky_geometry) || tape->sky_geometry.owner_before(approved)) return false;
            sky_page=approved;
        }
        if (approved) return Seal(context,table,0,nullptr,layout,bind,routes);
        return Seal(context,table,0,nullptr,layout);
    }
    // A CPU snapshot or changed attachment can be drawn as ordinary
    // primitives. Never let those calls stand in for a paid mesh.
    bool Complete_Sky(const frames::Tape& tape) const noexcept {
        return current==this && sky_serial && tape.serial==sky_serial && sky_page &&
            tape.sky_geometry==sky_page && !tape.sky_geometry.owner_before(sky_page) &&
            !sky_page.owner_before(tape.sky_geometry) && count && shared==count &&
            !skipped && !bypass && !invalid && !disabled && !pinned &&
            uses && uses==tape.result.sky_bindings;
    }
    Frame()=default;
    Frame(const Frame&)=delete;
    ~Frame() {
        if (!storage) return;
        current=outer;
        if (sky_serial) std::fprintf(stderr,
            "Fork sky inputs serial=%llu frozen=%u lights=%u reads=%u skipped=%u pinned=%u shared=%u uses=%u bypass=%u invalid=%u disabled=%u\n",
            sky_serial,count,lights,draws,skipped,pinned,shared,uses,bypass,invalid,disabled);
        if (serial) std::fprintf(stderr,"Fork mesh inputs serial=%llu frozen=%u lights=%u draws=%u skipped=%u\n",
                                 serial,count,lights,draws,skipped);
        if (serial && (builder.tasks || skin_misses))
            std::fprintf(stderr,"Fork skin inputs serial=%llu tasks=%u shared=%u rows=%u indices=%u reads=%u misses=%u\n",
                         serial,builder.tasks,builder.shared,builder.rows,builder.indices,skin_reads,skin_misses);
        if (serial && builder.tasks) std::fprintf(stderr,
            "Fork skin source serial=%llu paid=%u inactive=%u unpaid=%u changed=%u playback=%u rows=%u\n",
            serial,skin_sources[0]+skin_sources[6]+skin_sources[7],skin_sources[1],skin_sources[2],skin_sources[3],skin_sources[4],skin_sources[5]);
        if (serial && (orders || order_misses))
            std::fprintf(stderr,"Fork skin orders serial=%llu published=%u missed=%u late=%u\n",
                         serial,orders,order_misses,skin_sources[7]);
        if (serial && skin_sources[6]) std::fprintf(stderr,
            "Fork skin provenance serial=%llu computed=%u sealed=%u\n",serial,skin_sources[0],skin_sources[6]);
        if (serial) std::fprintf(stderr,"Fork geometry inputs serial=%llu pinned=%u levels=%u uses=%u bypass=%u invalid=%u disabled=%u\n",
                                 serial,pinned+shared,storage->levels.used,uses,bypass,invalid,disabled);
        if (tick) std::fprintf(stderr,"Fork tick geometry serial=%llu hits=%u distinct=%u misses=%u\n",
            serial,tick_hits,tick_distinct,tick_misses);
        const auto bytes=!publish ? std::size_t(0) : supplement ? supplement->Bytes() : page ? sizeof(*page) : 0;
        const auto entries=supplement ? supplement->Size() : page ? page->used : 0u;
        const auto levels=supplement ? supplement->Level_Count() : page ? page->levels.used : 0u;
        if (tick) std::fprintf(stderr,"Fork indexed geometry serial=%llu direct=%u\n",serial,direct);
        if (tick && publish) std::fprintf(stderr,"Fork geometry supplement serial=%llu bytes=%zu\n",serial,bytes);
        if (tick || page || supplement || allocation) std::fprintf(stderr,
            "Fork geometry page serial=%llu bytes=%zu published=%u levels=%u shared=%u borrowed=%u misses=%u allocation=%u\n",
            serial,bytes,publish ? entries+tick_distinct : 0u,
            publish ? levels : 0u,publish ? shared : 0u,publish ? 0u : shared,misses,allocation);
        if (serial && skin_runs) std::fprintf(stderr,
            "Fork skin runs serial=%llu groups=%u tasks=%u recorded=%u inherited=%u cut=%u\n",
            serial,skin_runs,skin_tasks,skin_recorded,skin_held,skin_cut);
        if (serial && singles) std::fprintf(stderr,
            "Fork rigid single serial=%llu tasks=%u recorded=%u cut=%u\n",
            serial,singles,single_recorded,singles-single_recorded);
        if (serial && (runs || cut)) std::fprintf(stderr,
            "Fork rigid runs serial=%llu groups=%u tasks=%u recorded=%u inherited=%u cut=%u\n",
            serial,runs,batched,recorded,retained,cut);
        if (serial && (numeric.draws || numeric.original)) std::fprintf(stderr,
            "Fork rigid setters serial=%llu draws=%u original=%u issued=%u retained=%u unchanged=%u failed=%u material=%u layout=%u external=%u stale=%u\n",
            serial,numeric.draws,numeric.original,numeric.issued,numeric.retained,numeric.unchanged,numeric.failed,
            numeric.material,numeric.layout,numeric.external,numeric.stale);
        if (serial && (programs.maps || programs.invalid)) std::fprintf(stderr,
            "Fork rigid programs serial=%llu maps=%u pairs=%u compatible=%u distinct=%u inherited=%u invalid=%u state=%u registers=%u mismatch=%u compact=%u bytes=%u\n",
            serial,programs.maps,programs.pairs,programs.compatible,programs.distinct,programs.inherited,
            programs.invalid,programs.state,programs.registers,programs.mismatch,programs.compact,programs.bytes);
        for (unsigned i=0;i<pinned;++i) storage->geometry[i].Release();
        storage->levels.used=0;
        if (!spare) spare=std::move(storage);
    }
    // The caller owns the complete context through Clear_Render_Tasks,
    // including unwind and nested renders. No task survives this frame.
    using Check=bool(*)(const Mesh_Render_Task&) noexcept;
    using Layout=IDirect3DVertexDeclaration9*(*)(std::size_t) noexcept;
    template<class Bind=std::nullptr_t,class Capture=std::nullptr_t>
    bool Seal(Render_Task_Context& context,const void* table,unsigned long long id,
              Check trusted=nullptr,Layout layout=nullptr,Bind bind=nullptr,const mesh_batch::Index* batches=nullptr,
              Capture capture=nullptr,unsigned (*copy_skin)(const Mesh_Render_Task&,void*) noexcept=nullptr) noexcept {
        if (storage || !table) return false;
        std::uint64_t total=0;
        for (auto& list:context.Lists) total+=list.Count;
        if (!total) return true;
        // Only mesh tasks occupy the arena. In large battles the same
        // lists can hold thousands of particle and overlay tasks.
        if (total>limit) {
            unsigned meshes=0;
            for (auto& list:context.Lists) {
                unsigned remaining=list.Count;
                for (auto* n=list.Sentinel.Next;n!=&list.Sentinel;n=n->Next) {
                    if (!remaining) return false;
                    --remaining;
                    const auto* base=static_cast<const Render_Task*>(n->Links[1]);
                    if (base && base->VTable==table && ++meshes>limit) return false;
                }
                if (remaining) return false;
            }
            if (!meshes) return true;
        }
        storage=std::move(spare);
        // A late worker owns the previous numeric snapshot until it retires.
        // Never rewrite that storage or wait for its job.
        if (storage && storage->pool.use_count()>1) storage->pool.reset();
        if (!storage) storage.reset(new(std::nothrow) Storage);
        if (!storage) return false;
        outer=current;
        current=this;
        serial=id;
        if (!sky_serial && layout && frames::share_assets) Acquire_Page();
        unsigned phase=0;
        for (auto& list:context.Lists) {
            const auto dense=mesh_batch::Arena::Ordered(&context,phase++,mesh_batch::Arena::Use::Seal,sky_serial ? sky_serial : id,batches);
            if constexpr (!std::is_same_v<Capture,std::nullptr_t>) capture->Begin(phase-1,dense.size);
            // The native +0 walk is newest first. Keep proxy interning,
            // ticket allocation and skin budget admission in that order.
            auto* n=list.Sentinel.Next;
            unsigned left=dense.size;
            while (dense ? left!=0 : n!=&list.Sentinel) {
                auto* base=dense ? &dense[--left].Base : static_cast<Render_Task*>(n->Links[1]);
                if (!dense) n=n->Next;
                unsigned ordinal=opaque::Packet::capacity;
                if constexpr (!std::is_same_v<Capture,std::nullptr_t>) {
                    // Proxies copy the exact key and effect reference. Take
                    // the numeric input before any skipped geometry branch.
                    if (dense && capture->left) {
                        ordinal=capture->packet->used+left;
                        opaque::Work::Observe(*capture,left,base->Context);
                    }
                }
                if (!base || base->VTable!=table) continue;
                auto& task=*reinterpret_cast<Mesh_Render_Task*>(base);
                const auto owner=reinterpret_cast<std::uintptr_t>(base->Task);
                const auto key=reinterpret_cast<std::uintptr_t>(task.Matrix);
                if (!owner || key!=owner+0x38 || reinterpret_cast<std::uintptr_t>(base->Argument)!=owner+0x98 ||
                    !task.Mesh || count==limit) { ++skipped; continue; }
                auto* data=static_cast<Mesh_Geometry*>(task.Mesh)->Skin_Indices;
                const auto* indices=reinterpret_cast<const skin_inputs::Indices*>(data);
                skin_inputs::Range palette{};
                const int* order=nullptr;
                if (indices->Count) {
                    const bool valid=trusted && trusted(task);
                    auto& pool=storage->pool;
                    if (valid && !pool) {
                        try { pool=std::make_shared_for_overwrite<skin_inputs::Pool>(); }
                        catch (const std::bad_alloc&) {}
                    }
                    auto copy=[&](void* out) noexcept {
                        const auto reason=copy_skin ? copy_skin(task,out) : 1u;
                        ++skin_sources[reason];
                        return !reason || reason==6 || reason==7;
                    };
                    if (valid && batches) order=batches->Find_Order(indices->Values,indices->Count,indices->Capacity);
                    if (!valid || !pool ||
                        !builder.Add(*pool,*static_cast<skin_inputs::Source*>(task.Material),*indices,palette,copy,order)) {
                        ++skipped;
                        ++skin_misses;
                        continue;
                    }
                }
                auto& value=storage->data[count];
                auto& local=storage->local[count++];
                local={key,reinterpret_cast<std::uintptr_t>(base),
                       mesh_lifetime::active ? mesh_lifetime::active->Observe(base->Task) : mesh_lifetime::Ticket{}};
                if (palette.count) {
                    if (order) ++orders;
                    else ++order_misses;
                    local.palette=palette;
                    local.pool=storage->pool.get();
                    local.skeleton=task.Material;
                    local.indices=data;
                    local.reads=&skin_reads;
                }
                const auto& mesh=*static_cast<const Mesh_Geometry*>(task.Mesh);
                const auto hint=mesh_batch::Arena::Lookup(&context,base,sky_serial ? sky_serial : serial,batches);
                if (!layout) ++disabled;
                else if (!Capture_Geometry(local,mesh,layout(std::size_t(mesh.Format)),hint.geometry)) ++invalid;
                else {
                    local.uses=&uses;
                    local.bypass=&bypass;
                    if constexpr (!std::is_same_v<Bind,std::nullptr_t>) {
                        if (!sky_serial || (sky_page && local.page==sky_page.get()))
                            bind(base->Context,hint.material);
                    }
                    if constexpr (!std::is_same_v<Capture,std::nullptr_t>) {
                        if (ordinal<opaque::Packet::capacity && palette.paid && order) {
                            local.ordinal=ordinal;
                            capture->packet->Offer(ordinal,storage->pool,palette);
                        }
                    }
                }
                std::memcpy(value.matrix,task.Matrix,sizeof value.matrix);
                std::memcpy(value.bounds,base->Argument,sizeof value.bounds);
                if (base->SelectedContext) {
                    std::memcpy(value.lighting,base->SelectedContext,sizeof value.lighting);
                    base->SelectedContext=value.lighting;
                    local.lit=true;
                    ++lights;
                }
                task.Matrix=value.matrix;
                base->Argument=value.bounds;
            }
        }
        return true;
    }
    static bool Active() noexcept { return current!=nullptr; }
    static Frame* Current(unsigned long long id) noexcept {
        return current && id && current->serial==id ? current : nullptr;
    }
    // Only accept redirects made by this exact Seal. Never follow a
    // replacement matrix or lighting pointer, even within the same frame.
    const Local* Inspect(const Mesh_Render_Task& task) const noexcept {
        const auto offset=reinterpret_cast<std::uintptr_t>(task.Matrix)-
                          reinterpret_cast<std::uintptr_t>(storage->data);
        if (offset>=sizeof(Values)*count || offset%sizeof(Values)) return nullptr;
        const auto index=offset/sizeof(Values);
        const auto& item=storage->local[index];
        const auto& value=storage->data[index];
        if (item.task!=reinterpret_cast<std::uintptr_t>(&task) ||
            task.Base.SelectedContext!=(item.lit ? value.lighting : nullptr) ||
            task.Base.Argument!=value.bounds) return nullptr;
        return &item;
    }
    void Skin_Batch(unsigned taken,unsigned commands,unsigned inherited,bool stopped) noexcept {
        draws+=taken;
        skin_tasks+=taken;
        skin_recorded+=commands;
        skin_held+=inherited;
        skin_cut+=stopped;
        ++skin_runs;
    }
    void Single(bool recorded_command) noexcept {
        ++draws;
        ++singles;
        single_recorded+=recorded_command;
    }
    void Batch(unsigned taken,unsigned commands,unsigned inherited,bool stopped) noexcept {
        draws+=taken;
        batched+=taken;
        recorded+=commands;
        retained+=inherited;
        cut+=stopped;
        ++runs;
    }
    static const Local* Resolve(const void* task,const void* matrix) noexcept {
        const auto address=reinterpret_cast<std::uintptr_t>(matrix);
        for (auto* f=current;f;f=f->outer) {
            const auto start=reinterpret_cast<std::uintptr_t>(f->storage->data);
            const auto offset=address-start;
            if (offset>=sizeof(Values)*f->count || offset%sizeof(Values)) continue;
            auto& local=f->storage->local[offset/sizeof(Values)];
            if (local.task!=reinterpret_cast<std::uintptr_t>(task)) return nullptr;
            ++f->draws;
            return &local;
        }
        return nullptr;
    }
};
bool Seal_Sky(Frame&,materials::Frame&,Render_Task_Context&,unsigned long long,
              const std::shared_ptr<const Sky_Page>&,const mesh_batch::Index*) noexcept;
void Seal(Frame&,materials::Frame&,Render_Task_Context&,unsigned long long,const mesh_batch::Index*,opaque::Work&) noexcept;
}
