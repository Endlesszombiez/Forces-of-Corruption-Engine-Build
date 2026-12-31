#pragma once
#include "rigid_register_map.hpp"

namespace engine::graphics::frames {
inline const mesh_world::Draw* Tape::Phase::World_Draw(const Tape& t) noexcept {
    const auto* c=Prior(t);
    return c && c->world_draw ? &static_cast<const Item<mesh_world::Draw>*>(c)->action : nullptr;
}
}

namespace engine::graphics::mesh_world {
// A translated view has its own visibility, sort order, effect programs,
// inherited bindings and register writes. Only the exact matching geometry,
// trajectory and equal float4 values come from the previous display.
struct View_Draw {
    const Draw* source;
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
    void Compile(frames::Tape& tape,const frames::Mesh& fresh,const Capture& capture,const void* rows,
                 const void* view,const void* projection) noexcept {
        const auto& base=*source->pose;
        if (!(capture.alpha>base.alpha && capture.alpha<=1) ||
            !(capture.semantics & base.semantics & (Clip|World_View)) ||
            std::memcmp(projection,base.projection,64) ||
            std::memcmp(rows,capture.sampled,sizeof(rigid::Matrix)) ||
            ((_mm_getcsr()^tape.controls)&~63u)) return;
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
            camera=Camera::Intern(tape,view,capture.alpha);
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
    template<class Device> HRESULT Submit(Device* device,const frames::Tape::Playback& out) const noexcept {
        alignas(16) float packed[4*255];
        Expand(packed);
        rigid::Matrix target;
        if (camera && !Project(packed,target)) return D3DERR_INVALIDCALL;
        const auto hr=source->mesh.Submit_View(device,packed,indices,stream);
        if (FAILED(hr)) return hr;
        const auto at=moving && observe ? frames::Stamp() : 0;
        auto& stats=out.result;
        ++stats.view_meshes;
        if (camera) {
            const auto& base=*source->pose;
            ++stats.view_poses;
            Record_World_Draw(stats,base.endpoints.id);
            if (moving) {
                ++stats.view_moved;
                if (at) out.Observe(base.endpoints.id,target.row,at);
            }
        } else if (source->pose) ++stats.world_rejected;
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out);
    }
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
    // Only invariant lanes are borrowed from the pinned source. Keep a
    // compact copy of material data if any static lane changed this view.
    const float* statics=nullptr;
    bool compact=false;

    bool Pack_Channels(frames::Tape& tape,const float* fresh) noexcept {
        const auto& p=*native.source->pose;
        const auto* layout=p.Layout();
        if (!layout || !layout->Matches(native.source->mesh,p.semantics) || !fresh) return false;
        const auto* prior=native.source->mesh.constants;
        for (unsigned i=0;i<layout->gap_count;++i) {
            const auto g=layout->gaps[i];
            if (!std::memcmp(prior+g.start,fresh+g.start,4*g.length)) continue;
            auto* storage=tape.Optional<float>(layout->static_lanes);
            if (!storage) return false;
            statics=storage;
            for (unsigned j=0;j<layout->gap_count;++j) {
                const auto run=layout->gaps[j];
                std::memcpy(storage,fresh+run.start,4*run.length);
                storage+=run.length;
            }
            break;
        }
        compact=true;
        return true;
    }

    // No native destination upload or delta is available to this routine.
    // The pinned source map fixes every dynamic lane, including split
    // uploads and the fourth light component belonging to the material.
    bool Reconstruct(float* out,rigid::Matrix* sampled=nullptr) const noexcept {
        const auto& p=*native.source->pose;
        const auto* layout=p.Layout();
        if (!compact || !camera || !layout || !layout->Matches(native.source->mesh,p.semantics)) return false;
        rigid::Matrix rows;
        if (camera->alpha==1.f) rows=p.endpoints.current;
        else if (!p.endpoints.Interpolate(camera->alpha,rows)) return false;
        if (std::memcmp(&rows,&expected,sizeof rows)) return false;
        float matrices[3][16],eye[4],light[4];
        Snapshot::Project(rows,camera->view,p.projection,p.semantics,matrices);
        if (p.semantics&(Eye|Light)) {
            Snapshot vectors{};
            vectors.inputs=inputs;
            vectors.semantics=p.semantics;
            if (!vectors.Object_Vectors(matrices[0],eye,light)) return false;
        }
        const float* values[]={matrices[0],matrices[1],matrices[2],eye,light};
        for (unsigned i=0;i<5;++i) {
            if (!(p.semantics&(1u<<i))) continue;
            const auto& slot=layout->slots[i];
            if (i<3 && slot.transpose) math::Matrix_Transpose(matrices[i],matrices[i]);
            if (i==4 && slot.lanes!=inputs.light_lanes) return false;
            for (unsigned j=0;j<slot.lanes;++j) if (!std::isfinite(values[i][j])) return false;
            std::memcpy(out+4*slot.offset,values[i],4*slot.lanes);
        }
        auto* cursor=statics;
        for (unsigned i=0;i<layout->gap_count;++i) {
            const auto g=layout->gaps[i];
            std::memcpy(out+g.start,cursor ? cursor : layout->payload+g.start,4*g.length);
            if (cursor) cursor+=g.length;
        }
        if (sampled) *sampled=rows;
        return true;
    }

    // Verify a second, independent native capture before drawing. A byte
    // match alone is insufficient if a matrix now aliases another binding.
    bool Verify_Channels(const float* generated,const float* oracle,const rigid::Matrix& target,
                         bool& moved) const noexcept {
        const auto& p=*native.source->pose;
        const auto& base=native.source->mesh;
        if (std::memcmp(generated,oracle,16*(base.low+base.high_count))) return false;
        frames::Mesh fresh{};
        fresh.low=base.low;
        fresh.high_first=base.high_first;
        fresh.high_count=base.high_count;
        fresh.constants=oracle;
        float matrices[3][16];
        Snapshot::Project(target,camera->view,p.projection,p.semantics,matrices);
        bool changed=false;
        for (unsigned i=0;i<5;++i) {
            if (!(p.semantics&(1u<<i))) continue;
            const auto& slot=p.Layout()->slots[i];
            Snapshot::Binding check{};
            if (i<3) {
                if (!Snapshot::Locate(fresh,matrices[i],check,i==0) || check.ambiguous) return false;
            } else if (!Snapshot::Locate_Vector(fresh,generated+4*slot.offset,slot.lanes,check)) return false;
            if (check.offset!=slot.offset || check.registers!=slot.registers ||
                check.transpose!=slot.transpose || check.lanes!=slot.lanes) return false;
            if (i==1 || i==2)
                for (unsigned j=0;j<slot.lanes;++j)
                    changed|=generated[4*slot.offset+j]!=base.constants[4*slot.offset+j];
        }
        bool translated=false,moving=false;
        for (unsigned i=0;i<3;++i) {
            translated|=camera->view[12+i]!=p.view[12+i];
            moving|=target.row[4*i+3]!=p.sampled.row[4*i+3];
        }
        moved=translated && moving && changed;
        return true;
    }

    bool Capture_View(frames::Tape& tape,const Capture& capture,const void* rows,const void* view,const void* projection) noexcept {
        const auto& pose=*native.source->pose;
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
        if (!camera) {
            if (pose.channels && pose.channels->valid) ++tape.result.compact.capacity;
            return false;
        }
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
    template<class Device> HRESULT Submit(Device* device,const frames::Tape::Playback& out,
                                         const float* oracle=nullptr) const noexcept {
        alignas(16) float packed[4*255];
        // A typed slot retains its fresh upload directly. Other commands
        // retain the exact delta. Neither is input to reconstruction.
        alignas(16) float generated[4*255];
        rigid::Matrix target;
        const bool built=compact && Reconstruct(generated,&target);
        if (!oracle) {
            native.Expand(packed);
            oracle=packed;
        } else if (!compact) return D3DERR_INVALIDCALL;
        bool moved=false;
        const auto& mesh=native.source->mesh;
        const bool valid=compact ? built && Verify_Channels(generated,oracle,target,moved)
                                 : Build(packed,target,moved);
        const auto hr=mesh.Submit_View(device,compact && valid ? generated : oracle,native.indices,native.stream);
        if (FAILED(hr)) return hr;
        const auto at=moved && observe ? frames::Stamp() : 0;
        auto& stats=out.result;
        ++stats.projected_submitted;
        if (compact && native.source->pose->rigid_layout) {
            stats.rigid_layouts.submitted+=valid;
            stats.rigid_layouts.failed+=!valid;
        } else if (compact) {
            if (valid) {
                ++stats.compact.submitted;
                stats.compact.moved+=moved;
                if (at && !stats.compact.first) stats.compact.first=at;
            } else ++stats.compact.failed;
        }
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
        const auto id=native.source->pose->endpoints.id;
        Record_World_Draw(stats,id);
        if (moved) {
            ++stats.projected_moved;
            ++stats.view_moved;
            if (at) {
                if (!stats.projected_at) stats.projected_at=at;
                out.Observe(id,target.row,at);
            }
        }
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out);
    }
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
            if (entry->Ready() && entry->pair.id==id && Library::Same(entry->mesh,mesh)) return entry;
        }
        return nullptr;
    }
};

// The immutable first-view upload and the graphics output have separate
// reservations. ACT indexes the final address but cannot use it until the
// CPU join. Only a successful draw seals the map and compact static data.
// Later views pin this tape for both CPU submission and GPU retirement.
struct Independent_Source {
    Mapped_Draw draw;
    Mapped_Draw::Independent state;
    rigid::Matrix expected;
    const float* native;
    float* packed;
    bool attempted=false;

    bool Compile(float* scratch,frames::Tape::Result& stats) noexcept {
        auto& result=stats.source_resolution;
        Snapshot pose;
        if (!draw.Base(pose) || !draw.pair.Interpolate(draw.alpha,pose.sampled) ||
            std::memcmp(&pose.sampled,&expected,sizeof expected)) {
            ++result.pose;
            return false;
        }
        const unsigned bytes=16*(draw.mesh.low+draw.mesh.high_count);
        std::memcpy(scratch,native,bytes);
        frames::Mesh layout{};
        layout.low=draw.mesh.low;
        layout.high_first=draw.mesh.high_first;
        layout.high_count=draw.mesh.high_count;
        layout.constants=scratch;
        float reference[3][16];
        pose.Matrices(pose.sampled,reference);
        Snapshot::Binding clip{};
        if (!Snapshot::Locate(layout,reference[2],clip) || clip.ambiguous) {
            ++result.clip;
            return false;
        }
        pose.output={scratch+4*clip.offset,2,_mm_getcsr(),clip.transpose};
        if (!pose.Compile_Object(layout,reference[0],clip,scratch) ||
            !Register_Map::Read(pose,layout,draw.map)) {
            ++result.object;
            return false;
        }
        // Decode from the actual compact output, including the scalar which
        // can share the light register. Compare both spans before any bind.
        if (!draw.map.Static_Registers(native,packed,state.light_w,false) ||
            !draw.Registers(pose,scratch) || std::memcmp(scratch,native,bytes)) {
            ++result.registers;
            return false;
        }
        return true;
    }
    template<class Device> HRESULT Submit(Device* device,frames::Tape::Result& stats) noexcept {
        if (frames::sample_result)
            return state.ready ? draw.Submit(device,stats) : D3DERR_INVALIDCALL;
        if (std::exchange(attempted,true)) return D3DERR_INVALIDCALL;
        alignas(16) float scratch[4*255];
        if (!Compile(scratch,stats)) {
            // Native effect state has already run. Issue exactly the copied
            // upload in place. The unsealed source vetoes whole-scene reuse.
            ++stats.world_rejected;
            return draw.mesh.Submit(device,native);
        }
        const auto hr=draw.Submit_Original(device,scratch,stats);
        if (SUCCEEDED(hr)) {
            stats.source_resolution.packed+=16*(draw.mesh.low+draw.mesh.high_count-9);
            state.ready=true;
        }
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) noexcept {
        return Submit(device,out.result);
    }
};

inline Independent_Source* Record_Independent(frames::Tape& tape,const frames::Mesh& mesh,
                               const Capture& capture,const void* rows,const void* view,
                               const void* projection,float* storage) noexcept {
    auto& rejected=tape.result.admission;
    const auto& pair=capture.endpoints;
    if (!mesh.shared || !tape.Publishing_Assets() || capture.serial!=tape.serial ||
        !capture.grouped || !pair.id ||
        mesh.count || mesh.low>255 || mesh.high_count>255-mesh.low ||
        (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
        mesh.low+mesh.high_count<=9 || !storage || mesh.constants!=storage ||
        ((_mm_getcsr()^tape.controls)&~63u)) { ++rejected.layout; return nullptr; }
    if (capture.semantics!=(World|Clip|Eye|Light)) {
        ++rejected.semantics;
        capture.channels=true;
        return nullptr;
    }
    if (pair.previous.row[3]==pair.current.row[3] && pair.previous.row[7]==pair.current.row[7] &&
        pair.previous.row[11]==pair.current.row[11]) return nullptr;
    const auto bytes=16*(mesh.low+mesh.high_count);
    if (!tape.Last_Reservation(storage,bytes)) { ++rejected.layout; return nullptr; }
    if (!rows || !capture.sampled || std::memcmp(rows,capture.sampled,sizeof(rigid::Matrix))) {
        ++rejected.pose;
        return nullptr;
    }
    const auto used=tape.used,saved=tape.optional_used;
    auto* last=tape.pose_camera;
    const auto* camera=Pose_Camera::Intern(tape,view,projection);
    auto* packed=camera ? static_cast<float*>(tape.Space(bytes-144)) : nullptr;
    if (packed) {
        Independent_Source cmd{{mesh,nullptr,{},pair,capture.alpha,capture.observe},
                               {camera,capture.inputs,0},{},storage,packed};
        cmd.draw.mesh.table=nullptr;
        cmd.draw.mesh.constants=packed;
        std::memcpy(&cmd.expected,rows,sizeof cmd.expected);
        if (auto* stored=tape.Store("DrawMesh",std::move(cmd))) {
            stored->draw.own=&stored->state;
            Mapped_Index::Publish(tape,stored->draw);
            tape.result.source_resolution.native+=bytes;
            ++tape.result.independent_expected;
            ++tape.result.mapped_expected;
            ++tape.result.deferred_sources;
            ++tape.result.object_outputs;
            return stored;
        }
    }
    ++rejected.capacity;
    tape.used=used;
    tape.optional_used=saved;
    tape.pose_camera=last;
    return nullptr;
}

// Only the tape owns the fresh native upload. Keep it through submission
// so a failed reconstruction needs no return trip to ACT. The first view's
// pinned command supplies the register map, trajectory and mesh resources.
struct Mapped_View {
    const Mapped_Draw* source=nullptr;
    const View_Draw::Camera* camera=nullptr;
    Object_Inputs inputs{};
    rigid::Matrix expected{};
    const float* native=nullptr;
    bool indices=false,stream=false,observe=false;

    bool Capture_View(frames::Tape& tape,const frames::Mesh& fresh,const Capture& capture,const void* rows,
                      const void* view,const void* projection) noexcept {
        if (!source || !source->Ready() || !source->mesh.constants || !fresh.constants ||
            capture.serial!=tape.serial || !capture.endpoints.id || fresh.count ||
            !(capture.alpha>source->alpha && capture.alpha<=1.f) ||
            !Library::Same(source->mesh,fresh) || fresh.low>255 || fresh.high_count>255-fresh.low ||
            !tape.Last_Reservation(fresh.constants,16*(fresh.low+fresh.high_count)) ||
            ((_mm_getcsr()^tape.controls)&~63u)) return false;
        const auto& pair=source->pair;
        const auto& other=capture.endpoints;
        if (pair.id!=other.id || pair.laser!=other.laser ||
            std::memcmp(&pair.previous,&other.previous,sizeof pair.previous) ||
            std::memcmp(&pair.current,&other.current,sizeof pair.current) ||
            std::memcmp(rows,capture.sampled,sizeof expected)) return false;
        if (const auto* own=source->own) {
            if (source->base || !own->camera || capture.semantics!=(World|Clip|Eye|Light) ||
                capture.inputs.light_lanes!=own->inputs.light_lanes ||
                std::memcmp(projection,own->camera->projection,64)) return false;
        } else {
            const auto* base=source->base;
            if (!base || capture.semantics!=base->semantics ||
                capture.inputs.light_lanes!=base->inputs.light_lanes ||
                std::memcmp(projection,base->projection,64)) return false;
        }
        camera=View_Draw::Camera::Intern(tape,view,capture.alpha);
        if (!camera) return false;
        std::memcpy(&expected,rows,sizeof expected);
        native=fresh.constants;
        inputs=capture.inputs;
        observe=capture.observe;
        indices=fresh.change_indices;
        stream=fresh.change_stream;
        return true;
    }

    // Expand overwrites all nine dynamic registers except the scalar
    // sharing a float3. Preserve every other byte from this view, including
    // unrelated changes across both sides of a split constant upload.
    bool Build(float* packed,bool& moving) const noexcept {
        Snapshot pose;
        if (!source->Base(pose)) return false;
        const auto& pair=source->pair;
        rigid::Matrix target;
        if (camera->alpha==1.f) target=pair.current;
        else if (!pair.Interpolate(camera->alpha,target)) return false;
        if (std::memcmp(&target,&expected,sizeof target)) return false;
        const auto bytes=16*(source->mesh.low+source->mesh.high_count);
        std::memcpy(packed,native,bytes);
        bool translated=false;
        for (unsigned i=0;i<3;++i) translated|=camera->view[12+i]!=pose.view[12+i];
        float old[3][16];
        bool moved=false;
        if (translated) {
            rigid::Matrix prior;
            if (!pair.Interpolate(source->alpha,prior)) return false;
            for (unsigned i=0;i<3;++i) moved|=prior.row[4*i+3]!=target.row[4*i+3];
            if (moved) pose.Matrices(prior,old);
        }
        pose.sampled=target;
        pose.inputs=inputs;
        std::memcpy(pose.view,camera->view,64);
        if (!source->map.Expand(pose,packed) || std::memcmp(packed,native,bytes)) return false;
        moving=moved && source->map.Clip_Changed(packed,old[2]);
        return true;
    }
    template<class Device> HRESULT Submit(Device* device,const frames::Tape::Playback& out) const noexcept {
        if (!camera || !native || !source) return D3DERR_INVALIDCALL;
        alignas(16) float packed[4*255];
        bool moving=false;
        const bool valid=Build(packed,moving);
        const auto status=source->mesh.Submit_View(device,valid ? packed : native,indices,stream);
        if (FAILED(status)) return status;
        auto& stats=out.result;
        ++stats.view_meshes;
        if (!valid) {
            ++stats.mapped_view_fallback;
            ++stats.world_rejected;
            return status;
        }
        if (source->own) {
            ++stats.independent_views;
            stats.independent_moved+=moving;
        }
        ++stats.mapped_view_draws;
        ++stats.view_poses;
        const auto id=source->pair.id;
        Record_World_Draw(stats,id);
        if (moving) {
            ++stats.mapped_view_moved;
            ++stats.view_moved;
            if (observe) {
                const auto at=frames::Stamp();
                if (source->own && !stats.independent_at) stats.independent_at=at;
                out.Observe(id,expected.row,at);
            }
        }
        return status;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out);
    }
};

// A translated display binds only new operands to the physical source
// slot. Never invoke the original closure (it owns first-view receipts).
// These parameters remain executable even when a later callback flushes
// the prefix, changes the rest of the order or prevents block admission.
struct Slot_Draw {
    const Draw* source;
    const float* oracle;
    bool indices,stream;

    void Returned(const frames::Tape::Playback& out,bool projected,bool failed,bool moving=false) const noexcept {
        auto& s=out.result.slots;
        s.pending=true;
        s.projection=projected;
        s.motion=moving;
        s.failed+=failed;
    }
    template<class Device> HRESULT Submit(Device* device,const frames::Tape::Playback& out) const noexcept {
        const auto hr=source->mesh.Submit_View(device,oracle,indices,stream);
        if (SUCCEEDED(hr)) {
            ++out.result.view_meshes;
            Returned(out,false,false);
        }
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out);
    }
};
struct Slot_View {
    Slot_Draw slot;
    const View_Draw::Camera* camera;
    const float* statics;
    rigid::Matrix expected;
    Object_Inputs inputs;
    bool observe;
    template<class Device> HRESULT Submit(Device* device,const frames::Tape::Playback& out) const noexcept {
        Projected_View sample{{slot.source,nullptr,{},slot.indices,slot.stream},
                              camera,expected,inputs,observe,statics,true};
        const auto& result=out.result;
        const auto failures=result.projected_fallback;
        const auto moved=result.projected_moved;
        const auto hr=sample.Submit(device,out,slot.oracle);
        if (SUCCEEDED(hr)) slot.Returned(out,true,result.projected_fallback!=failures,result.projected_moved!=moved);
        return hr;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out);
    }
};
static_assert(sizeof(Slot_View)<sizeof(Projected_View));

// Called after the ordered effect transaction, with the latest reservation
// still private. Keep the oracle independent of the material lanes and
// worker projection. Source and destination share the same paid lease.
inline bool Bind_Slot(frames::Tape& tape,const frames::Mesh& mesh,const Capture* capture,
                      const void* rows,const void* view,const void* projection,std::size_t reserved) noexcept {
    if (!mesh.paid || !frames::independent_registers) return false;
    const auto* entry=frames::Tape::Phase::World_Draw(tape);
    if (!entry || !entry->mesh.paid || bool(entry->pose)!=bool(capture) ||
        !Library::Same(entry->mesh,mesh)) return false;
    const auto before=tape.used;
    const auto bytes=16u*(mesh.low+mesh.high_count);
    Slot_Draw slot{entry,mesh.constants,mesh.change_indices,mesh.change_stream};
    unsigned retained=bytes;
    if (!capture) {
        if (!bytes || !std::memcmp(entry->mesh.constants,mesh.constants,bytes)) {
            slot.oracle=entry->mesh.constants;
            retained=0;
        }
        tape.used=before-reserved+retained;
        if (!tape.Push("DrawMesh",slot)) {
            tape.used=before;
            return false;
        }
    } else {
        const auto& pose=*entry->pose;
        const auto* layout=pose.Layout();
        const auto& pair=pose.endpoints;
        if (!layout || !layout->Matches(entry->mesh,capture->semantics) ||
            pair.id!=capture->endpoints.id ||
            std::memcmp(&pair.previous,&capture->endpoints.previous,sizeof pair.previous) ||
            std::memcmp(&pair.current,&capture->endpoints.current,sizeof pair.current)) return false;
        const auto saved=tape.optional_used;
        auto* last=tape.view_camera;
        Projected_View sample{{entry,nullptr,{},slot.indices,slot.stream}};
        if (!sample.Capture_View(tape,*capture,rows,view,projection)) return false;
        tape.used=before-reserved+bytes;
        if (!sample.Pack_Channels(tape,slot.oracle) ||
            !tape.Push("DrawMesh",Slot_View{slot,sample.camera,sample.statics,sample.expected,sample.inputs,sample.observe})) {
            tape.used=before;
            tape.optional_used=saved;
            tape.view_camera=last;
            return false;
        }
        ++tape.result.projected_planned;
        if (pose.rigid_layout) ++tape.result.rigid_layouts.bound;
        else {
            auto& stats=tape.result.compact;
            ++stats.planned;
            stats.native+=bytes;
            stats.static_bytes+=4*layout->static_lanes;
        }
    }
    ++tape.result.slots.planned;
    tape.result.slots.bytes+=retained;
    return true;
}

// Called with the last reservation still private. Mapped commands keep
// the entire upload. Ordinary delta commands can reclaim duplicate data.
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
    if (Bind_Slot(tape,mesh,capture,rows,view,projection,reserved)) return true;
    const auto& library=*static_cast<const Library*>(old->mesh_index);
    if (capture && library.mapped && old->result.mapped_expected &&
        old->result.mapped_expected==old->result.mapped_draws) {
        ++tape.result.mapped_candidates;
        if (const auto* command=library.mapped->Find(mesh,capture->endpoints.id)) {
            const auto used=tape.used,optional=tape.optional_used;
            auto* camera=tape.view_camera;
            Mapped_View draw{command};
            if (draw.Capture_View(tape,mesh,*capture,rows,view,projection)) {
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
    const auto* entry=library.Find(mesh,capture,frames::independent_registers && mesh.paid ? projection : nullptr);
    if (!entry) return false;
    View_Draw draw{entry,storage,{},mesh.change_indices,mesh.change_stream};
    // Stage the delta separately until Store succeeds. Failed admission
    // leaves all original ranges intact, including the removed matrix.
    const auto saved=tape.optional_used;
    auto* last=tape.view_camera;
    alignas(16) float delta[4*255];
    const auto before=tape.used;
    if (frames::independent_registers && capture && mesh.paid && entry->mesh.paid &&
        tape.View_Assets()==old && tape.tick_geometry && old->tick_geometry==tape.tick_geometry) {
        Projected_View projected{draw};
        if (projected.Capture_View(tape,*capture,rows,view,projection)) {
            const auto* channels=entry->pose->channels;
            const bool eligible=channels && channels->valid;
            if (eligible) projected.Pack_Channels(tape,storage);
            const auto n=projected.native.Pack(storage,delta);
            tape.used=before-reserved+16*n;
            if (tape.Push("DrawMesh",projected)) {
                if (n) std::memcpy(storage,delta,16*n);
                ++tape.result.projected_planned;
                if (projected.compact) {
                    auto& stats=tape.result.compact;
                    ++stats.planned;
                    stats.native+=16*(mesh.low+mesh.high_count);
                    stats.static_bytes+=4*channels->static_lanes;
                } else if (eligible) ++tape.result.compact.capacity;
                return true;
            }
            // The smaller ordinary delta may still fit. Keep the miss
            // visible even when that fallback is the only draw recorded.
            if (eligible) ++tape.result.compact.capacity;
            tape.used=before;
            tape.optional_used=saved;
            tape.view_camera=last;
        }
    }
    if (capture && capture->serial==tape.serial)
        draw.Compile(tape,mesh,*capture,rows,view,projection);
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
