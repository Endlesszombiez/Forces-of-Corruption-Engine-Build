#pragma once
#include "frame_mesh.hpp"
#include "rigid_snapshot.hpp"
#include "game/anim/matrix_math.hpp"
#include <cmath>
#include <cstring>

namespace engine::graphics::mesh_world {
enum Semantic : unsigned { World=1, World_View=2, Clip=4 };

// Owner-only. Observe successful engine bindings for this task, including
// those applied by CommitChanges inside a sorted material pass. Nested mesh
// callbacks mask the outer scope even if the nested mesh is ineligible.
struct Capture;
inline thread_local Capture* active=nullptr;
struct Capture {
    Capture* outer=active;
    const void* task;
    const rigid::Pose& endpoints;
    const void* sampled;
    float alpha;
    unsigned semantics=0;
    unsigned long long serial=frames::Serial();

    Capture(const void* owner,const rigid::Pose& pose,const void* rows,float fraction) noexcept
        : task(owner),endpoints(pose),sampled(rows),alpha(fraction) {
        active=task && serial ? this : nullptr;
    }
    Capture(const Capture&)=delete;
    ~Capture() { active=outer; }
};

// No task, effect, history slot or transform cache survives extraction.
// Rebuild from the original pair, never from an already blended endpoint.
struct Snapshot {
    rigid::Pose endpoints;
    rigid::Matrix sampled;
    float alpha;
    unsigned semantics;
    float view[16],projection[16];
    frames::Tape::Result* result;

    // A technique may transpose uniforms or pack unrelated registers around
    // them. Replace exactly one unambiguous four-register matrix, only when
    // every bit agrees with the material's actual upload. Never bridge the
    // gap between the low and high spans, even if adjacent in tape storage.
    static bool Replace(const frames::Mesh& mesh,const float* matrix,float* scratch) noexcept {
        float transposed[16];
        math::Matrix_Transpose(transposed,matrix);
        const float* replacement=nullptr;
        unsigned offset=0;
        for (unsigned span=0;span<2;++span) {
            const auto begin=span ? mesh.low : 0u;
            const auto end=span ? mesh.low+mesh.high_count : mesh.low;
            for (unsigned i=begin;i+4<=end;++i) {
                const auto* source=mesh.constants+4*i;
                if (std::memcmp(source,matrix,sizeof(float))) continue;
                const auto* match=!std::memcmp(source,matrix,64) ? matrix :
                    !std::memcmp(source,transposed,64) ? transposed : nullptr;
                if (!match) continue;
                if (replacement) return false;
                replacement=match;
                offset=i;
            }
        }
        if (!replacement) return false;
        std::memcpy(scratch,mesh.constants,16*(mesh.low+mesh.high_count));
        std::memcpy(scratch+4*offset,replacement,64);
        return true;
    }
    bool Rebuild(const frames::Mesh& mesh,float* scratch) const noexcept {
        if (!endpoints.id || !std::isfinite(alpha) || !mesh.constants || mesh.low>255 ||
            (mesh.high_count && (mesh.high_first<72 || mesh.high_first>255 ||
                mesh.high_count>255-mesh.high_first || mesh.low>mesh.high_first))) return false;
        rigid::Matrix rows;
        if (alpha>=1) rows=endpoints.current;
        else if (!endpoints.Interpolate(alpha,rows)) return false;
        if (std::memcmp(rows.row,sampled.row,sizeof rows.row)) return false;
        float world[16],wv[16],clip[16];
        for (unsigned r=0;r<4;++r) {
            for (unsigned c=0;c<3;++c) world[4*r+c]=rows.row[4*c+r];
            world[4*r+3]=r==3 ? 1.f : 0.f;
        }
        if (semantics&(Clip|World_View)) {
            math::Matrix_Multiply(wv,world,view);
            if (semantics&Clip) {
                math::Matrix_Multiply(clip,wv,projection);
                if (Replace(mesh,clip,scratch)) return true;
            }
            if ((semantics&World_View) && Replace(mesh,wv,scratch)) return true;
        }
        return (semantics&World) && Replace(mesh,world,scratch);
    }
};

struct Draw {
    frames::Mesh mesh;
    const Snapshot* pose;

    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float scratch[4*255];
        const bool rebuilt=pose->Rebuild(mesh,scratch);
        auto& stats=*pose->result;
        if (!rebuilt) ++stats.world_rejected;
        const auto hr=mesh.Submit(device,rebuilt ? scratch : nullptr);
        if (rebuilt && SUCCEEDED(hr)) {
            ++stats.world_draws;
            if (pose->endpoints.id>>63) ++stats.tick_worlds;
            else if (pose->endpoints.id>>62) ++stats.derived_worlds;
        }
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};
// The pointer fits the existing command alignment gap on the x64 target.
static_assert(sizeof(Draw)==((sizeof(frames::Mesh)+15u)&~std::size_t(15)));

inline bool Record(frames::Mesh& mesh,const Capture& capture,const void* rows,
                   const void* view,const void* projection) noexcept {
    auto* tape=frames::capturing;
    if (!tape || capture.serial!=tape->serial) return false;
    if (capture.semantics && (mesh.low>=4 || mesh.high_count>=4) &&
        !std::memcmp(rows,capture.sampled,sizeof(rigid::Matrix))) {
        if (auto* pose=tape->Optional<Snapshot>()) {
            pose->endpoints=capture.endpoints;
            std::memcpy(&pose->sampled,capture.sampled,sizeof pose->sampled);
            pose->alpha=capture.alpha;
            pose->semantics=capture.semantics;
            std::memcpy(pose->view,view,sizeof pose->view);
            std::memcpy(pose->projection,projection,sizeof pose->projection);
            pose->result=&tape->result;
            Draw draw{std::move(mesh),pose};
            if (tape->Push("DrawMesh",std::move(draw))) return true;
            // Push acquires command storage before moving the closure.
            // The ordinary command may fit at the very end of the arena.
            mesh=std::move(draw.mesh);
        }
    }
    ++tape->result.world_rejected;
    return false;
}
}
