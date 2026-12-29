#pragma once
#include "mesh_world.hpp"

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
    const auto* entry=static_cast<const Library*>(old->mesh_index)->Find(mesh,capture);
    if (!entry) return false;
    View_Draw draw{entry,&tape,storage,{},mesh.change_indices,mesh.change_stream};
    // Stage the delta separately until Store succeeds. Failed admission
    // leaves all original ranges intact, including the removed matrix.
    const auto saved=tape.optional_used;
    auto* last=tape.view_camera;
    if (capture && capture->serial==tape.serial)
        draw.Compile(mesh,*capture,rows,view,projection);
    alignas(16) float delta[4*255];
    const auto before=tape.used;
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
