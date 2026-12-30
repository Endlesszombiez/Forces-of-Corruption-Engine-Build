#pragma once
#include "rigid_register_map.hpp"

namespace engine::graphics::mesh_world {
// A translated view has its own visibility, sort order, effect programs,
// inherited bindings and register writes. Only the exact matching geometry,
// trajectory and equal float4 values come from the previous display.
struct View_Draw {
    const Draw* source;
    frames::Tape* output;
    const float* delta;
    unsigned mask[8]{};
    bool indices,stream;
    struct Camera {
        float view[16],alpha;
        static const Camera* Intern(frames::Tape& tape,const void* view,float alpha) noexcept {
            auto* last=static_cast<const Camera*>(tape.view_camera);
            if (last && last->alpha==alpha && !std::memcmp(last->view,view,64)) return last;
            auto* next=tape.Optional<Camera>();
            if (next) {
                std::memcpy(next->view,view,64);
                next->alpha=alpha;
                tape.view_camera=next;
            }
            return next;
        }
    };
    const Camera* camera=nullptr;
    unsigned offset=0,matrix=0;
    bool transpose=false,observe=false,moving=false;

    // Compile only a proven register range shared by both views. The second
    // command carries neither the resulting matrix nor a sampled transform.
    // Unrecognized or ambiguous registers use ordinary exact delta encoding.
    void Compile(const frames::Mesh& fresh,const Capture& capture,const void* rows,
                 const void* view,const void* projection) noexcept {
        const auto& base=*source->pose;
        if (!(capture.alpha>base.alpha && capture.alpha<=1) ||
            !(capture.semantics & base.semantics & (Clip|World_View)) ||
            std::memcmp(projection,base.projection,64) ||
            std::memcmp(rows,capture.sampled,sizeof(rigid::Matrix)) ||
            ((_mm_getcsr()^output->controls)&~63u)) return;
        rigid::Matrix target;
        if (capture.alpha==1) target=base.endpoints.current;
        else if (!base.endpoints.Interpolate(capture.alpha,target)) return;
        if (std::memcmp(rows,&target,sizeof target)) return;
        float old[3][16],next[3][16];
        // The first view's register output is sealed before a translated
        // tape can be pinned. Use that exact matrix for its matching
        // semantic, including the original upload orientation.
        const auto& output_span=base.output;
        const auto* packed=output_span.registers;
        if (packed && output_span.matrix) {
            if (output_span.transpose) math::Matrix_Transpose(old[output_span.matrix],packed);
            else std::memcpy(old[output_span.matrix],packed,64);
        } else base.Matrices(base.sampled,old);
        Snapshot::Reference(capture,target,view,projection,next);
        float camera_view[16];
        std::memcpy(camera_view,view,64);
        for (unsigned i=2;i>0;--i) {
            if (!(base.semantics & capture.semantics & (1u<<i))) continue;
            if (packed && output_span.matrix && i!=output_span.matrix)
                base.Matrices(base.sampled,old);
            Snapshot::Binding from{},to{};
            if (!Snapshot::Locate(source->mesh,old[i],from) || from.ambiguous ||
                !Snapshot::Locate(fresh,next[i],to) || to.ambiguous ||
                from.offset!=to.offset || from.transpose!=to.transpose) continue;
            bool moved=false,translated=false,changed=false;
            for (unsigned k=0;k<16;++k) {
                if (!std::isfinite(old[i][k]) || !std::isfinite(next[i][k])) return;
                changed|=old[i][k]!=next[i][k];
                if (k>=12 && k<15) translated|=camera_view[k]!=base.view[k];
                if (k<12 && k%4==3) moved|=target.row[k]!=base.sampled.row[k];
            }
            camera=Camera::Intern(*output,view,capture.alpha);
            if (!camera) return;
            offset=to.offset;
            matrix=i;
            transpose=to.transpose;
            observe=capture.observe;
            moving=moved && translated && changed;
            return;
        }
    }

    unsigned Pack(const float* fresh,float* packed) noexcept {
        const auto& base=source->mesh;
        unsigned count=0;
        for (unsigned i=0;i<base.low+base.high_count;++i) {
            if (camera && i>=offset && i<offset+4) continue;
            if (!std::memcmp(base.constants+4*i,fresh+4*i,16)) continue;
            mask[i/32]|=1u<<(i%32);
            std::memmove(packed+4*count++,fresh+4*i,16);
        }
        return count;
    }
    void Expand(float* out) const noexcept {
        const auto& base=source->mesh;
        unsigned read=0;
        for (unsigned i=0;i<base.low+base.high_count;++i) {
            const auto* from=mask[i/32]&(1u<<(i%32)) ? delta+4*read++ : base.constants+4*i;
            std::memcpy(out+4*i,from,16);
        }
    }
    // Write all four omitted registers before submitting the draw. Never
    // submit the previous view on an inconsistent trajectory.
    bool Project(float* packed,rigid::Matrix& target) const noexcept {
        const auto& base=*source->pose;
        if (camera->alpha==1.f) target=base.endpoints.current;
        else if (!base.endpoints.Interpolate(camera->alpha,target)) return false;
        Snapshot sample=base;
        std::memcpy(sample.view,camera->view,64);
        float calculated[3][16];
        sample.Matrices(target,calculated);
        auto* destination=packed+4*offset;
        if (transpose) math::Matrix_Transpose(destination,calculated[matrix]);
        else std::memcpy(destination,calculated[matrix],64);
        return true;
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float packed[4*255];
        Expand(packed);
        rigid::Matrix target;
        if (camera && !Project(packed,target)) return D3DERR_INVALIDCALL;
        const auto hr=source->mesh.Submit_View(device,packed,indices,stream);
        if (FAILED(hr)) return hr;
        const auto at=moving && observe ? frames::Stamp() : 0;
        auto& stats=output->result;
        ++stats.view_meshes;
        if (camera) {
            const auto& base=*source->pose;
            ++stats.view_poses;
            ++stats.world_draws;
            if (base.endpoints.id>>63) ++stats.tick_worlds;
            else if (base.endpoints.id>>62) ++stats.derived_worlds;
            if (moving) {
                ++stats.view_moved;
                if (at) output->Observe(base.endpoints.id,target.row,at);
            }
        } else if (source->pose) ++stats.world_rejected;
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};

// A fresh viewpoint can change visibility and material state. Keep the
// ordered native state transitions and an exact delta as a local fallback.
// ACT copies only owned operands here. The graphics owner performs trajectory
// sampling, layout resolution, projection and object-space vector transforms.
// The source is the CPU-complete, GPU-pinned first view of this same tick.
struct Projected_View {
    View_Draw native;
    const View_Draw::Camera* camera=nullptr;
    rigid::Matrix expected;
    Object_Inputs inputs;
    bool observe=false;

    bool Capture_View(const Capture& capture,const void* rows,const void* view,const void* projection) noexcept {
        const auto& pose=*native.source->pose;
        auto& tape=*native.output;
        if (!pose.endpoints.id || capture.serial!=tape.serial ||
            !(capture.alpha>pose.alpha && capture.alpha<=1) || capture.semantics!=pose.semantics ||
            !(pose.semantics&(Clip|World_View)) || (pose.semantics&~(Supported|Eye|Light)) ||
            ((pose.semantics&Light) && capture.inputs.light_lanes!=pose.inputs.light_lanes) ||
            std::memcmp(projection,pose.projection,64) || std::memcmp(rows,capture.sampled,sizeof expected) ||
            ((_mm_getcsr()^tape.controls)&~63u)) return false;
        // Library::Find already checked both endpoints. A laser and a rigid
        // object must not reuse one another's temporal interpretation.
        if (pose.endpoints.laser!=capture.endpoints.laser) return false;
        camera=View_Draw::Camera::Intern(tape,view,capture.alpha);
        if (!camera) return false;
        std::memcpy(&expected,rows,sizeof expected);
        inputs=capture.inputs;
        observe=capture.observe;
        return true;
    }

    // Resolve all declared dynamic channels or none. Never patch an
    // unrelated fourth lane in a float3, or cross the gap in a split upload.
    // Do not change the native fallback until the entire layout is proven.
    bool Build(float* packed,rigid::Matrix& target,bool& moved) const noexcept {
        const auto& mesh=native.source->mesh;
        const auto& source=*native.source->pose;
        if (camera->alpha==1.f) target=source.endpoints.current;
        else if (!source.endpoints.Interpolate(camera->alpha,target)) return false;
        if (std::memcmp(&target,&expected,sizeof target)) return false;
        frames::Mesh fresh{};
        fresh.low=mesh.low;
        fresh.high_first=mesh.high_first;
        fresh.high_count=mesh.high_count;
        fresh.constants=packed;
        if (source.channels && source.channels->valid) {
            // The first submission proved its complete layout before
            // publication. Only project the new view and resolve its actual
            // spans. A changed span falls back to the fresh native delta.
            Snapshot::Channels proof{};
            bool changed=false;
            if (!source.Resolve(fresh,target,camera->view,inputs,proof,packed,&mesh,&changed)) return false;
            bool translated=false,moving=false;
            for (unsigned i=0;i<3;++i) {
                translated|=camera->view[12+i]!=source.view[12+i];
                moving|=target.row[4*i+3]!=source.sampled.row[4*i+3];
            }
            moved=translated && moving && changed;
            return true;
        }
        const unsigned semantics=source.semantics;
        float prior_matrices[3][16],matrices[3][16],eye[4],light[4],old_eye[4],old_light[4];
        source.Matrices(source.sampled,prior_matrices);
        Snapshot::Project(target,camera->view,source.projection,semantics,matrices);
        float* old[]={prior_matrices[0],prior_matrices[1],prior_matrices[2],old_eye,old_light};
        float* next[]={matrices[0],matrices[1],matrices[2],eye,light};
        if (semantics&(Eye|Light)) {
            Snapshot sample{};
            sample.semantics=semantics;
            sample.inputs=inputs;
            if (!source.Object_Vectors(old[0],old[3],old[4]) ||
                !sample.Object_Vectors(next[0],next[3],next[4])) return false;
        }
        Snapshot::Binding slots[5]{};
        bool changed=false;
        for (unsigned i=0;i<5;++i) {
            if (!(semantics&(1u<<i))) continue;
            auto& b=slots[i];
            Snapshot::Binding prior{};
            if (i<3) {
                if (!Snapshot::Locate(mesh,old[i],prior,i==0) || prior.ambiguous ||
                    !Snapshot::Locate(fresh,next[i],b,i==0) || b.ambiguous ||
                    prior.transpose!=b.transpose || prior.registers!=b.registers) return false;
                if (i) for (unsigned k=0;k<16;++k) changed|=old[i][k]!=next[i][k];
            } else {
                const unsigned lanes=i==3 ? 4u : inputs.light_lanes;
                if (!Snapshot::Locate_Vector(mesh,old[i],lanes,prior) ||
                    !Snapshot::Locate_Vector(fresh,next[i],lanes,b)) return false;
            }
            if (prior.offset!=b.offset) return false;
            for (unsigned k=0;k<b.lanes;++k)
                if (!std::isfinite(mesh.constants[4*b.offset+k]) || !std::isfinite(packed[4*b.offset+k])) return false;
            for (unsigned j=0;j<i;++j) {
                const auto& a=slots[j];
                if (a.registers && a.offset<b.offset+b.registers && b.offset<a.offset+a.registers) return false;
            }
        }
        bool translated=false,moving=false;
        for (unsigned i=0;i<3;++i) {
            translated|=camera->view[12+i]!=source.view[12+i];
            moving|=target.row[4*i+3]!=source.sampled.row[4*i+3];
        }
        moved=moving && translated && changed;
        for (unsigned i=0;i<5;++i) {
            const auto& b=slots[i];
            if (!b.registers) continue;
            if (b.transpose) math::Matrix_Transpose(next[i],next[i]);
            std::memcpy(packed+4*b.offset,next[i],b.lanes*sizeof(float));
        }
        return true;
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float packed[4*255];
        native.Expand(packed);
        rigid::Matrix target;
        bool moved=false;
        const bool valid=Build(packed,target,moved);
        const auto hr=native.source->mesh.Submit_View(device,packed,native.indices,native.stream);
        if (FAILED(hr)) return hr;
        const auto at=moved && observe ? frames::Stamp() : 0;
        auto& stats=native.output->result;
        ++stats.projected_submitted;
        ++stats.view_meshes;
        if (!valid) {
            ++stats.projected_fallback;
            ++stats.world_rejected;
            return hr;
        }
        ++stats.projected_exact;
        if (const auto* channels=native.source->pose->channels; channels && channels->valid) {
            ++stats.channels.translated;
            stats.channels.moved+=moved;
        }
        ++stats.view_poses;
        ++stats.world_draws;
        const auto id=native.source->pose->endpoints.id;
        if (id>>63) ++stats.tick_worlds;
        else if (id>>62) ++stats.derived_worlds;
        if (moved) {
            ++stats.projected_moved;
            ++stats.view_moved;
            if (at) {
                if (!stats.projected_at) stats.projected_at=at;
                native.output->Observe(id,target.row,at);
            }
        }
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};

// Compact source draws have no materialized upload of their own. Only
// retain their immutable command, never a pointer to worker scratch.
struct Mapped_Index {
    const Mapped_Draw* entries[512]{};
    static void Publish(frames::Tape& tape,const Mapped_Draw& draw) noexcept {
        if (!tape.offer) return;
        if (!tape.mesh_index) tape.mesh_index=tape.Optional<Library>();
        auto* library=static_cast<Library*>(tape.mesh_index);
        if (!library) return;
        if (!library->mapped) library->mapped=tape.Optional<Mapped_Index>();
        if (!library->mapped) return;
        const auto key=Library::Key(draw.mesh,draw.pair.id);
        for (unsigned i=0;i<8;++i) {
            auto& entry=library->mapped->entries[(key+i)&511];
            if (!entry) { entry=&draw; return; }
        }
    }
    const Mapped_Draw* Find(const frames::Mesh& mesh,rigid::Id id) const noexcept {
        const auto key=Library::Key(mesh,id);
        for (unsigned i=0;i<8;++i) {
            const auto* entry=entries[(key+i)&511];
            if (!entry) break;
            if (entry->pair.id==id && Library::Same(entry->mesh,mesh)) return entry;
        }
        return nullptr;
    }
};

// Independent source format for moving objects without a compatible
// neighbor. The earlier native commit, including all pixel state, stays
// in order. No static lane is inherited. Only publish after the graphics
// decoder exactly reproduces the entire effective native upload.
inline bool Record_Independent(frames::Tape& tape,const frames::Mesh& mesh,const Capture& capture,
                               const void* rows,const void* view,const void* projection,
                               float* storage) noexcept {
    auto& rejected=tape.result.admission;
    const auto& pair=capture.endpoints;
    if (!mesh.shared || !tape.Publishing_Assets() || capture.serial!=tape.serial ||
        !capture.grouped || !pair.id ||
        mesh.count || mesh.low>255 || mesh.high_count>255-mesh.low ||
        (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
        mesh.low+mesh.high_count<=9 || !storage || mesh.constants!=storage ||
        ((_mm_getcsr()^tape.controls)&~63u)) { ++rejected.layout; return false; }
    if (capture.semantics!=(World|Clip|Eye|Light)) {
        ++rejected.semantics;
        capture.channels=true;
        return false;
    }
    if (pair.previous.row[3]==pair.current.row[3] && pair.previous.row[7]==pair.current.row[7] &&
        pair.previous.row[11]==pair.current.row[11]) return false;
    const auto bytes=16*(mesh.low+mesh.high_count);
    if (!tape.Last_Reservation(storage,bytes)) { ++rejected.layout; return false; }
    Snapshot pose{};
    if (!pair.Interpolate(capture.alpha,pose.sampled) || std::memcmp(&pose.sampled,rows,sizeof pose.sampled) ||
        std::memcmp(&pose.sampled,capture.sampled,sizeof pose.sampled)) { ++rejected.pose; return false; }
    pose.semantics=capture.semantics;
    pose.inputs=capture.inputs;
    float reference[3][16];
    Snapshot::Reference(capture,pose.sampled,view,projection,reference);
    Snapshot::Binding clip{};
    if (!Snapshot::Locate(mesh,reference[2],clip) || clip.ambiguous) { ++rejected.clip; return false; }
    alignas(16) float scratch[4*255],packed[4*255];
    std::memcpy(scratch,storage,bytes);
    auto layout=mesh;
    layout.constants=scratch;
    pose.output={scratch+4*clip.offset,2,tape.controls,clip.transpose};
    Register_Map map;
    if (!pose.Compile_Object(layout,reference[0],clip,scratch) || !Register_Map::Read(pose,layout,map)) {
        ++rejected.object;
        return false;
    }
    unsigned w=0;
    if (!map.Static_Registers(storage,packed,w,false)) { ++rejected.registers; return false; }
    const auto saved=tape.optional_used;
    auto* last=tape.pose_camera;
    const auto* camera=Pose_Camera::Intern(tape,view,projection);
    auto* own=camera ? tape.Optional<Mapped_Draw::Independent>() : nullptr;
    if (own) {
        *own={camera,&tape.result,capture.inputs,w};
        Mapped_Draw cmd{mesh,nullptr,map,pair,capture.alpha,capture.observe,own};
        cmd.mesh.table=nullptr;
        cmd.mesh.constants=packed;
        if (cmd.Build(pose,scratch) && !std::memcmp(scratch,storage,bytes)) {
            cmd.mesh.constants=storage;
            tape.used-=144;
            if (auto* stored=tape.Store("DrawMesh",std::move(cmd))) {
                std::memcpy(storage,packed,bytes-144);
                Mapped_Index::Publish(tape,*stored);
                ++tape.result.independent_expected;
                ++tape.result.mapped_expected;
                ++tape.result.deferred_sources;
                ++tape.result.object_outputs;
                return true;
            }
            tape.used+=144;
            ++rejected.capacity;
        } else ++rejected.registers;
    } else ++rejected.capacity;
    tape.optional_used=saved;
    tape.pose_camera=last;
    return false;
}

// Translated views retain their actual state operations and bind flags.
// Validate against the fresh native upload before removing it. The worker
// reconstructs all object lanes from the source pose and new camera, plus
// bounded exceptions for unrelated parameters changed by this view.
struct Mapped_View {
    const Mapped_Draw* source=nullptr;
    frames::Tape* output=nullptr;
    const View_Draw::Camera* camera=nullptr;
    Object_Inputs inputs{};
    struct Patch { unsigned at; float value[4]; };
    const Patch* changes=nullptr;
    unsigned count=0;
    bool indices=false,stream=false,observe=false,moving=false;

    bool Project(Snapshot& pose,const void* view,float alpha,const Object_Inputs& values,float* packed) const noexcept {
        if (!source->Base(pose)) return false;
        pose.endpoints=source->pair;
        pose.alpha=alpha;
        pose.inputs=values;
        std::memcpy(pose.view,view,sizeof pose.view);
        if (alpha==1.f) pose.sampled=source->pair.current;
        else if (!source->pair.Interpolate(alpha,pose.sampled)) return false;
        return source->Registers(pose,packed);
    }
    bool Compile(const frames::Mesh& fresh,const Capture& capture,const void* rows,
                 const void* view,const void* projection) noexcept {
        if (!source || !output || !source->mesh.constants || !fresh.constants ||
            capture.serial!=output->serial || !capture.endpoints.id || fresh.count ||
            !(capture.alpha>source->alpha && capture.alpha<=1.f) ||
            !Library::Same(source->mesh,fresh) || fresh.low>255 || fresh.high_count>255-fresh.low ||
            ((_mm_getcsr()^output->controls)&~63u)) return false;
        Snapshot base;
        if (!source->Base(base)) return false;
        const auto& pair=source->pair;
        const auto& other=capture.endpoints;
        if (pair.id!=other.id || pair.laser!=other.laser ||
            std::memcmp(&pair.previous,&other.previous,sizeof pair.previous) ||
            std::memcmp(&pair.current,&other.current,sizeof pair.current) ||
            capture.semantics!=base.semantics || std::memcmp(projection,base.projection,64)) return false;

        Snapshot pose;
        alignas(16) float staged[4*255];
        if (!Project(pose,view,capture.alpha,capture.inputs,staged) ||
            std::memcmp(rows,&pose.sampled,sizeof pose.sampled) ||
            std::memcmp(capture.sampled,&pose.sampled,sizeof pose.sampled)) return false;
        Patch pending[16];
        unsigned n=0;
        for (unsigned i=0;i<fresh.low+fresh.high_count;++i) {
            auto* expected=fresh.constants+4*i;
            if (!std::memcmp(expected,staged+4*i,16)) continue;
            if (n==16) return false;
            auto& patch=pending[n++];
            patch.at=i;
            const auto physical=i<fresh.low ? i : fresh.high_first+(i-fresh.low);
            for (unsigned lane=0;lane<4;++lane) {
                if (source->map.Dynamic(physical,lane)) {
                    if (std::memcmp(expected+lane,staged+4*i+lane,4)) return false;
                    patch.value[lane]=0;
                } else std::memcpy(patch.value+lane,expected+lane,4);
            }
        }

        rigid::Matrix prior;
        if (!pair.Interpolate(source->alpha,prior)) return false;
        bool translated=false,moved=false;
        for (unsigned i=0;i<3;++i) {
            translated|=pose.view[12+i]!=base.view[12+i];
            moved|=prior.row[4*i+3]!=pose.sampled.row[4*i+3];
        }
        if (translated && moved) {
            float old[3][16],next[3][16];
            base.Matrices(prior,old);
            pose.Matrices(pose.sampled,next);
            for (unsigned i=0;i<16;++i) moving|=old[2][i]!=next[2][i];
        }
        auto* data=n ? output->Optional<Patch>(n) : nullptr;
        if (n && !data) return false;
        camera=View_Draw::Camera::Intern(*output,view,capture.alpha);
        if (!camera) return false;
        if (n) std::memcpy(data,pending,n*sizeof(Patch));
        changes=data;
        count=n;
        inputs=capture.inputs;
        observe=capture.observe;
        indices=fresh.change_indices;
        stream=fresh.change_stream;
        return true;
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float packed[4*255];
        Snapshot pose;
        if (!camera || !Project(pose,camera->view,camera->alpha,inputs,packed)) return D3DERR_INVALIDCALL;
        const auto& mesh=source->mesh;
        for (unsigned i=0;i<count;++i) {
            const auto& patch=changes[i];
            const auto reg=patch.at<mesh.low ? patch.at : mesh.high_first+(patch.at-mesh.low);
            for (unsigned lane=0;lane<4;++lane)
                if (!source->map.Dynamic(reg,lane)) std::memcpy(packed+4*patch.at+lane,patch.value+lane,4);
        }
        const auto status=mesh.Submit_View(device,packed,indices,stream);
        if (FAILED(status)) return status;
        auto& stats=output->result;
        if (source->own) {
            ++stats.independent_views;
            stats.independent_moved+=moving;
        }
        ++stats.mapped_view_draws;
        ++stats.view_meshes;
        ++stats.view_poses;
        ++stats.world_draws;
        if (pose.endpoints.id>>63) ++stats.tick_worlds;
        else if (pose.endpoints.id>>62) ++stats.derived_worlds;
        if (moving) {
            ++stats.mapped_view_moved;
            ++stats.view_moved;
            if (observe) {
                const auto at=frames::Stamp();
                if (source->own && !stats.independent_at) stats.independent_at=at;
                output->Observe(pose.endpoints.id,pose.sampled.row,at);
            }
        }
        return status;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};

// Called with the last reservation still private. Reclaim its duplicate LOD
// table and registers only if the compact command fits.
inline bool Share(frames::Tape& tape,frames::Mesh& mesh,const Capture* capture,
                  const void* rows,const void* view,const void* projection,
                  float* storage,std::size_t reserved) noexcept {
    const auto* old=tape.view_source;
    if (!tape.view_open || !old || !old->mesh_index || old->source || old->view_source ||
        old->generation!=tape.generation || old->serial+1!=tape.serial || old->frame!=tape.frame ||
        old->device!=tape.device || mesh.low>255 || mesh.high_count>255-mesh.low ||
        (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
        reserved!=16*(mesh.low+mesh.high_count)+mesh.count*sizeof(*mesh.table) ||
        mesh.constants!=storage || !tape.Last_Reservation(storage,reserved)) return false;
    const auto& library=*static_cast<const Library*>(old->mesh_index);
    if (capture && library.mapped && old->result.mapped_expected &&
        old->result.mapped_expected==old->result.mapped_draws) {
        ++tape.result.mapped_candidates;
        if (const auto* command=library.mapped->Find(mesh,capture->endpoints.id)) {
            const auto used=tape.used,optional=tape.optional_used;
            auto* camera=tape.view_camera;
            Mapped_View draw{command,&tape};
            if (draw.Compile(mesh,*capture,rows,view,projection)) {
                tape.used-=reserved;
                if (tape.Push("DrawMesh",draw)) {
                    ++tape.result.mapped_view_expected;
                    return true;
                }
                tape.used=used;
                ++tape.result.mapped_capacity;
            } else ++tape.result.mapped_rejected;
            tape.optional_used=optional;
            tape.view_camera=camera;
        } else ++tape.result.mapped_unmatched;
    }
    const auto* entry=library.Find(mesh,capture);
    if (!entry) return false;
    View_Draw draw{entry,&tape,storage,{},mesh.change_indices,mesh.change_stream};
    // Stage the delta separately until Store succeeds. Failed admission
    // leaves all original ranges intact, including the removed matrix.
    const auto saved=tape.optional_used;
    auto* last=tape.view_camera;
    alignas(16) float delta[4*255];
    const auto before=tape.used;
    if (frames::independent_registers && capture && mesh.paid && entry->mesh.paid &&
        tape.View_Assets()==old && tape.tick_geometry && old->tick_geometry==tape.tick_geometry) {
        Projected_View projected{draw};
        if (projected.Capture_View(*capture,rows,view,projection)) {
            const auto n=projected.native.Pack(storage,delta);
            tape.used=before-reserved+16*n;
            if (tape.Push("DrawMesh",projected)) {
                if (n) std::memcpy(storage,delta,16*n);
                ++tape.result.projected_planned;
                return true;
            }
            tape.used=before;
            tape.optional_used=saved;
            tape.view_camera=last;
        }
    }
    if (capture && capture->serial==tape.serial)
        draw.Compile(mesh,*capture,rows,view,projection);
    const auto count=draw.Pack(storage,delta);
    tape.used=before-reserved+16*count;
    if (tape.Push("DrawMesh",draw)) {
        if (count) std::memcpy(storage,delta,16*count);
        return true;
    }
    tape.used=before;
    tape.optional_used=saved;
    tape.view_camera=last;
    return false;
}
}
