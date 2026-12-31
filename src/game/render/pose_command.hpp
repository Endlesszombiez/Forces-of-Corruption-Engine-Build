#pragma once
#include "mesh_world.hpp"

namespace engine::graphics::mesh_world {
// Successful playback of this command implies the matching earlier world
// upload succeeded. A failed device command stops subsequent ordinary draws.
struct Sky_Fixed_Draw {
    frames::Mesh mesh;
    rigid::Id id;
    template<class Device> HRESULT Submit(Device* device,frames::Tape::Result& stats) const noexcept {
        const auto hr=mesh.Submit(device);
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
        mesh.low>255 || mesh.high_count>255-mesh.low ||
        (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
        ((_mm_getcsr()^tape.controls)&~63u) || !storage ||
        mesh.constants!=reinterpret_cast<const float*>(storage) ||
        !tape.Last_Reservation(storage,reserved)) return nullptr;
    const auto bytes=16u*(mesh.low+mesh.high_count);
    if (bytes<64 || mesh.count>256 || reserved!=bytes+mesh.count*sizeof(*mesh.table) ||
        (mesh.count && mesh.table!=reinterpret_cast<const frames::Mesh::Level*>(storage+bytes))) return nullptr;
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
