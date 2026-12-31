#pragma once
#include "mesh_world.hpp"
#include "transparent_pass.hpp"

namespace engine::graphics::mesh_world {
// Successful playback of this command implies the matching earlier world
// upload succeeded. A failed device command stops subsequent ordinary draws.
struct Sky_Fixed_Draw {
    static constexpr auto sky_command=frames::Tape::Sky_Kind::Fixed;
    frames::Mesh mesh;
    rigid::Id id;
    template<class Device> HRESULT Submit(Device* device,frames::Tape::Result& stats) const noexcept {
        const auto hr=stats.sky_sorted.ready && !frames::Tape::Playback::In_Range()
            ? mesh.Submit_View(device,mesh.constants,true,true) : mesh.Submit(device);
        if (SUCCEEDED(hr)) {
            Record_World_Draw(stats,id);
            ++stats.sky_fixed;
        }
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out.result);
    }
};
inline bool Record_Fixed(frames::Tape& tape,frames::Mesh& mesh,const Capture& capture,
                         const void* rows,bool cached_shader) noexcept {
    if (!mesh.sky || !mesh.shared || !capture.fixed || capture.fixed!=tape.sky_transform ||
        frames::capturing!=&tape || capture.serial!=tape.serial || tape.offer || tape.source ||
        tape.view_source || tape.world.before || !tape.sky_geometry || capture.semantics ||
        capture.applications!=1 || capture.world_flushes!=1 || capture.technique || cached_shader ||
        !tape.fixed_vertex ||
        (capture.endpoints.id>>60)!=9 || capture.fixed->pose.id!=capture.endpoints.id ||
        std::memcmp(capture.sampled,rows,sizeof(rigid::Matrix))) return false;
    Sky_Fixed_Draw draw{std::move(mesh),capture.endpoints.id};
    if (tape.Push("DrawMesh",std::move(draw))) return true;
    mesh=std::move(draw.mesh);
    return false;
}

// A pose outside the retimed world keeps its captured alpha on body replay.
// Each successful submission belongs to its own destination tape.
// Capture a camera once per run and omit the sampled object and the final
// matrix from each packet. D3D effects on ACT still supply the ABI reference
// when choosing the register span. Only the graphics owner fills the hole.
struct Pose_Camera {
    float view[16],projection[16];
    static const Pose_Camera* Intern(frames::Tape& tape,const void* v,const void* p) noexcept {
        auto* last=static_cast<const Pose_Camera*>(tape.pose_camera);
        if (last && !std::memcmp(last->view,v,64) && !std::memcmp(last->projection,p,64)) return last;
        auto* value=tape.Optional<Pose_Camera>();
        if (value) {
            std::memcpy(value->view,v,64);
            std::memcpy(value->projection,p,64);
            tape.pose_camera=value;
        }
        return value;
    }
};
// Graphics output. Match a complete matrix within one actual upload span.
// Never let a repeated or symmetric matrix choose an arbitrary destination.
struct Pose_Patch {
    float matrix[16];
    unsigned offset;
    bool Compile(const frames::Mesh& mesh,const rigid::Matrix& target,
                 const Pose_Camera& camera,unsigned semantics) noexcept {
        float projected[3][16];
        Snapshot::Project(target,camera.view,camera.projection,semantics,projected);
        for (int i=2;i>=0;--i) {
            Snapshot::Binding binding{};
            if (!(semantics&(1u<<i)) || !Snapshot::Locate(mesh,projected[i],binding) || binding.ambiguous)
                continue;
            for (float x:projected[i]) if (!std::isfinite(x)) return false;
            offset=binding.offset;
            if (binding.transpose) math::Matrix_Transpose(matrix,projected[i]);
            else std::memcpy(matrix,projected[i],64);
            return true;
        }
        return false;
    }
    void Expand(const frames::Mesh& mesh,float* upload) const noexcept {
        const auto pos=offset*4;
        const auto end=4*(mesh.low+mesh.high_count);
        if (pos) std::memcpy(upload,mesh.constants,pos*sizeof(float));
        std::memcpy(upload+pos,matrix,64);
        if (end>pos+16) std::memcpy(upload+pos+16,mesh.constants+pos+16,(end-pos-16)*sizeof(float));
    }
};

inline bool Owned_Ranges(const frames::Tape& tape,const frames::Mesh& mesh,
                         const std::byte* storage,std::size_t reserved) noexcept {
    if (!storage || mesh.constants!=reinterpret_cast<const float*>(storage) ||
        !tape.Last_Reservation(storage,reserved) || mesh.low>255 || mesh.high_count>255-mesh.low ||
        (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count))) return false;
    const auto bytes=16u*(mesh.low+mesh.high_count);
    return bytes>=64 && mesh.count<=256 && reserved==bytes+mesh.count*sizeof(*mesh.table) &&
        (!mesh.count || mesh.table==reinterpret_cast<const frames::Mesh::Level*>(storage+bytes));
}

// One ordered graphics command verifies every programmable sky upload
// before the first draw. Each entry retains the full native spans so an
// interrupted seal or any mismatched row can fall back as a group. The
// fixed-function WORLD command stays at its original position.
struct Sky_Pass {
    using Tape=frames::Tape;
    static constexpr unsigned limit=32;
    enum Status : unsigned { Open=1, Ready, Incomplete, Capacity, Identity, Pose, Layout, Untyped, Nested, Fetch };
    using Patch=Pose_Patch;
    struct Entry {
        static constexpr auto sky_command=Tape::Sky_Kind::Mesh;
        frames::Mesh mesh;
        rigid::Pose endpoints;
        rigid::Matrix sampled;
        float alpha;
        unsigned semantics;
        const Pose_Camera* camera;
        const sky_facing::Recipe* facing;
        Patch* output;

        Status Compile() const noexcept {
            rigid::Matrix target;
            if (facing) {
                if (!facing->Expand(target.row) || std::memcmp(&target,&endpoints.current,sizeof target)) return Pose;
            } else if (alpha==1.f) target=endpoints.current;
            else if (!endpoints.Interpolate(alpha,target)) return Pose;
            if (std::memcmp(&target,&sampled,sizeof target)) return Pose;
            return output->Compile(mesh,target,*camera,semantics) ? Ready : Layout;
        }
        template<class Device> HRESULT Submit(Device* device,Tape::Result& stats) const noexcept {
            if (stats.sky_status!=Ready || Tape::Playback::In_Range()) {
                if (facing) ++stats.sky_fallback;
                return mesh.Submit(device);
            }
            alignas(16) float upload[4*255];
            output->Expand(mesh,upload);
            // Cache hits on ACT cannot stand in for the first binding
            // on graphics, including after a primitive or a fixed mesh.
            const auto hr=mesh.Submit_View(device,upload,true,true);
            if (SUCCEEDED(hr)) {
                ++stats.sky_compiled;
                ++stats.pose_draws;
                Record_World_Draw(stats,endpoints.id);
                if (facing) {
                    if (facing->kind==6) ++stats.sky_projected;
                    else ++stats.sky_relative;
                }
            }
            return hr;
        }
        HRESULT operator()(Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
            return Submit(device,out.result);
        }
    };
    const Entry* entries[limit]{};
    unsigned long long serial,generation,revision;
    unsigned frame,start,legacy,used=0,fixed=0;
    unsigned draw_start=0;
    Tape::Pass_Totals before{};
    frames::Transparent_Pass::Sky sorted;
    Status status=Open;

    Status Check(const Tape::Playback& out) const noexcept {
        if (status==Fetch) out.result.sky_sorted.fetch_error=frames::sky_fetch::Cursor::Uploads;
        if (status!=Ready) return status;
        if (out.serial!=serial || out.generation!=generation || out.frame!=frame || ((_mm_getcsr()^out.controls)&~63u))
            return Identity;
        for (unsigned i=0;i<used;++i) {
            const auto result=entries[i]->Compile();
            if (result!=Ready) return result;
        }
        if (!sorted.Compile(out.result.sky_sorted))
            return out.result.sky_sorted.fetch_error ? Fetch : Layout;
        return Ready;
    }
    struct Prepare {
        const Sky_Pass* plan;
        HRESULT operator()(Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
            out.result.sky_sorted={};
            out.result.sky_planned=plan->used;
            out.result.sky_begin=frames::Stamp();
            out.result.sky_status=plan->Check(out);
            // State blocks may restore an external stream frequency. Inspect
            // actual state here on graphics, before any program draw runs.
            auto& stream=out.result.sky_sorted;
            HRESULT hr=S_OK;
            // Mesh-only groups also issue indexed draws.
            if (stream.ready) {
                UINT frequency=0;
                hr=device ? device->GetStreamSourceFreq(0,&frequency) : D3DERR_INVALIDCALL;
                if (FAILED(hr) || frequency!=1) {
                    stream={};
                    stream.fetch_error=frames::sky_fetch::Cursor::Binding;
                    out.result.sky_status=Fetch;
                }
            }
            out.result.sky_end=frames::Stamp();
            return hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET ? hr : S_OK;
        }
    };
    static void Begin(Tape& tape) noexcept {
        if (!frames::independent_registers || !tape.sky_geometry || tape.sky_pass || tape.sky_collecting ||
            tape.sky_claimed || tape.result.sky_bindings || tape.offer || tape.source || tape.view_source || tape.world.before) return;
        const auto saved=tape.optional_used;
        // Cover even allocation failure and private mesh pins. Do not
        // let individual draws silently re-enter ACT register planning.
        tape.sky_claimed=true; // One preparation and one result per destination.
        tape.sky_collecting=true;
        auto* plan=tape.Optional<Sky_Pass>();
        if (!plan || !tape.Store_Primary("PrepareSky",Prepare{plan})) {
            tape.optional_used=saved;
            tape.result.sky_status=Capacity;
            return;
        }
        plan->serial=tape.serial;
        plan->generation=tape.generation;
        plan->frame=tape.frame;
        plan->revision=frames::resource_revision;
        plan->start=tape.meshes;
        plan->draw_start=tape.draws;
        plan->before=tape.packed;
        plan->legacy=tape.legacy_meshes;
        tape.Begin_Sky_Block();
        tape.sky_pass=plan;
        tape.sky_uploads=&plan->sorted.uploads;
    }
    static void Reject_Mesh(Tape& tape) noexcept {
        if (tape.sky_pass && tape.sky_pass->status==Open) tape.sky_pass->status=Incomplete;
    }
    static void Interrupt(Tape& tape) noexcept {
        // A nested scene may emit only primitive draws, which would
        // otherwise look like valid input to the outer stream.
        if (tape.sky_pass && tape.sky_pass->status==Open) tape.sky_pass->status=Nested;
    }
    static void Seal(Tape& tape,bool complete=true) noexcept {
        tape.sky_collecting=false;
        tape.sky_uploads=nullptr;
        auto* plan=std::exchange(tape.sky_pass,nullptr);
        if (!plan || plan->status!=Open) return;
        if (!complete || tape.generation!=plan->generation || tape.frame!=plan->frame ||
            tape.serial!=plan->serial || plan->revision!=frames::resource_revision ||
            tape.offer || tape.source || tape.view_source || tape.endpoint_only || tape.world.before ||
            tape.begins!=1 || tape.ends || !tape.sky_geometry || !frames::display_updates.Closed()) {
            plan->status=Identity;
            return;
        }
        const unsigned total=plan->used+plan->fixed;
        const unsigned draws=tape.packed.draws-plan->before.draws;
        const unsigned ops=tape.packed.ops-plan->before.ops;
        if (!plan->used || total!=tape.result.sky_bindings || total!=tape.meshes-plan->start ||
            plan->legacy!=tape.legacy_meshes || tape.malformed || tape.rejected) plan->status=Incomplete;
        else if (total+draws!=tape.draws-plan->draw_start || tape.packed.capacity!=plan->before.capacity)
            plan->status=Untyped;
        // Failed catalogue insertion deliberately leaves the original
        // upload on the tape. Diagnose it before the slot count mismatch.
        else if (plan->sorted.uploads.invalid) plan->status=Fetch;
        else if (!plan->sorted.Seal(tape,ops,draws)) plan->status=Capacity;
        else {
            bool exhausted=false;
            plan->status=tape.Close_Sky_Block(plan->used,plan->fixed,plan->sorted.uploads.count,
                                              plan->sorted.Runs(),exhausted) ? Ready : exhausted ? Capacity : Untyped;
        }
    }
    bool Record(Tape& tape,frames::Mesh& mesh,const Capture& capture,const void* rows,
                const void* view,const void* projection,std::byte* storage,std::size_t reserved) noexcept {
        if (used==limit) { status=Capacity; return false; }
        const unsigned mask=capture.semantics&Supported;
        const auto& pose=capture.endpoints;
        if (status!=Open || !view || !projection || !mesh.sky || !mesh.shared || !mask ||
            tape.serial!=serial || capture.serial!=serial || tape.generation!=generation ||
            tape.frame!=frame || frames::capturing!=&tape || tape.offer || tape.source || tape.view_source ||
            tape.world.before || !storage || !capture.sampled || !rows || std::memcmp(capture.sampled,rows,48) ||
            ((_mm_getcsr()^tape.controls)&~63u) || !Owned_Ranges(tape,mesh,storage,reserved) ||
            (capture.facing ? !pose.facing || capture.alpha!=1.f || (pose.id>>60)!=4 :
                              pose.facing || (pose.id>>60)!=9)) return false;
        const auto saved=tape.optional_used;
        auto* prior=tape.pose_camera;
        auto* camera=Pose_Camera::Intern(tape,view,projection);
        auto* output=tape.Optional<Patch>();
        auto* facing=capture.facing ? tape.Optional<sky_facing::Recipe>() : nullptr;
        if (camera && output && (!capture.facing || facing)) {
            if (facing) *facing=*capture.facing;
            Entry draw{std::move(mesh),pose,{},capture.alpha,mask,camera,facing,output};
            std::memcpy(&draw.sampled,rows,sizeof draw.sampled);
            if (auto* placed=tape.Store("DrawMesh",std::move(draw))) {
                entries[used++]=placed;
                return true;
            }
            mesh=std::move(draw.mesh);
        }
        tape.optional_used=saved;
        tape.pose_camera=prior;
        status=Capacity;
        return false;
    }
};

// Recorder only. A synchronous prefix may have already consumed and
// retired the unsealed program. Never touch its storage after a callback
// without checking both the active tape and the recording serial.
class Sky_Collection {
    frames::Tape* owner=nullptr;
    unsigned long long serial=0;
public:
    Sky_Collection()=default;
    Sky_Collection(const Sky_Collection&)=delete;
    void Begin(frames::Tape& tape) noexcept {
        if (owner || tape.sky_collecting || frames::capturing!=&tape) return;
        Sky_Pass::Begin(tape);
        if (tape.sky_collecting) {
            owner=&tape;
            serial=tape.serial;
        }
    }
    void Close(bool complete) noexcept {
        if (owner && frames::capturing==owner && owner->serial==serial)
            Sky_Pass::Seal(*owner,complete);
        owner=nullptr;
    }
    ~Sky_Collection() { Close(false); }
};

// A one-use tactical display has fresh view and effect state. ACT records
// untouched native ranges and exact tick poses. One command prepares every
// patch on graphics before the first phase. Neither the preparation order
// nor a failed match can change the order of physical draws.
struct Endpoint_Pass {
    using Tape=frames::Tape;
    // Only clean one-pass rigid commits can supply a complete object
    // program. The arena reserves an independent output, never a view of
    // the native register file. Preparation runs before any phase starts.
    struct Object {
        Object_Inputs inputs;
        float* registers;
    };
    struct Output : Pose_Patch {
        bool valid=false,complete=false,affine=false;
        unsigned retained=0;
    };
    struct Entry {
        frames::Mesh mesh;
        rigid::Id id;
        rigid::Matrix current;
        unsigned semantics;
        const Pose_Camera* camera;
        Output* output;
        const Object* object;
        Entry* next=nullptr;

        void Compile(Tape::Result::Fresh& stats) const noexcept {
            auto& patch=*output;
            if (object) {
                Snapshot pose{};
                pose.semantics=semantics;
                std::memcpy(pose.projection,camera->projection,sizeof pose.projection);
                Snapshot::Channels layout{};
                if (pose.Resolve(mesh,current,camera->view,object->inputs,layout,object->registers)) {
                    patch.affine=layout.slots[0].registers==3;
                    patch.retained=layout.static_lanes;
                    patch.complete=patch.valid=true;
                    ++stats.compiled;
                    return;
                }
                ++stats.objects.unresolved;
            } else ++stats.objects.unsupported;
            // A partial proof retains all other native constants. It can
            // witness a pose, never a complete set of object channels.
            patch.valid=patch.Compile(mesh,current,*camera,semantics&Supported);
            if (patch.valid) ++stats.compiled;
            else ++stats.layout;
        }

        template<class Device> HRESULT Submit(Device* device,Tape::Playback& out) const noexcept {
            auto& r=out.result;
            auto& stats=r.fresh;
            if (!output->valid || stats.identity || !stats.end || Tape::Playback::In_Range())
                return mesh.Submit(device);
            alignas(16) float partial[4*255];
            if (!output->complete) output->Expand(mesh,partial);
            const float* upload=output->complete ? object->registers : partial;
            // The closed pass binds its first use and resolves changes
            // itself. Preserve ACT's flags there for conflict detection.
            const auto hr=frames::Pass_Bindings::active ? mesh.Submit(device,upload) :
                mesh.Submit_View(device,upload,true,true);
            if (SUCCEEDED(hr)) {
                stats.last=frames::Stamp();
                if (!stats.submitted++) stats.first=stats.last;
                if (output->complete) {
                    auto& o=stats.objects;
                    if (!o.complete++) o.first=stats.last;
                    o.last=stats.last;
                    const auto* active=frames::Pass_Bindings::active;
                    o.phase+=active && active->stats==&r.phase;
                    o.matrices+=unsigned(bool(semantics&World))+unsigned(bool(semantics&World_View))+
                                unsigned(bool(semantics&Clip));
                    o.affine+=output->affine;
                    o.eyes+=bool(semantics&Eye);
                    o.lights+=bool(semantics&Light);
                    o.triples+=(semantics&Light) && object->inputs.light_lanes==3;
                    o.retained+=output->retained;
                    o.dynamic+=4*(mesh.low+mesh.high_count)-output->retained;
                }
                Record_World_Draw(r,id);
                ++r.pose_draws;
                ++r.pose_endpoints;
                r.endpoint_id=id;
                r.paid_endpoint=true;
            }
            return hr;
        }
        HRESULT operator()(Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
            return Submit(device,out);
        }
    };
    Entry *first=nullptr,*last=nullptr;
    unsigned long long serial,generation,sequence,revision;
    unsigned frame,controls;
    bool sealed=false;

    void Prepare_All(Tape::Playback& out) const noexcept {
        auto& r=out.result.fresh;
        if (!r.planned) return;
        r.begin=frames::Stamp();
        if (!sealed || out.serial!=serial || out.generation!=generation || out.frame!=frame ||
            ((out.controls^controls)&~63u) || ((_mm_getcsr()^controls)&~63u) || Tape::Playback::In_Range())
            r.identity=r.planned;
        else {
            for (const auto* draw=first;draw;draw=draw->next) draw->Compile(r);
        }
        r.end=frames::Stamp();
    }
    struct Prepare {
        const Endpoint_Pass* plan;
        HRESULT operator()(Tape::Playback& out,IDirect3DDevice9*) const noexcept {
            plan->Prepare_All(out);
            return S_OK;
        }
    };
    static void Begin(Tape& tape) noexcept {
        if (!frames::independent_registers || frames::capturing!=&tape || tape.endpoint_pass ||
            !tape.Endpoint_Assets() || !tape.paid_sequence || tape.begins!=1 || tape.ends) return;
        const auto saved=tape.optional_used;
        auto* plan=tape.Optional<Endpoint_Pass>();
        if (!plan || !tape.Store_Primary("PrepareEndpoints",Prepare{plan})) {
            tape.optional_used=saved;
            ++tape.result.fresh.capacity;
            return;
        }
        plan->serial=tape.serial;
        plan->generation=tape.generation;
        plan->sequence=tape.paid_sequence;
        plan->revision=tape.revision;
        plan->frame=tape.frame;
        plan->controls=tape.controls;
        tape.endpoint_pass=plan;
    }
    bool Current(const Tape& tape) const noexcept {
        return frames::capturing==&tape && tape.Endpoint_Assets() && tape.serial==serial &&
            tape.generation==generation && tape.frame==frame && tape.paid_sequence==sequence &&
            tape.revision==revision && !tape.malformed && tape.begins==1 && !tape.ends &&
            !((tape.controls^controls)&~63u) && !((_mm_getcsr()^controls)&~63u);
    }
    static void Seal(Tape& tape) noexcept {
        if (auto* plan=tape.endpoint_pass) plan->sealed=plan->Current(tape);
    }
    static bool Record(Tape& tape,frames::Mesh& mesh,const Capture& capture,const void* rows,
                       const void* view,const void* projection,std::byte* storage,std::size_t reserved) noexcept {
        auto* plan=tape.endpoint_pass;
        const auto& pose=capture.endpoints;
        const unsigned mask=capture.semantics&Supported;
        if (!plan || plan->sealed || !mesh.paid || !mesh.shared || mesh.sky || !mask ||
            (pose.id>>62)!=2 || (pose.id>>60)==9 || pose.facing || capture.facing || capture.alpha!=1.f ||
            capture.serial!=plan->serial || !plan->Current(tape) || !view || !projection ||
            !rows || !capture.sampled || std::memcmp(rows,&pose.current,sizeof pose.current) ||
            std::memcmp(capture.sampled,&pose.current,sizeof pose.current) ||
            !Owned_Ranges(tape,mesh,storage,reserved)) return false;
        const auto saved=tape.optional_used;
        auto* prior=tape.pose_camera;
        const auto* camera=Pose_Camera::Intern(tape,view,projection);
        auto* output=tape.Optional<Output>();
        if (camera && output) {
            const auto semantics=capture.semantics;
            Object* object=nullptr;
            if (capture.grouped && capture.clean_commit && capture.applications==1 && capture.technique>0 &&
                (semantics&(Clip|World_View)) && !(semantics&~(Supported|Eye|Light))) {
                const auto mark=tape.optional_used;
                auto* value=tape.Optional<Object>();
                auto* data=value ? tape.Optional<float>(4*(mesh.low+mesh.high_count)) : nullptr;
                if (data) {
                    *value={capture.inputs,data};
                    object=value;
                } else {
                    tape.optional_used=mark;
                    ++tape.result.fresh.capacity;
                }
            }
            Entry draw{std::move(mesh),pose.id,pose.current,semantics,camera,output,object};
            if (auto* placed=tape.Store("DrawMesh",std::move(draw))) {
                if (plan->last) plan->last->next=placed;
                else plan->first=placed;
                plan->last=placed;
                ++tape.result.fresh.planned;
                return true;
            }
            mesh=std::move(draw.mesh);
        }
        tape.optional_used=saved;
        tape.pose_camera=prior;
        ++tape.result.fresh.capacity;
        return false;
    }
};

struct Pose_Draw {
    frames::Mesh mesh;
    rigid::Id id;
    rigid::Matrix current;
    const rigid::Matrix* previous;
    const Pose_Camera* camera;
    float alpha;
    unsigned offset,matrix;
    bool transpose;
    const sky_facing::Recipe* facing=nullptr;

    bool Expand(float* upload) const noexcept {
        rigid::Matrix target;
        if (facing) {
            if (!facing->Expand(target.row)) return false;
        } else if (alpha==1.f) target=current;
        else if (!previous || !rigid::Pose{id,*previous,current}.Interpolate(alpha,target)) return false;
        float matrices[3][16];
        Snapshot::Project(target,camera->view,camera->projection,1u<<matrix,matrices);
        const unsigned total=mesh.low+mesh.high_count;
        if (offset) std::memcpy(upload,mesh.constants,16*offset);
        auto* at=upload+4*offset;
        if (transpose) math::Matrix_Transpose(at,matrices[matrix]);
        else std::memcpy(at,matrices[matrix],64);
        if (total>offset+4) std::memcpy(at+16,mesh.constants+4*offset,16*(total-offset-4));
        return true;
    }
    template<class Device> HRESULT Submit(Device* device,frames::Tape::Result& stats) const noexcept {
        alignas(16) float upload[4*255];
        if (!Expand(upload)) return D3DERR_INVALIDCALL;
        const auto status=mesh.Submit(device,upload);
        if (SUCCEEDED(status)) {
            Record_World_Draw(stats,id);
            ++stats.pose_draws;
            if (facing) {
                if (facing->kind==6) ++stats.sky_projected;
                else ++stats.sky_relative;
            } else if (alpha==1.f && (id>>60)!=9) {
                ++stats.pose_endpoints;
                stats.endpoint_id=id;
                stats.paid_endpoint=mesh.paid && mesh.shared;
            }
        }
        return status;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out.result);
    }
};

// The reservation is still private. Store() first acquires its complete
// closure, so a capacity miss can restore both arenas and the original LODs.
inline Pose_Draw* Record_Pose(frames::Tape& tape,frames::Mesh& mesh,const Capture& capture,
                              const void* rows,const void* view,const void* projection,
                              std::byte* storage,std::size_t reserved) noexcept {
    const unsigned supported=capture.semantics&Supported;
    if (tape.offer || tape.source || tape.view_source || frames::capturing!=&tape ||
        capture.serial!=tape.serial || !capture.endpoints.id || !supported ||
        ((_mm_getcsr()^tape.controls)&~63u) || !Owned_Ranges(tape,mesh,storage,reserved)) return nullptr;
    const auto bytes=16u*(mesh.low+mesh.high_count);
    rigid::Matrix target;
    if (capture.facing) {
        if (!mesh.sky || !mesh.shared || capture.alpha!=1.f || !capture.endpoints.facing ||
            (capture.endpoints.id>>60)!=4 || !capture.facing->Expand(target.row) ||
            std::memcmp(&target,&capture.endpoints.current,sizeof target)) return nullptr;
    } else if (capture.endpoints.facing) return nullptr;
    else if (capture.alpha==1.f) target=capture.endpoints.current;
    else if (!capture.endpoints.Interpolate(capture.alpha,target)) return nullptr;
    if (std::memcmp(rows,&target,sizeof target) || std::memcmp(capture.sampled,&target,sizeof target)) return nullptr;
    float reference[3][16];
    Snapshot::Reference(capture,target,view,projection,reference);
    for (int i=2;i>=0;--i) {
        Snapshot::Binding binding{};
        if (!(supported&(1u<<i)) || !Snapshot::Locate(mesh,reference[i],binding) || binding.ambiguous) continue;
        for (float x:reference[i]) if (!std::isfinite(x)) return nullptr;
        auto* last_camera=tape.pose_camera;
        const auto saved=tape.optional_used;
        auto* camera=Pose_Camera::Intern(tape,view,projection);
        if (!camera) return nullptr;
        rigid::Matrix* previous=nullptr;
        sky_facing::Recipe* facing=nullptr;
        if (capture.facing) {
            facing=tape.Optional<sky_facing::Recipe>();
            if (!facing) {
                tape.pose_camera=last_camera;
                tape.optional_used=saved;
                return nullptr;
            }
            *facing=*capture.facing;
        } else if (capture.alpha!=1.f) {
            previous=tape.Optional<rigid::Matrix>();
            if (!previous) {
                tape.pose_camera=last_camera;
                tape.optional_used=saved;
                return nullptr;
            }
            *previous=capture.endpoints.previous;
        }
        auto* first=storage+16*binding.offset;
        const auto remaining=reserved-16*binding.offset-64;
        auto* table=mesh.table;
        std::byte original[64];
        std::memcpy(original,first,64);
        std::memmove(first,first+64,remaining);
        tape.used-=64;
        mesh.table=mesh.count ? reinterpret_cast<const frames::Mesh::Level*>(storage+bytes-64) : nullptr;
        if (bytes==64) mesh.constants=nullptr;
        Pose_Draw draw{std::move(mesh),capture.endpoints.id,facing ? rigid::Matrix{} : capture.endpoints.current,
                       previous,camera,capture.alpha,binding.offset,unsigned(i),binding.transpose,facing};
        if (auto* placed=tape.Store("DrawMesh",std::move(draw))) return placed;
        mesh=std::move(draw.mesh);
        mesh.constants=reinterpret_cast<const float*>(storage);
        mesh.table=table;
        std::memmove(first+64,first,remaining);
        std::memcpy(first,original,64);
        tape.used+=64;
        tape.pose_camera=last_camera;
        tape.optional_used=saved;
        return nullptr;
    }
    return nullptr;
}
}
