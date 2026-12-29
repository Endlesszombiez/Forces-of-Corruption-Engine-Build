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
        rigid::Matrix expected;
        float view[16],projection[16],alpha;
        unsigned semantics;
        bool observe;
    };
    const Camera* camera=nullptr;

    unsigned Pack(const float* fresh,float* packed) noexcept {
        const auto& base=source->mesh;
        unsigned count=0;
        for (unsigned i=0;i<base.low+base.high_count;++i) {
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
    // Derive camera-dependent matrices on the consumer. Require a byte
    // match to the independently extracted target, including signed zero.
    // All other lanes already have the exact new material's values.
    bool Project(float* packed,rigid::Matrix& target) const noexcept {
        if (!camera || !source->pose) return false;
        const auto& base=*source->pose;
        if (camera->alpha==1.f) target=base.endpoints.current;
        else if (!base.endpoints.Interpolate(camera->alpha,target)) return false;
        if (std::memcmp(&target,&camera->expected,sizeof target)) return false;
        Snapshot sample{};
        sample.semantics=camera->semantics;
        std::memcpy(sample.view,camera->view,64);
        std::memcpy(sample.projection,camera->projection,64);
        float calculated[3][16];
        sample.Matrices(target,calculated);
        frames::Mesh registers{};
        registers.low=source->mesh.low;
        registers.high_count=source->mesh.high_count;
        registers.constants=packed;
        for (int i=2;i>0;--i) {
            if (!(camera->semantics&(1u<<i))) continue;
            Snapshot::Binding binding{};
            if (!Snapshot::Locate(registers,calculated[i],binding)) continue;
            auto* destination=packed+4*binding.offset;
            if (binding.transpose) math::Matrix_Transpose(destination,calculated[i]);
            else std::memcpy(destination,calculated[i],64);
            return true;
        }
        return false;
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float packed[4*255];
        Expand(packed);
        rigid::Matrix target;
        const bool projected=Project(packed,target);
        const auto hr=source->mesh.Submit_View(device,packed,indices,stream);
        if (FAILED(hr)) return hr;
        auto& stats=output->result;
        ++stats.view_meshes;
        if (projected) {
            const auto& base=*source->pose;
            ++stats.view_poses;
            ++stats.world_draws;
            if (base.endpoints.id>>63) ++stats.tick_worlds;
            else if (base.endpoints.id>>62) ++stats.derived_worlds;
            if (!(target==base.sampled) && std::memcmp(camera->view,base.view,64)) {
                ++stats.view_moved;
                if (camera->observe) output->Observe(base.endpoints.id,target.row,frames::Stamp());
            }
        } else if (source->pose) ++stats.world_rejected;
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};

// Called with the last reservation still private. Reclaim its duplicate LOD
// table and registers. If the compact command cannot fit, expand the original
// registers in place before taking the ordinary recording path.
inline bool Share(frames::Tape& tape,frames::Mesh& mesh,const Capture* capture,
                  const void* rows,const void* view,const void* projection,
                  float* storage,std::size_t reserved) noexcept {
    const auto* old=tape.view_source;
    if (!tape.view_open || !old || !old->mesh_index || old->source || old->view_source ||
        old->generation!=tape.generation || old->serial+1!=tape.serial || old->frame!=tape.frame ||
        old->device!=tape.device || mesh.low>255 || mesh.high_count>255-mesh.low ||
        mesh.constants!=storage || tape.used<reserved) return false;
    const auto* entry=static_cast<const Library*>(old->mesh_index)->Find(mesh,capture);
    if (!entry) return false;
    View_Draw draw{entry,&tape,storage,{},mesh.change_indices,mesh.change_stream};
    const auto saved=tape.optional_used;
    if (capture && capture->serial==tape.serial && capture->alpha>entry->pose->alpha &&
        capture->alpha<=1 && (capture->semantics&(Clip|World_View)) &&
        !std::memcmp(rows,capture->sampled,sizeof(rigid::Matrix))) {
        if (auto* input=tape.Optional<View_Draw::Camera>()) {
            std::memcpy(&input->expected,rows,sizeof input->expected);
            std::memcpy(input->view,view,64);
            std::memcpy(input->projection,projection,64);
            input->semantics=capture->semantics;
            input->alpha=capture->alpha;
            input->observe=capture->observe;
            draw.camera=input;
        }
    }
    const auto before=tape.used;
    const auto count=draw.Pack(storage,storage);
    tape.used=before-reserved+16*count;
    if (tape.Push("DrawMesh",draw)) return true;
    tape.used=before;
    tape.optional_used=saved;
    float original[4*255];
    draw.Expand(original);
    std::memcpy(storage,original,16*(mesh.low+mesh.high_count));
    return false;
}
}
