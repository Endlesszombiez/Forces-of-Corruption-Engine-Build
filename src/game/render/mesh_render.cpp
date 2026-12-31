#include "game/render/draw_scope.hpp"
#include "mesh_submission.hpp"
#include "effect_object.hpp"
#include "effect_bindings.hpp"
#include "game/application/development_session.hpp"
#include "mesh_lifetime.hpp"
#include "frame_handoff.hpp"
#include "view_mesh.hpp"
#include "pose_command.hpp"
#include "primitive_program.hpp"
#include "rigid_register_map.hpp"
#include "device_cache.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "mesh_render.hpp"
#include "mesh_inputs.hpp"
#include "opaque_dispatch.hpp"
#include "material_frame.hpp"
#include "hierarchy_model.hpp"
#include "tick_attachments.hpp"
#include "game/anim/pose_publication.hpp"
#include "skin_program.hpp"
#include "tick_assets.hpp"
#include "renderable_mesh.hpp"
#include "mesh_packet.hpp"
#include "motion_samples.hpp"
#include "rigid_scene.hpp"
#include "unit_models.hpp"
#include "vulkan_display.hpp"
#include "mesh_snapshot.hpp"
#include "transform_state.hpp"
#include "irradiance.hpp"
#include "render_statistics.hpp"
#include "device_state.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <immintrin.h>
#include <d3d9.h>
namespace engine::graphics {
void frames::Asset_Writer::Begin(const Paid_Assets& prior,Asset_Scene scene,unsigned frame) noexcept {
    if (HD_Units_Active() || !display_updates.Closed()) return;
    const auto start=Stamp();
    pending.generation=Device_Generation();
    pending.device=Native_Device();
    pending.revision=resource_revision;
    if (!pending.generation || !pending.device) return;
    pending.scene=scene;
    pending.sync=frame;
    if (pending.Inherit(prior)) {
        elapsed=Stamp()-start;
        return;
    }
    try { pending.geometry=std::make_shared_for_overwrite<mesh_inputs::Geometry_Page>(); }
    catch (const std::bad_alloc&) {}
    pending.material=materials::New_Tick_Page();
    try { pending.batches=std::make_shared<mesh_batch::Index>(); }
    catch (const std::bad_alloc&) { std::fputs("Fork mesh index unavailable reason=allocation\n",stderr); }
    if (!pending.geometry || !pending.material) {
        pending={};
        std::fputs("Fork tick assets unavailable reason=allocation\n",stderr);
    }
    elapsed=Stamp()-start;
}

static Mesh_Geometry Describe_Mesh(const alD3dMesh& mesh) noexcept {
    Mesh_Geometry descriptor{};
    descriptor.Indices=mesh.Indices;
    descriptor.Vertices_Buffer=mesh.Vertex_Buffer;
    descriptor.Vertices=mesh.Vertices;
    descriptor.Primitives=mesh.Primitives;
    descriptor.Format=mesh.Format;
    descriptor.Stride=mesh.Stride;
    descriptor.Levels=mesh.Levels;
    descriptor.Scale_Level=mesh.Scale_Level;
    descriptor.Vertex_Levels=mesh.Vertex_Levels;
    descriptor.Primitive_Levels=mesh.Primitive_Levels;
    return descriptor;
}
// Identical material publication and phase hints for both scene layers.
// The numeric slot never authorizes skipping live validation at the seal.
static unsigned Publish_Part(void* page,void* renderer,mesh_batch::Part* route,unsigned geometry) noexcept {
    unsigned slot;
    const auto count=materials::Publish_Tick_List(page,renderer,slot);
    if (route) {
        const auto phase=materials::instance.Matches(renderer)
            ? static_cast<const alD3dEffectInstance*>(renderer)->Phase : 12u;
        mesh_batch::Index::Set(*route,{std::uint16_t(geometry),std::uint16_t(slot)},phase);
    }
    return count;
}

void frames::Sky_Writer::Begin(const Sky_Assets& prior,Asset_Scene scene,unsigned frame) noexcept {
    if (!share_assets || HD_Units_Active() || !display_updates.Closed()) return;
    pending.device=Native_Device();
    pending.generation=Device_Generation();
    if (!pending.device || !pending.generation) return;
    pending.scene=scene;
    pending.sync=frame;
    pending.revision=resource_revision;
    if (frame && prior.Current(scene,frame-1) && prior.device==pending.device &&
        prior.generation==pending.generation && prior.age<29 && !prior.skipped) {
        pending.geometry=prior.geometry;
        pending.material=prior.material;
        pending.routes=prior.routes;
        pending.parts=prior.parts;
        pending.age=prior.age+1;
        return;
    }
    material=materials::New_Tick_Page();
    try {
        page=std::make_shared_for_overwrite<mesh_inputs::Sky_Page>();
        pending.routes=std::make_shared<mesh_batch::Index>();
    }
    catch (const std::bad_alloc&) {}
}
void frames::Sky_Writer::Observe(const Hierarchy_Model& model) noexcept {
    if (!page) return;
    const auto children=tick_attachments::Count(model.Children);
    const auto* table=collision_children::mesh_table.load(std::memory_order_relaxed);
    if (!table || children>tick_attachments::child_limit) { ++pending.skipped; return; }
    for (unsigned i=0;i<children;++i) {
        const auto* child=model.Children.First[i].Object;
        if (!child || materials::Table::Read(child)!=table || child->Parent!=&model) continue;
        const auto& parts=static_cast<const Renderable_Mesh*>(child)->Submeshes;
        if (!parts.Data || parts.Count<=0 || unsigned(parts.Count)>(parts.Capacity&0x7fffffffu) ||
            parts.Count>512) { ++pending.skipped; continue; }
        auto* route=pending.routes ? pending.routes->Reserve(child->Transform,unsigned(parts.Count),
            {i,unsigned(children),model.Children.First[i].Bone}) : nullptr;
        for (int n=0;n<parts.Count;++n) {
            if (pending.parts>=512) { ++pending.skipped; return; }
            ++pending.parts;
            const auto& part=parts.Data[n];
            if (!materials::mesh_asset.Matches(part.Mesh)) { ++pending.skipped; continue; }
            const auto& mesh=*static_cast<const alD3dMesh*>(part.Mesh);
            const auto* entry=page->Intern(Describe_Mesh(mesh),::model::Vertex_Declaration(std::size_t(mesh.Format)));
            if (!entry) { ++pending.skipped; continue; }
            Publish_Part(material.get(),part.Effect,route ? route+n : nullptr,
                unsigned(entry-page->entries+1));
        }
    }
}
void frames::Sky_Writer::Publish(Sky_Assets& out) noexcept {
    if (page && page->used) {
        if (!pending.routes || !material) ++pending.skipped;
        pending.geometry=std::move(page);
        pending.material=std::move(material);
    }
    if (!pending.Current(pending.scene,pending.sync) || pending.device!=Native_Device() ||
        pending.generation!=Device_Generation()) return;
    std::fprintf(stderr,"Fork sky page sync=%u entries=%u parts=%u skipped=%u age=%u\n",
                 pending.sync,pending.geometry->used,pending.parts,pending.skipped,pending.age);
    out=std::move(pending);
}

void frames::Asset_Writer::Observe(const Hierarchy_Model& model) noexcept {
    auto& parts=pending.parts;
    auto& skipped=pending.skipped;
    if (!Collecting() || parts>=8192) return;
    const auto start=Stamp();
    auto& page=*static_cast<mesh_inputs::Geometry_Page*>(pending.geometry.get());
    const auto children=tick_attachments::Count(model.Children);
    const auto* table=collision_children::mesh_table.load(std::memory_order_relaxed);
    if (!table || children>tick_attachments::child_limit) { ++skipped; return; }
    // Only walk owned native attachments. No refresh, bounds evaluation,
    // visibility callbacks, game references or lazy shader lookups.
    for (unsigned i=0;i<children && parts<8192;++i) {
        const auto* child=model.Children.First[i].Object;
        if (materials::Table::Read(child)!=table || child->Parent!=&model) continue;
        const auto& pieces=static_cast<const Renderable_Mesh*>(child)->Submeshes;
        if (!pieces.Data || pieces.Count<=0 || unsigned(pieces.Count)>(pieces.Capacity&0x7fffffffu) ||
            pieces.Count>512) { ++skipped; continue; }
        auto* route=pending.batches ? pending.batches->Reserve(child->Transform,unsigned(pieces.Count),
            {i,unsigned(children),model.Children.First[i].Bone}) : nullptr;
        for (int n=0;n<pieces.Count && parts<8192;++n) {
            const auto& part=pieces.Data[n];
            ++parts;
            if (!materials::mesh_asset.Matches(part.Mesh)) { ++skipped; continue; }
            const auto& mesh=*static_cast<const alD3dMesh*>(part.Mesh);
            if (pending.batches && mesh.Bones.Count>0)
                pending.batches->Capture_Order(mesh.Bones.Values,mesh.Bones.Count,mesh.Bones.Capacity);
            const auto descriptor=Describe_Mesh(mesh);
            const auto* entry=page.Intern(descriptor,::model::Vertex_Declaration(std::size_t(mesh.Format)));
            if (!entry) {
                ++skipped;
                continue;
            }
            const auto count=Publish_Part(pending.material.get(),part.Effect,route ? route+n : nullptr,
                unsigned(entry-page.entries+1));
            pending.lists+=count!=0;
            pending.values+=count;
        }
    }
    elapsed+=Stamp()-start;
}

void frames::Asset_Writer::Publish(Paid_Assets& out,unsigned long long sequence,unsigned frame) noexcept {
    if (!pending.geometry || pending.revision!=resource_revision || pending.device!=Native_Device() ||
        pending.generation!=Device_Generation() || !display_updates.Closed()) return;
    const auto count=static_cast<const mesh_inputs::Geometry_Page*>(pending.geometry.get())->used;
    if (!count) return;
    std::fprintf(stderr,"Fork tick assets sequence=%llu sync=%u generation=%llu geometry=%u lists=%u values=%u parts=%u skipped=%u ns=%lld\n",
                 sequence,frame,pending.generation,count,pending.lists,pending.values,pending.parts,pending.skipped,elapsed);
    if (pending.age) std::fprintf(stderr,"Fork asset continuation sequence=%llu sync=%u age=%u\n",
                                  sequence,frame,pending.age);
    out=std::move(pending);
}

namespace {
// Slot3 is the recovered single-RET existing-geometry fill,14001fa90.
void Mesh_Existing_Geometry_Fill() {}
void* const Mesh_Task_Table[]={reinterpret_cast<void*>(Delete_Render_Task_80),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Mesh_Render_Task),reinterpret_cast<void*>(Mesh_Existing_Geometry_Fill)};
struct Task_Draw_Layout {std::uint8_t Pad[0x18];void* Renderer;std::uint8_t Gap20[0x30];const float* Irradiance;std::uint8_t Gap58[0x10];const std::uint32_t* Matrix;void* Mesh;void* Context;};
static_assert(offsetof(Task_Draw_Layout,Matrix)==0x68 && offsetof(Task_Draw_Layout,Context)==0x78);
struct Draw_Stats_TJ {float Vertices,Calls;std::uint8_t Pad[0x28];};
struct Mesh_Task_Layout {
    void* VTable; std::uint64_t Link; void* Renderable; void* Pass; void* Transform;
    std::uint32_t Flags; std::uint32_t Bounds[4]; std::uint8_t Pad3c[0x14];
    void* Context; std::uint64_t Next; std::uint32_t State; std::uint8_t Pad64[4];
    void* Geometry; std::uintptr_t Mesh; void* Material;
};
static_assert(offsetof(Mesh_Task_Layout, VTable) == 0);
static_assert(offsetof(Mesh_Task_Layout, Link) == 8);
static_assert(offsetof(Mesh_Task_Layout, Renderable) == 0x10);
static_assert(offsetof(Mesh_Task_Layout, Pass) == 0x18);
static_assert(offsetof(Mesh_Task_Layout, Transform) == 0x20);
static_assert(offsetof(Mesh_Task_Layout, Flags) == 0x28);
static_assert(offsetof(Mesh_Task_Layout, Bounds) == 0x2c);
static_assert(offsetof(Mesh_Task_Layout, Context) == 0x50);
static_assert(offsetof(Mesh_Task_Layout, Next) == 0x58);
static_assert(offsetof(Mesh_Task_Layout, State) == 0x60);
static_assert(offsetof(Mesh_Task_Layout, Geometry) == 0x68);
static_assert(offsetof(Mesh_Task_Layout, Mesh) == 0x70);
static_assert(offsetof(Mesh_Task_Layout, Material) == 0x78);
struct Render_Bounds { std::uint32_t Values[4]; };
static_assert(sizeof(Render_Bounds) == 0x10);
// Overlapping context views: the original has independently indexed state stacks.
struct Bounds_Context { std::uint8_t Pad[0xa4]; Render_Bounds Bounds[18]; std::int32_t Index; };
static_assert(offsetof(Bounds_Context, Bounds) == 0xa4);
static_assert(offsetof(Bounds_Context, Index) == 0x1c4);
struct Context_Stack { std::uint8_t Pad[0x248]; void* Entries[17]; std::int32_t Index; };
static_assert(offsetof(Context_Stack, Entries) == 0x248);
static_assert(offsetof(Context_Stack, Index) == 0x2d0);
struct Material_Context { std::uint8_t Pad[0x28]; void* Entries[17]; std::int32_t Index; };
static_assert(offsetof(Material_Context, Entries) == 0x28);
static_assert(offsetof(Material_Context, Index) == 0xb0);

}
bool mesh_inputs::Seal_Sky(mesh_inputs::Frame& inputs,materials::Frame& materials,Render_Task_Context& context,
                           unsigned long long serial,const std::shared_ptr<const Sky_Page>& approved,
                           const mesh_batch::Index* routes) noexcept {
    return inputs.Seal_Sky(context,Mesh_Task_Table,serial,HD_Units_Active() ? nullptr : model::Vertex_Declaration,
        approved,[&](void*& renderer,unsigned hint) noexcept {
            auto* t=frames::capturing;
            if (t && t->serial==serial && t->sky_material && t->sky_geometry==approved)
                materials.Bind(renderer,serial,hint,true);
        },routes);
}
void mesh_inputs::Seal(mesh_inputs::Frame& inputs,materials::Frame& materials,Render_Task_Context& context,unsigned long long serial,const mesh_batch::Index* batches,opaque::Work& groups) noexcept {
    auto trusted=[](const Mesh_Render_Task& task) noexcept {
        auto* child=static_cast<const Renderable*>(task.Base.Task);
        void** table;
        std::memcpy(&table,child,sizeof table);
        if (!table || table!=collision_children::mesh_table.load(std::memory_order_relaxed) ||
            !tick_attachments::Known(child->Parent)) return false;
        const auto* skeleton=static_cast<const Hierarchy_Model*>(child->Parent)->Skeleton;
        return skeleton && skeleton==task.Material && skeleton->Count>0 &&
            tick_attachments::Count(skeleton->Matrices[1])>=unsigned(skeleton->Count);
    };
    auto copy_skin=[](const Mesh_Render_Task& task,void* destination) noexcept {
        const auto* child=static_cast<const Renderable*>(task.Base.Task);
        const auto* model=static_cast<const Hierarchy_Model*>(child->Parent);
        return unsigned(animation::poses::publication.Copy_Palette(*model,destination));
    };
    auto writer=groups.Open(&context);
    if (!inputs.Seal(context,Mesh_Task_Table,serial,trusted,
                     HD_Units_Active() ? nullptr : model::Vertex_Declaration,
                     [&](void*& renderer,unsigned hint) noexcept { materials.Bind(renderer,serial,hint); },batches,&writer,copy_skin))
        std::fprintf(stderr,"Fork mesh inputs unavailable serial=%llu reason=capacity\n",serial);
    else groups.Publish(writer);
}
float* Mesh_Level_Scale() noexcept {static float value=1.0f;return &value;}
void Bind_Mesh_Transforms(void* self) {
 auto* mesh=static_cast<Mesh_Geometry*>(self);std::int32_t count;std::memcpy(&count,mesh->Skin_Indices+0x10,4);
 if(count>0){Transforms().Other_Context=mesh->Skin_Indices;Transforms().Use_Indices=1;}
}
void Bind_Mesh_Transforms_If_Present(void* self){if(self)Bind_Mesh_Transforms(self);}
void* Construct_Mesh_Task_With_Rows(void* self, void* context, void* renderable, std::uintptr_t mesh, void* pass, void* transform,void* rows) {
    auto* task = static_cast<Mesh_Task_Layout*>(self);
    task->Renderable = renderable;
    Install_Base_Render_Task_Table(task);
    task->Pass = pass; task->Transform = transform;
    task->Context = nullptr; task->Link = 0; task->Flags = 0; task->Next = 0; task->State = 0;
    auto* bounds = static_cast<Bounds_Context*>(context);
    for (std::size_t i = 0; i < 4; ++i) task->Bounds[i] = bounds->Bounds[bounds->Index].Values[i];
    auto* stack = static_cast<Context_Stack*>(context);
    task->Context = stack->Entries[stack->Index];
    task->VTable=const_cast<void**>(Mesh_Task_Table);
    task->Geometry = nullptr; task->Mesh = mesh;
    auto* material = static_cast<Material_Context*>(context);
    task->Material = material->Entries[material->Index];
    // alRenderable slot 12, inherited by alHModel/alRenderableMesh and others:
    // 0x14013f890 reads only this and returns this+0x38 after its update.
    using Fn = void* (*)(void*);
    task->Geometry = rows ? rows : (*static_cast<Fn**>(renderable))[12](renderable);
    if (shader_jobs::scene) shader_jobs::scene->Capture(context,task->Geometry);
    if (rigid::active) rigid::active->Capture(context,renderable,task->Geometry);
    return self;
}
void* Construct_Mesh_Render_Task(void* self, void* context, void* renderable, std::uintptr_t mesh, void* pass, void* transform) {
    return Construct_Mesh_Task_With_Rows(self,context,renderable,mesh,pass,transform,nullptr);
}
namespace { struct Commit_Check; }
static std::uintptr_t Draw_Level(void* object,std::uint8_t snapshot,bool deferred,
                                 const mesh_world::Capture* pose=nullptr,
                                 const mesh_inputs::Local* input=nullptr,Commit_Check* check=nullptr);
namespace {
// A pass never retains a native effect pointer or a program across frames.
// A full native packet anchors subsequent compatible draws in this group.
struct Commit_Check {
    programs::Program writes[2];
    unsigned index=0;
    // Validate the producing arena before touching an earlier command.
    // The draw itself carries no backreference to the owner or its results.
    const frames::Tape* owner=frames::capturing;
    const unsigned long long serial=owner ? owner->serial : 0;
    const unsigned long long generation=owner ? owner->generation : 0;
    bool Current(const frames::Tape* tape) const noexcept {
        return tape && tape==owner && tape==frames::capturing &&
            tape->serial==serial && tape->generation==generation;
    }
    const mesh_world::Draw* last=nullptr;
    mesh_world::Register_Map previous{};
    bool interior=false,compacted=false;
    bool Compact(frames::Tape&,frames::Mesh&,const mesh_world::Capture&,std::size_t,const submission::Frame_Bindings&);
    mesh_inputs::Frame::Programs& stats;

    explicit Commit_Check(mesh_inputs::Frame::Programs& out) noexcept : stats(out) {}
    programs::Program* Open() noexcept {
        compacted=false;
        index^=1;
        writes[index].Clear();
        return &writes[index];
    }
    void Close(const mesh_world::Capture& capture,bool inherited,bool clean) noexcept {
        const auto* old=std::exchange(last,nullptr);
        const auto* draw=capture.placed;
        if (!Current(frames::capturing) || capture.serial!=serial || !draw || !draw->pose ||
            !clean || !writes[index].Valid()) {
            ++stats.invalid;
            return;
        }
        const auto& mesh=draw->mesh;
        const auto& pose=*draw->pose;
        mesh_world::Register_Map map{};
        if (!mesh_world::Register_Map::Read(pose,mesh,map)) { ++stats.invalid; return; }
        ++stats.maps;
        // The producer cache still holds the native commit. The packet
        // already has holes where the worker will assemble object outputs.
        alignas(16) float scratch[4*255];
        const unsigned bytes=(mesh.low+mesh.high_count)*16;
        std::memcpy(scratch,mesh.constants,bytes);
        const auto* cache=Device_Cache_Field<float,0xce0>();
        if (!map.Expand(pose,scratch) ||
            std::memcmp(scratch,cache,mesh.low*16) ||
            (mesh.high_count && std::memcmp(scratch+4*mesh.low,cache+4*mesh.high_first,mesh.high_count*16))) {
            ++stats.mismatch;
            return;
        }
        const bool same=old && previous==map && old->mesh.low==mesh.low &&
            old->mesh.high_first==mesh.high_first && old->mesh.high_count==mesh.high_count;
        last=draw;
        previous=map;
        if (!same) return;
        ++stats.pairs;
        if (!writes[index].Same_Bindings(writes[index^1],map)) { ++stats.state; return; }
        if (std::memcmp(mesh.constants,old->mesh.constants,bytes)) { ++stats.registers; return; }
        ++stats.compatible;
        stats.distinct+=std::memcmp(&pose.sampled,&old->pose->sampled,sizeof pose.sampled)!=0;
        stats.inherited+=inherited;
    }
};

bool Commit_Check::Compact(frames::Tape& tape,frames::Mesh& mesh,const mesh_world::Capture& capture,
                           std::size_t before,const submission::Frame_Bindings& native) {
    if (!interior || !last || !Current(&tape) || !tape.offer || tape.source || tape.view_source ||
        capture.serial!=tape.serial || !capture.endpoints.id || mesh.count ||
        ((_mm_getcsr()^tape.controls)&~63u)) return false;
    const auto& base=*last->pose;
    const auto& state=Transforms();
    const unsigned bytes=16*(mesh.low+mesh.high_count);
    if (base.semantics!=capture.semantics ||
        mesh.low!=last->mesh.low || mesh.high_first!=last->mesh.high_first ||
        mesh.high_count!=last->mesh.high_count || !tape.Last_Reservation(mesh.constants,bytes) ||
        std::memcmp(state.World_Rows,capture.sampled,sizeof base.sampled) ||
        std::memcmp(state.View,base.view,sizeof base.view) ||
        std::memcmp(state.Projection,base.projection,sizeof base.projection) ||
        std::memcmp(&capture.inputs,&base.inputs,sizeof base.inputs) ||
        !writes[index].Same_Bindings(writes[index^1],previous)) return false;

    // Retain all native state commands. Only replace the vertex constant
    // payload when the entire effective upload matches, including padding.
    const auto* original=mesh.constants;
    const auto* table=mesh.table;
    mesh_world::Mapped_Draw cmd{std::move(mesh),&base,previous,capture.endpoints,capture.alpha,capture.observe};
    cmd.mesh.constants=last->mesh.constants;
    cmd.mesh.table=nullptr;
    alignas(16) float staging[4*255];
    mesh_world::Snapshot predicted;
    if (cmd.Build(predicted,staging) &&
        !std::memcmp(&predicted.sampled,capture.sampled,sizeof predicted.sampled) &&
        (!cmd.mesh.low || !std::memcmp(staging,native.low,cmd.mesh.low*16)) &&
        (!cmd.mesh.high_count || !std::memcmp(staging+4*cmd.mesh.low,native.high,cmd.mesh.high_count*16))) {
        const auto end=tape.used;
        tape.used=before;
        if (auto* stored=tape.Store("DrawMesh",std::move(cmd))) {
            mesh_world::Mapped_Index::Publish(tape,*stored);
            ++tape.result.mapped_expected;
            ++tape.result.deferred_sources;
            ++tape.result.object_outputs;
            ++stats.compact;
            stats.bytes+=bytes;
            // Keep comparing against the actual template until replaced.
            index^=1;
            compacted=true;
            return true;
        }
        tape.used=end;
    }
    mesh=std::move(cmd.mesh);
    mesh.constants=original;
    mesh.table=table;
    return false;
}
}

template<bool Sealed>
static std::uintptr_t Render_Mesh(void* self,void* argument,std::uintptr_t pass_r8,std::uintptr_t pass_r9,
                                  const mesh_inputs::Local* frozen,materials::Run* run,Commit_Check* check=nullptr,
                                  skin_inputs::Prepared prepared={}) {
    auto* p=static_cast<Task_Draw_Layout*>(self);
    // A nested draw masks the outer palette from its first callback.
    skin_inputs::Binding palette(frozen ? frozen->pool : nullptr,
        frozen ? frozen->palette : skin_inputs::Range{},frozen ? frozen->skeleton : nullptr,
        frozen ? frozen->indices : nullptr,frozen ? frozen->reads : nullptr);
    palette.prepared=prepared;
    mesh_lifetime::Ticket ticket;
    if (mesh_lifetime::active && frames::capturing && rigid::active && rigid::active->Main_Pass()) {
        // Only the task's own renderable can supply the lifetime witness.
        // Save its identity before any effect callback can release it.
        if (frozen) ticket=frozen->ticket;
        else {
            const auto* task=static_cast<const Mesh_Task_Layout*>(self);
            const auto object=reinterpret_cast<std::uintptr_t>(task->Renderable);
            if (object && object+offsetof(Renderable,Transform)==reinterpret_cast<std::uintptr_t>(task->Geometry))
                ticket=mesh_lifetime::active->Observe(task->Renderable);
        }
    }
    // Signature from call site 14015e1c1: RCX and untouched entry RDX/R8/R9; AL tested.
    using Test=std::uint8_t(*)(void*,void*,std::uintptr_t,std::uintptr_t);
    const std::uint8_t snapshot=Sealed ? 0 : (*static_cast<Test**>(p->Renderer))[7](p->Renderer,argument,pass_r8,pass_r9);
    // Three RIP loads at 14015e1cb/d7/e3, checked as the 3x4 identity matrix.
    constexpr std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
    std::uint32_t sampled[12];
    bool interpolate = false;
    rigid::Id sampled_id=0;
    rigid::Pose endpoints;
    sky_facing::Recipe facing;
    float alpha=rigid::fraction;
    auto* geometry=frozen ? frozen->geometry : nullptr;
    if (geometry && (snapshot || frozen->mesh_key!=reinterpret_cast<std::uintptr_t>(p->Mesh) ||
                     (frozen->pool && frozen->skeleton!=p->Context))) {
        ++*frozen->bypass;
        geometry=nullptr;
    }
    // The real mesh address is only an identity for admitted draws. CPU
    // decoding and HD overrides require the original object.
    void* indices=geometry ? const_cast<void*>(frozen->indices) :
        p->Mesh ? static_cast<Mesh_Geometry*>(p->Mesh)->Skin_Indices : nullptr;
    const bool owned_skin=palette.Matches(p->Context,indices);
    if ((motion::active || rigid::active) && !snapshot && p->Mesh && !owned_skin) {
        // Skinned meshes use bone uploads rather than a single rigid transform.
        std::int32_t bones=0;
        if (!geometry) std::memcpy(&bones, static_cast<Mesh_Geometry*>(p->Mesh)->Skin_Indices + 0x10, 4);
        if (!bones) interpolate = rigid::active
            ? rigid::active->Sample(p->Matrix,sampled,&sampled_id,&endpoints,frozen ? frozen->key : 0,&facing) : motion::Sample(p->Matrix,sampled);
    }
    // Static sky rows are already at their current endpoint. Use the
    // freshly sampled camera without creating a synthetic motion sample.
    if (interpolate && sampled_id && endpoints.Fixed_Sky()) alpha=1.f;
    const bool changed=interpolate && (!sampled_id || alpha<1);
    struct Restore_World {
        bool changed;
        std::uint32_t original[12];
        explicit Restore_World(bool enabled, const std::uint32_t* matrix) : changed(enabled) {
            // A shader callback can release the render task before restoration.
            if (changed) std::memcpy(original, matrix, sizeof original);
        }
        ~Restore_World() { if (changed) leaf::Set_Matrix_And_Enable_SQ(original); }
    } restore(changed, changed ? p->Matrix : nullptr);
    leaf::Set_Matrix_And_Enable_SQ(snapshot ? identity : interpolate ? sampled : p->Matrix);
    if(p->Irradiance) Stage_SH_Irradiance(p->Irradiance);
    Transforms().Context=p->Context;
    Transforms().Dirty_Transforms=1;
    if (owned_skin) palette.Activate(Transforms(),indices);
    else if (!geometry) Bind_Mesh_Transforms_If_Present(p->Mesh);
    mesh_world::Capture pose(sampled_id && interpolate ? self : nullptr,endpoints,sampled,alpha);
    if (sampled_id && endpoints.facing) pose.facing=&facing;
    pose.grouped=Sealed;
    pose.observe=motion_check::active && rigid::active && rigid::active->Main_Pass();
    // Signature from call site 14015e22c: RCX renderer, RDX argument, R8 self, EAX count.
    using Count=std::int32_t(*)(void*,void*,void*);
    const auto inherited=Sealed ? run->inherited : 0u;
    if (check) run->commit=check->Open();
    const auto count=Sealed ? int(run->Begin(p->Renderer,argument,self)) :
        (*static_cast<Count**>(p->Renderer))[8](p->Renderer,argument,self);
    // Run::Begin sets previous only after an intact native transaction,
    // including a commit on the same effect and technique.
    if constexpr (Sealed) pose.clean_commit=count==1 && run->previous==p->Renderer;
    for(std::int32_t i=0;i<count;++i) {
        // Signature from call sites 14015e249/261: slot 9 RCX+EDX index, slot 10 RCX only.
        if constexpr (!Sealed) (*static_cast<void(***)(void*,std::int32_t)>(p->Renderer))[9](p->Renderer,i);
        auto* tape=ticket.id && !snapshot ? frames::capturing : nullptr;
        const auto draws=tape ? tape->draws : 0u,meshes=tape ? tape->meshes : 0u;
        if (geometry) ++*frozen->uses;
        const auto status=Draw_Level(geometry ? nullptr : p->Mesh,snapshot,!snapshot && submission::active,
                                     pose.task ? &pose : nullptr,geometry ? frozen : nullptr,
                                     check && run->previous ? check : nullptr);
        if (tape && !status && tape==frames::capturing && mesh_lifetime::active)
            mesh_lifetime::active->Record(ticket,*tape,draws,meshes);
        // Translated snapshot observations must come from a successful
        // consumer draw. An earlier prediction would occupy its history slot.
        if (!i && !status && changed && sampled_id && motion_check::active && rigid::active && !submission::active &&
            !(frames::capturing && frames::capturing->view_source))
            rigid::active->Observe_Mesh(sampled_id,sampled);
        if constexpr (!Sealed) (*static_cast<void(***)(void*)>(p->Renderer))[10](p->Renderer);
    }
    // Signature from tail call 14015e285: RAX forwarded, other integer positions volatile/don't-care.
    using End=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    if constexpr (Sealed) {
        if (check && !check->compacted && pose.serial==frames::Serial())
            check->Close(pose,inherited!=run->inherited,run->previous && count==1);
        return 0;
    }
    return (*static_cast<End**>(p->Renderer))[11](p->Renderer,0,0,0);
}
std::uintptr_t Draw_Mesh_Render_Task(void* self,void* argument,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    const auto* task=static_cast<const Task_Draw_Layout*>(self);
    return Render_Mesh<false>(self,argument,pass_r8,pass_r9,mesh_inputs::Frame::Resolve(self,task->Matrix),nullptr);
}

// Geometry was matched exactly at Seal. Recheck page ownership before
// admitting an isolated draw and again at capture after effect callbacks.
static const mesh_inputs::Pins* Shared_Pins(const frames::Tape& tape,const mesh_inputs::Local* input) noexcept {
    if (!input || !input->page) return nullptr;
    if (input->page==tape.sky_geometry.get())
        return !tape.offer && !tape.source && !tape.view_source && !tape.world.before &&
            input->sky_revision==frames::resource_revision && frames::display_updates.Closed() ? input->geometry : nullptr;
    if (tape.Endpoint_Assets() && tape.tick_geometry.get()==input->page) return input->geometry;
    const auto* owner=tape.Publishing_Assets() ? &tape : tape.View_Assets();
    if (owner && (owner->geometry_page.get()==input->page ||
        (tape.tick_geometry.get()==input->page && owner->tick_geometry==tape.tick_geometry)))
        return input->geometry;
    return nullptr;
}

// Collect a bounded, consecutive part of the current sorted pass. All task
// reads finish before the first binding. Proxies remain local to ACT.
// Capture_Mesh uses tape-owned pins and emits an ordered DrawMesh for
// each draw, with its own timestamps and lifetime ticket. No task, proxy,
// transform context or effect object is passed to the graphics thread.
bool Known_Mesh_Task(const Mesh_Render_Task& task) noexcept {
    return task.Base.VTable==Mesh_Task_Table;
}
unsigned Draw_Opaque_Run(void** first,void** last,void* effect,void* context,
                         const opaque::Range& range,const opaque::Packet* packet) {
    auto* frame=mesh_inputs::Frame::Current(frames::Serial());
    if (!frame || last-first<1 || submission::active || submission::Recording() ||
        !*Alternate_Effect_Bindings_Storage() || !materials::effect.Matches(effect)) return 0;
    static const bool enabled=[]() noexcept {
        try { return development::Background() && development::Environment("EAW_FORK_RIGID_RUNS")=="1"; }
        catch (...) { return false; }
    }();
    auto& asset=*static_cast<alD3dEffect*>(effect);
    const bool allow_single=frames::independent_registers && frames::capturing->tick_geometry &&
                            frames::capturing->tick_material;
    if (!enabled || (!allow_single && last-first<2)) return 0;
    // Hold the worker output even across a reset during a native effect call.
    // Only a complete, rebound local group can consume a prepared palette.
    const auto cache=asset.Cache;
    std::shared_ptr<const skin_runs::Bank> bank;
    if (cache) {
        if (!packet || !range.Local() || !packet->bank) return 0;
        bank=packet->bank;
    }
    const auto eligible=[&]() noexcept {
        return materials::effect.Matches(effect) && asset.Lod && !asset.CPU_Skinning &&
               !asset.Software_Processing && asset.Cache==cache && asset.Technique && materials::d3dx.Matches(asset.Effect);
    };
    if (!eligible()) return 0;
    struct Entry {
        Task_Draw_Layout draw;
        const mesh_inputs::Local* input;
        skin_inputs::Prepared skin;
    } entries[32];
    auto** const list=range.First();
    unsigned count=0;
    while (count<32 && first+count!=last) {
        const auto* task=static_cast<const Mesh_Render_Task*>(first[count]);
        if (!task || task->Base.VTable!=Mesh_Task_Table) break;
        const auto* input=frame->Inspect(*task);
        if (!input || bool(input->pool)!=bool(bank) || !input->geometry ||
            input->mesh_key!=reinterpret_cast<std::uintptr_t>(task->Mesh) ||
            !materials::Rigid_Material(task->Base.Context,effect)) break;
        auto& e=entries[count];
        if (bank) {
            e.skin=bank->Lookup(input->ordinal,input->pool,input->palette);
            if (!e.skin || input->skeleton!=task->Material) break;
        }
        ++count;
        // Only light scale and wind bend read the task ABI (2c..4b).
        // The other operands already reside in the sealed frame arenas.
        e.input=input;
        e.draw.Renderer=task->Base.Context;
        e.draw.Irradiance=static_cast<const float*>(task->Base.SelectedContext);
        e.draw.Matrix=task->Matrix;
        e.draw.Mesh=task->Mesh;
        e.draw.Context=task->Material;
        std::memcpy(e.draw.Gap20+0xc,reinterpret_cast<const std::byte*>(task)+0x2c,32);
    }
    if (!count) return 0;
    // No predecessor or inherited state for a singleton. A supplemental
    // or private descriptor retains its ordinary per-task dispatch.
    if (count==1 && (!allow_single || entries[0].input->page!=frames::capturing->tick_geometry.get() ||
                     !Shared_Pins(*frames::capturing,entries[0].input))) return 0;
    const auto serial=frames::Serial();
    materials::Run run;
    materials::Numeric_Run numeric;
    if (!bank && allow_single && count>=3) {
        numeric.stats=&frame->numeric;
        run.numeric=&numeric;
    }
    Commit_Check check(frame->programs);
    unsigned taken=0,commands=0;
    while (taken<count && serial==frames::Serial() && *Alternate_Effect_Bindings_Storage()) {
        auto& e=entries[taken];
        // A nested binding can replace or reorder the remainder. Check
        // the live queue only on ACT and leave its new suffix to dispatch.
        if (!eligible() || range.First()!=list || range.Last()!=last ||
            reinterpret_cast<std::uintptr_t>(first[taken])!=e.input->task) break;
        const auto* task=static_cast<const Mesh_Render_Task*>(first[taken]);
        if (task->Base.VTable!=Mesh_Task_Table || frame->Inspect(*task)!=e.input ||
            task->Mesh!=e.draw.Mesh || task->Material!=e.draw.Context || task->Base.Context!=e.draw.Renderer ||
            std::memcmp(e.draw.Gap20+0xc,reinterpret_cast<const std::byte*>(task)+0x2c,32) ||
            !materials::Rigid_Material(e.draw.Renderer,effect)) break;
        const auto start=frames::capturing->meshes;
        const auto paid=frames::capturing->result.tick_bindings;
        check.interior=taken+1<count;
        numeric.interior=taken && check.interior;
        if (bank) {
            // Preserve all authored writes before the direct palette upload.
            run.previous=nullptr;
            ++frames::capturing->result.skin.grouped;
        }
        Render_Mesh<true>(&e.draw,context,0,0,e.input,&run,!bank && frames::capturing->offer ? &check : nullptr,e.skin);
        ++taken;
        if (serial!=frames::Serial() || frames::capturing->meshes!=start+1 ||
            (count==1 && frames::capturing->result.tick_bindings!=paid+1)) break;
        ++commands;
    }
    // A synchronous barrier can consume the prefix. Never reissue it.
    if (bank) {
        frame->Skin_Batch(taken,commands,run.inherited,commands!=count);
    } else if (count==1) {
        if (taken) frame->Single(commands==1);
    } else frame->Batch(taken,commands,run.inherited,commands!=count);
    return taken;
}
std::uintptr_t Draw_Mesh_Level(void* object,std::uint8_t snapshot) {
    frames::Barrier("synchronous_mesh");
    return Draw_Level(object,snapshot,false);
}
// Unlike a rigid draw, the prefix is an authored gather of bone rows.
// The arena owns the palette, gather and remaining registers through GPU
// retirement. The same immutable command works on replay and translated views.
struct Skin_Draw {
    frames::Mesh mesh;
    skin_program::Program program;
    bool worker=false;
    HRESULT operator()(IDirect3DDevice9* device) const noexcept {
        alignas(16) float registers[4*255];
        const auto total=mesh.low+mesh.high_count;
        if (total>255 || !program.Expand(mesh.constants,mesh.low,registers)) return D3DERR_INVALIDCALL;
        const unsigned prefix=program.count*3;
        if (total>prefix) std::memcpy(registers+4*prefix,mesh.constants+4*prefix,(total-prefix)*16);
        const auto hr=mesh.Submit(device,registers);
        if (SUCCEEDED(hr) && frames::Tape::executing) {
            auto& stats=frames::Tape::executing->skin;
            ++stats.draws;
            if (worker) {
                if (frames::sample_result) ++stats.repeated;
                else ++stats.submitted;
            }
            stats.replayed+=frames::sample_result!=nullptr;
            stats.roots+=program.roots;
            stats.bones+=program.count-program.roots;
            stats.unique+=program.unique-unsigned(program.roots!=0);
            if (program.count==program.roots) ++stats.root_only;
            else if (!frames::sample_result) {
                // Only fresh draws containing a computed row can witness overlap.
                stats.last=frames::Stamp();
                if (worker) {
                    stats.worker_last=stats.last;
                    if (!stats.worker_first) stats.worker_first=stats.last;
                }
                if (!stats.first) stats.first=stats.last;
            }
        }
        return hr;
    }
};
static bool Record_Skin(frames::Tape& tape,frames::Mesh& mesh,const mesh_inputs::Local& input,
                        const submission::Frame_Bindings& source,float* storage) noexcept {
    const auto* native=source.low;
    auto& stats=tape.result.skin;
    ++stats.attempts;
    auto* binding=skin_inputs::Binding::active;
    if (!binding || !binding->written || !binding->Matches(input.skeleton,input.indices) ||
        binding->source.Rows!=input.pool->matrices+input.palette.first ||
        binding->indices.Values!=input.pool->indices+input.palette.offset) {
        ++stats.unbound;
        return false;
    }
    const auto& range=input.palette;
    const auto total=mesh.low+mesh.high_count;
    if (total>255 || range.count>85 || 3*range.count>mesh.low ||
        (mesh.high_count && mesh.high_first<mesh.low)) {
        ++stats.layout;
        return false;
    }
    skin_program::Program program;
    const bool worker=binding->gathered && binding->prepared;
    if (worker) {
        // Compare the entire effective prefix after native CommitChanges.
        const auto& receipt=binding->prepared;
        if (!native || receipt.program->count!=range.count ||
            std::memcmp(native,receipt.expanded,48*range.count)) {
            ++stats.overwritten;
            return false;
        }
        if (frames::offscreen_worlds) {
            // Verify every effective register against the source independently
            // of the worker's gather, including duplicate and root slots.
            for (unsigned i=0;i<range.count;++i) {
                const auto index=unsigned(binding->indices.Values[i]);
                if (index>=range.rows || std::memcmp(native+12*i,binding->source.Rows[index],48)) {
                    ++stats.overwritten;
                    return false;
                }
            }
        }
        program=*receipt.program;
        std::memcpy(storage,receipt.packed,48*program.unique);
    } else if (!program.Pack(binding->source.Rows,range.rows,binding->indices.Values,range.count,
                             native,mesh.low,storage)) {
        ++stats.overwritten;
        return false;
    }
    const auto prefix=3*range.count;
    if (mesh.low>prefix) std::memcpy(storage+4*prefix,native+4*prefix,(mesh.low-prefix)*16);
    if (mesh.high_count) std::memcpy(storage+4*mesh.low,source.high,mesh.high_count*16);
    Skin_Draw draw{std::move(mesh),program,worker};
    if (tape.Store("DrawMesh",std::move(draw))) {
        ++stats.recorded;
        stats.compiled+=worker;
        return true;
    }
    mesh=std::move(draw.mesh);
    ++stats.capacity;
    return false;
}
// Consume existing cache updates exactly once. The legacy narrow mesh queue
// and full-scene capture are mutually exclusive. Reserve before touching
// bindings so an unsupported range can take the ordinary path intact.
static bool Capture_Mesh(const Mesh_Geometry& geometry,int level,HRESULT& result,
                         const mesh_world::Capture* pose,const mesh_inputs::Local* input,Commit_Check* check) {
    const auto low=*Device_Cache_Field<unsigned,0x18>();
    const auto first=*High_Constant_Begin(),end=*High_Constant_End();
    if (low>255 || end>255 || first<72 || first>end) return false;
    const auto high=end>72 ? end-first : 0;
    const auto& triangles=geometry.Primitive_Levels;
    const auto& vertices=geometry.Vertex_Levels;
    const auto count=geometry.Levels>1 ? triangles.size() : 0;
    if ((!count && geometry.Levels>1 && level>geometry.Levels) || count>256 || (count && vertices.size()<count)) return false;
    auto* declaration=input ? input->geometry->declaration.Get() : model::Vertex_Declaration(static_cast<std::size_t>(geometry.Format));
    if (!declaration || !geometry.Indices || !geometry.Vertices_Buffer) return false;
    const auto before=frames::capturing->used;
    const auto bytes=(low+high)*16;
    auto* storage=static_cast<std::byte*>(frames::Reserve(bytes+count*sizeof(frames::Mesh::Level)));
    if (!storage) return false;
    auto* table=reinterpret_cast<frames::Mesh::Level*>(storage+bytes);
    for (unsigned i=0;i<count;++i) table[i]={vertices.First[i],triangles.First[i]};

    auto& tape=*frames::capturing;
    const auto* shared=Shared_Pins(tape,input);
    submission::Frame_Bindings bindings;
    // Pin private resources before borrowing any cache spans, including
    // cache hits. Cached setters only report binding transitions here.
    bindings.external=true;
    if (!shared) {
        bindings.indices=static_cast<IDirect3DIndexBuffer9*>(geometry.Indices);
        bindings.stream=static_cast<IDirect3DVertexBuffer9*>(geometry.Vertices_Buffer);
        bindings.declaration=declaration;
    }
    // A lazy declaration or resource acquisition may have disturbed
    // the original dirty bounds. No cache operation has been consumed yet.
    if (frames::capturing!=&tape || !tape.Last_Reservation(storage,bytes+count*sizeof(*table)) ||
        low!=*Device_Cache_Field<unsigned,0x18>() || first!=*High_Constant_Begin() ||
        end!=*High_Constant_End()) return false;
    if (shared && tape.sky_geometry.get()==input->page) ++tape.result.sky_bindings;
    else if (shared) ++tape.result.asset_bindings;
    {
        struct Scope {
            explicit Scope(submission::Frame_Bindings& out) { submission::frame=&out; }
            ~Scope() { submission::frame=nullptr; }
        } scope(bindings);
        leaf::Set_Cached_Indices_LY(geometry.Indices);
        leaf::Set_Stream_Source_MS(0,geometry.Vertices_Buffer,0,geometry.Stride);
        leaf::Flush_Vertex_Shader_Constants();
    }
    frames::Mesh mesh{{std::move(bindings.indices),std::move(bindings.stream),std::move(bindings.declaration)},
        shared,bindings.change_indices,bindings.change_stream,false,shared && tape.sky_geometry.get()==input->page,geometry.Stride,{geometry.Vertices,geometry.Primitives},
        geometry.Levels,level,static_cast<unsigned>(count),low,table,
        reinterpret_cast<const float*>(storage),first,high};
    if (shared && tape.tick_geometry.get()==input->page) {
        mesh.paid=true;
        ++tape.result.tick_bindings;
    }
    if (!pose && input && input->palette.paid &&
        Record_Skin(tape,mesh,*input,bindings,reinterpret_cast<float*>(storage))) {
        result=S_OK;
        return true;
    }
    // Moving sources get first refusal on their own immutable register
    // packet. The adjacent template cannot supersede a complete independent
    // upload just because the two native commits have matching static state.
    bool independent=false;
    if (frames::independent_registers && tape.offer && pose) {
        const auto& pair=pose->endpoints;
        if (pair.previous.row[3]!=pair.current.row[3] || pair.previous.row[7]!=pair.current.row[7] ||
            pair.previous.row[11]!=pair.current.row[11]) {
            auto& a=tape.result.admission;
            ++a.moving;
            if (!shared) ++a.private_mesh;
            else if (!check || !pose->grouped) ++a.unsealed;
            else if (!check->writes[check->index].Valid()) ++a.program;
            else independent=true;
        }
    }
    // Copy the exact physical spans once. Even overlapping low/high
    // uploads stay distinct. Restore a provisional packed skin on miss.
    auto copy_ranges=[&] { bindings.Pack(storage,low,high); };
    if (independent) {
        copy_ranges();
        const auto& state=Transforms();
        if (mesh_world::Record_Independent(tape,mesh,*pose,state.World_Rows,state.View,state.Projection,
                                           reinterpret_cast<float*>(storage))) {
            check->last=nullptr;
            check->compacted=true;
            // Planned packed output delta. The proof retains the full native
            // bytes separately until retirement. Only graphics counts success.
            ++check->stats.maps;
            ++check->stats.compact;
            check->stats.bytes+=144;
            result=S_OK;
            return true;
        }
    }
    if (pose && check && check->Compact(tape,mesh,*pose,before,bindings)) {
        result=S_OK;
        return true;
    }
    if (!independent) copy_ranges();
    if (tape.view_open) {
        const auto& state=Transforms();
        if (mesh_world::Share(tape,mesh,pose,state.World_Rows,state.View,state.Projection,
                              reinterpret_cast<float*>(storage),bytes+count*sizeof(*table))) {
            result=S_OK;
            return true;
        }
    }
    if (pose) {
        const auto& state=Transforms();
        const auto reserved=bytes+count*sizeof(*table);
        auto* pass=tape.sky_pass;
        const bool recorded=tape.sky_collecting ?
            pass && pass->Record(tape,mesh,*pose,state.World_Rows,state.View,state.Projection,storage,reserved) :
            (tape.endpoint_pass && mesh_world::Endpoint_Pass::Record(tape,mesh,*pose,state.World_Rows,
                                                                    state.View,state.Projection,storage,reserved)) ||
            mesh_world::Record_Pose(tape,mesh,*pose,state.World_Rows,state.View,state.Projection,storage,reserved)!=nullptr;
        if (recorded) {
            result=S_OK;
            return true;
        }
        if (mesh.sky && (pose->endpoints.id>>60)==9) {
            const bool shader=*Device_Cache_Field<void*,0>()!=nullptr;
            if (mesh_world::Record_Fixed(tape,mesh,*pose,state.World_Rows,shader)) {
                if (pass) ++pass->fixed;
                result=S_OK;
                return true;
            }
            static thread_local unsigned reported=0;
            if (reported<8 || !(tape.frame%512)) {
                if (reported<8) ++reported;
                float reference[3][16];
                rigid::Matrix sampled;
                std::memcpy(&sampled,pose->sampled,sizeof sampled);
                mesh_world::Snapshot::Project(sampled,state.View,state.Projection,mesh_world::Clip,reference);
                unsigned found=0,ambiguous=0;
                for (unsigned j=0;j<4;++j) {
                    mesh_world::Snapshot::Binding binding{};
                    if (mesh_world::Snapshot::Locate(mesh,reference[j%3],binding,j==3)) {
                        found|=1u<<j;
                        if (binding.ambiguous) ambiguous|=1u<<j;
                    }
                }
                std::fprintf(stderr,"Fork sky layout sync=%u serial=%llu low=%u high=%u channels=%u products=%u rows=%u found=%u ambiguous=%u applied=%u level=%d dirty=%u vs=%u upload=%u endpoint=%u recorded=%u current=%u null_vs=%u\n",
                    tape.frame,tape.serial,low,high,pose->semantics,pose->products.available,
                    unsigned(!std::memcmp(&sampled,state.World_Rows,sizeof sampled)),found,ambiguous,
                    pose->applications,pose->technique,pose->world_flushes,unsigned(*Device_Cache_Field<void*,0>()!=nullptr),
                    unsigned(!std::memcmp(reference[0],state.World_Upload,64)),unsigned(pose->alpha==1.f),
                    unsigned(pose->fixed!=nullptr),unsigned(pose->fixed && tape.sky_transform==pose->fixed),
                    unsigned(tape.fixed_vertex));
            }
        }
        if (!tape.sky_collecting && !pose->facing && mesh_world::Record(mesh,*pose,state.World_Rows,state.View,state.Projection,
                                                reinterpret_cast<float*>(storage))) {
            result=S_OK;
            return true;
        }
    }
    if (pose && pose->facing) ++tape.result.sky_fallback;
    if (tape.offer && !pose) {
        mesh_world::Draw draw{std::move(mesh),nullptr};
        if (auto* stored=tape.Store("DrawMesh",std::move(draw))) {
            mesh_world::Library::Publish(tape,stored);
            result=S_OK;
            return true;
        }
        mesh=std::move(draw.mesh);
    }
    // Reserve failure flushes the prefix synchronously. Keep a private
    // pin set in the direct continuation even when the page is retired.
    if (mesh.shared) {
        if (tape.Push("DrawMesh",std::move(mesh))) { result=S_OK; return true; }
        static_cast<mesh_inputs::Pins&>(mesh)=*mesh.shared;
        mesh.shared=nullptr;
    }
    result=frames::Check_Submission(frames::Record("DrawMesh",std::move(mesh)));
    return true;
}
static std::uintptr_t Draw_Level(void* object,std::uint8_t snapshot,bool deferred,
                                 const mesh_world::Capture* pose,const mesh_inputs::Local* input,Commit_Check* check) {
    const auto* self=input ? &input->geometry->view : static_cast<const Mesh_Geometry*>(object);
    auto* pinned=input ? input->geometry->declaration.Get() : nullptr;
    auto& stats=engine::graphics::Statistics_Field<Draw_Stats_TJ,16>()[*engine::graphics::Statistics_Field<std::int32_t,0>()];
    stats.Vertices=static_cast<float>(self->Vertices)+stats.Vertices; stats.Calls+=1.0f;
    if (auto* tape=frames::capturing; tape && tape->sky_pass &&
        (snapshot || !pinned || submission::active || submission::Recording()))
        mesh_world::Sky_Pass::Reject_Mesh(*tape);
    if(snapshot) {
        if(!self->Snapshot) {
            auto* buffer=static_cast<IDirect3DVertexBuffer9*>(self->Vertices_Buffer);
            void* vertices=nullptr;
            const auto prior=frames::Before_Mesh_Read();
            if(FAILED(prior))return static_cast<std::uint32_t>(prior);
            if(FAILED(buffer->Lock(0,0,&vertices,D3DLOCK_READONLY)))throw std::runtime_error("Mesh vertex buffer lock failed");
            struct Unlock {IDirect3DVertexBuffer9* Buffer;~Unlock(){Buffer->Unlock();}} unlock{buffer};
            auto* storage=static_cast<Mesh_Snapshot*>(foundation::Allocate(sizeof(Mesh_Snapshot)));
            Initialize_Mesh_Snapshot(storage);
            try {Decode_Mesh_Snapshot(storage,vertices,self->Vertices,self->Format);}
            catch(...){Clear_Mesh_Snapshot(storage);foundation::Deallocate(storage);throw;}
            static_cast<Mesh_Geometry*>(object)->Snapshot=storage;
        }
        Draw_Mesh_Snapshot(self->Snapshot,self->Indices,static_cast<std::uint32_t>(self->Primitives));
        return 0; // Void tail callee's residual RAX is not a result (rule 5).
    }
    if (!pinned && units::Draw_HD(object)) return 0;
    auto level=self->Levels;
    const bool multiple=level>1;
    if(multiple && self->Scale_Level) {
        float value=static_cast<float>(level)* *Mesh_Level_Scale();
        auto integer=_mm_cvttss_si32(_mm_set_ss(value));
        if(integer!=std::numeric_limits<std::int32_t>::min() && static_cast<float>(integer)!=value)
            value=static_cast<float>(integer-((_mm_movemask_ps(_mm_set1_ps(value)))&1));
        level=_mm_cvttss_si32(_mm_set_ss(value));
        if(level<1) return 0;
    }
    if (multiple) {
        const auto count=self->Primitive_Levels.size();
        if (count && (count>INT_MAX || std::min<std::uint64_t>(level,count-1)>=self->Vertex_Levels.size())) {
            if (frames::Recording()) {
                frames::Barrier("invalid_mesh_levels");
                frames::Check_Submission(D3DERR_INVALIDCALL);
            }
            return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);
        }
    }
    // Only Draw_Mesh_Render_Task discards the HRESULT. The ordinary
    // Draw_Mesh_Level API and HD/snapshot paths stay synchronous.
    if (frames::Recording() && !submission::active && !submission::Recording()) {
        HRESULT status;
        if (Capture_Mesh(*self,level,status,pose,input,check)) return static_cast<std::uint32_t>(status);
        // Unusual level tables and shader ranges retain their ordered
        // individual device commands when capture is still active.
        if (frames::Recording()) ++frames::capturing->legacy_meshes;
    }
    auto* queue=deferred ? submission::active : nullptr;
    if (queue && (*Device_Cache_Field<unsigned,0x18>()>255 || *High_Constant_End()>255 ||
        *High_Constant_Begin()<72 || *High_Constant_Begin()>*High_Constant_End())) {
        queue->Fence();
        queue=nullptr;
    }
    if (queue) submission::recording=&queue->Begin(submission::target);
    leaf::Set_Cached_Indices_LY(self->Indices);
    leaf::Set_Stream_Source_MS(0,self->Vertices_Buffer,0,self->Stride);
    auto* declaration=pinned ? pinned : model::Vertex_Declaration(static_cast<std::size_t>(self->Format));
    if (queue) submission::recording->declaration=declaration;
    else Device()->SetVertexDeclaration(declaration);
    std::int32_t vertices,primitives;
    if(!multiple) { vertices=self->Vertices; primitives=self->Primitives; }
    else {
        auto count=static_cast<std::int32_t>(self->Primitive_Levels.Last-self->Primitive_Levels.First);
        if(count<1) { primitives=(self->Primitives/self->Levels)*level; vertices=(self->Vertices/self->Levels)*level; }
        else { auto i=std::min(level,count-1); primitives=self->Primitive_Levels.First[i]; vertices=self->Vertex_Levels.First[i]; }
    }
    if (queue) {
        leaf::Flush_Vertex_Shader_Constants();
        submission::recording->vertices=vertices;
        submission::recording->triangles=primitives;
        submission::recording=nullptr;
        queue->Commit(submission::has_next);
        return 0;
    }
    return static_cast<std::uint32_t>(leaf::Draw_Indexed_Primitive_NA(4,0,0,static_cast<std::uint32_t>(vertices),0,static_cast<std::uint32_t>(primitives)));
}

}
REIMPL_REPLACE(0x14015e0d0,engine::graphics::Construct_Mesh_Render_Task);
REIMPL_REPLACE(0x14015e1a0,engine::graphics::Draw_Mesh_Render_Task);
REIMPL_REPLACE(0x14013d800,engine::graphics::Bind_Mesh_Transforms_If_Present);
REIMPL_REPLACE(0x140187b10,engine::graphics::Bind_Mesh_Transforms);
REIMPL_REPLACE(0x140187b30,engine::graphics::Draw_Mesh_Level);

namespace engine::graphics {
std::uintptr_t Draw_Primitive_Mesh(void* mesh,unsigned mode,int alternate,int cull,int quality) {
    if(!mesh)return 0;
    frames::Barrier("synchronous_primitive_mesh");
    detail::Primitive_Draw_Scope scope(mode,alternate,cull,quality);
    if(FAILED(scope.Status))return static_cast<std::uint32_t>(scope.Finish(scope.Status));
    return static_cast<std::uint32_t>(scope.Finish(static_cast<HRESULT>(Draw_Mesh_Level(mesh,0))));
}
std::uintptr_t Draw_Effect_Mesh(void* mesh,void* effect) {
    if(!mesh)return 0;if(!effect)return static_cast<std::uint32_t>(E_POINTER);
    frames::Barrier("synchronous_effect_mesh");
    detail::Effect_Draw_Scope scope(effect);
    for(int pass=0;pass<scope.Count;++pass){
        auto result=scope.Begin_Pass(pass);if(FAILED(result))return static_cast<std::uint32_t>(result);
        result=static_cast<HRESULT>(Draw_Mesh_Level(mesh,0));const auto end=scope.End_Pass();
        if(FAILED(result))return static_cast<std::uint32_t>(result);
        if(FAILED(end))return static_cast<std::uint32_t>(end);
    }
    return scope.Finish();
}
}
