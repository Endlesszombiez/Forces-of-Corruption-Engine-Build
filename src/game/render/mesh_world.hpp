#pragma once
#include "frame_mesh.hpp"
#include "rigid_snapshot.hpp"
#include "game/anim/matrix_math.hpp"
#include <cmath>
#include <cstring>

namespace engine::graphics::mesh_world {
enum Semantic : unsigned { World=1, World_View=2, Clip=4, Eye=8, Light=16, Fixed_Pose=32 };
struct Object_Inputs {
    float eye[4],light[4];
    unsigned light_lanes;
};
constexpr unsigned Supported=World|World_View|Clip;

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
    bool observe=false;
    Object_Inputs inputs{};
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
    bool observe=false;
    Object_Inputs inputs;
    float view[16],projection[16];
    frames::Tape::Result* result;

    struct Binding {
        unsigned offset; // Packed float4 index, not the device register.
        unsigned registers,lanes;
        bool transpose,ambiguous;
    };
    struct Changes {
        Binding written[5];
        rigid::Matrix target;
        unsigned count=0;
        // Restore the reference values even after a later upload/draw failure.
        // Subsequent captured passes can inherit any of these registers.
        template<class Device> HRESULT Restore(Device* device,const frames::Mesh& mesh,HRESULT status) const noexcept {
            for (unsigned i=0;i<count;++i) {
                const unsigned at=written[i].offset;
                const unsigned reg=at<mesh.low ? at : mesh.high_first+(at-mesh.low);
                const auto hr=device->SetVertexShaderConstantF(reg,mesh.constants+4*at,written[i].registers);
                if (FAILED(hr) && (SUCCEEDED(status) || hr==D3DERR_DEVICELOST || hr==D3DERR_DEVICENOTRESET))
                    status=hr;
            }
            return status;
        }
    };
    // Scan each actual upload span independently. A repeated matrix is
    // ambiguous, even if its two occurrences have different orientations.
    static bool Locate(const frames::Mesh& mesh,const float* matrix,Binding& found,bool affine=false) noexcept {
        float transposed[16];
        math::Matrix_Transpose(transposed,matrix);
        bool matched=false;
        for (unsigned span=0;span<2;++span) {
            const auto begin=span ? mesh.low : 0u;
            const auto end=span ? mesh.low+mesh.high_count : mesh.low;
            for (unsigned i=begin;i+(affine ? 3u : 4u)<=end;++i) {
                const auto* source=mesh.constants+4*i;
                if (std::memcmp(source,matrix,sizeof(float))) continue;
                const bool direct=i+4<=end && !std::memcmp(source,matrix,64);
                // A column-major affine world may omit the invariant
                // [0,0,0,1] column. Its other three include all translation.
                const bool flipped=!std::memcmp(source,transposed,affine ? 48 : 64);
                if (!direct && !flipped) continue;
                if (matched) return false;
                matched=true;
                const unsigned count=!direct && affine ? 3u : 4u;
                found={i,count,4*count,!direct,flipped && !std::memcmp(matrix,transposed,48)};
            }
        }
        return matched;
    }
    void Matrices(const rigid::Matrix& rows,float (&out)[3][16]) const noexcept {
        Project(rows,view,projection,semantics,out);
    }
    static void Project(const rigid::Matrix& rows,const void* view,const void* projection,
                        unsigned semantics,float (&out)[3][16]) noexcept {
        for (unsigned r=0;r<4;++r) {
            for (unsigned c=0;c<3;++c) out[0][4*r+c]=rows.row[4*c+r];
            out[0][4*r+3]=r==3 ? 1.f : 0.f;
        }
        if (semantics&(Clip|World_View)) math::Matrix_Multiply(out[1],out[0],view);
        if (semantics&Clip) math::Matrix_Multiply(out[2],out[1],projection);
    }
    static bool Locate_Vector(const frames::Mesh& mesh,const float* value,unsigned lanes,Binding& found) noexcept {
        if (lanes!=3 && lanes!=4) return false;
        bool matched=false;
        for (unsigned i=0;i<mesh.low+mesh.high_count;++i) {
            if (std::memcmp(mesh.constants+4*i,value,lanes*sizeof(float))) continue;
            if (matched) return false;
            matched=true;
            found={i,1,lanes,false,false};
        }
        return matched;
    }
    // Match matrix_cache.cpp and Transformed_Light_Basis, including the
    // homogeneous component of the light direction before normalization.
    bool Object_Vectors(const float* world,float* eye,float* light) const noexcept {
        float inverse[16];
        if (!math::Matrix_Inverse(inverse,nullptr,world)) return false;
        if (semantics&Eye) math::Vector4_Transform(eye,inputs.eye,inverse);
        if (semantics&Light) {
            math::Vector4_Transform(light,inputs.light,inverse);
            const auto length=std::sqrt(((light[0]*light[0]+light[1]*light[1])+light[2]*light[2])+light[3]*light[3]);
            if (!std::isfinite(length)) return false;
            if (length==0) std::memset(light,0,16);
            else for (unsigned i=0;i<4;++i) light[i]/=length;
        }
        return true;
    }
    // Validate the entire patch before modifying any reference values.
    void Retime(const frames::Mesh& mesh,float* scratch,Binding (&bindings)[5],const float* world,
                float requested,Changes& changes) const noexcept {
        auto& target=changes.target;
        if (requested==1.f) target=endpoints.current;
        else if (!endpoints.Interpolate(requested,target)) return;
        if (target==sampled) return;
        float matrices[3][16],eye[4],light[4];
        Matrices(target,matrices);
        if (semantics&(Eye|Light)) {
            float old_eye[4],old_light[4];
            if (!Object_Vectors(world,old_eye,old_light) || !Object_Vectors(matrices[0],eye,light)) return;
            if ((semantics&Eye) && !Locate_Vector(mesh,old_eye,4,bindings[3])) return;
            if ((semantics&Light) && !Locate_Vector(mesh,old_light,inputs.light_lanes,bindings[4])) return;
        }
        float* next[]={matrices[0],matrices[1],matrices[2],eye,light};
        bool moved=false;
        for (unsigned i=0;i<5;++i) {
            if (!(semantics&(1u<<i))) continue;
            const auto& binding=bindings[i];
            const auto at=binding.offset;
            if (binding.ambiguous) return;
            for (unsigned j=0;j<i;++j) {
                if (!(semantics&(1u<<j))) continue;
                const auto& other=bindings[j];
                if (at<other.offset+other.registers && other.offset<at+binding.registers) return;
            }
            if (binding.transpose) math::Matrix_Transpose(next[i],next[i]);
            for (unsigned n=0;n<binding.lanes;++n) {
                const float old=mesh.constants[4*at+n];
                if (!std::isfinite(old) || !std::isfinite(next[i][n])) return;
                moved|=i<3 && old!=next[i][n];
            }
        }
        if (!moved) return;
        for (unsigned i=0;i<5;++i) {
            if (!(semantics&(1u<<i))) continue;
            const auto& binding=bindings[i];
            // A float3 can share its fourth lane with unrelated data.
            std::memcpy(scratch+4*binding.offset,next[i],binding.lanes*sizeof(float));
            changes.written[changes.count++]=binding;
        }
    }
    bool Rebuild(const frames::Mesh& mesh,float* scratch,float requested,Changes& changes) const noexcept {
        if (!endpoints.id || !std::isfinite(alpha) || !mesh.constants || mesh.low>255 ||
            (mesh.high_count && (mesh.high_first<72 || mesh.high_first>255 ||
                mesh.high_count>255-mesh.high_first || mesh.low>mesh.high_first))) return false;
        rigid::Matrix rows;
        if (alpha>=1) rows=endpoints.current;
        else if (!endpoints.Interpolate(alpha,rows)) return false;
        if (std::memcmp(rows.row,sampled.row,sizeof rows.row)) return false;
        float reference[3][16];
        Matrices(rows,reference);
        const bool retime=!(semantics&~(Supported|Eye|Light)) && alpha<requested && requested<=1.f;
        Binding bindings[5]{};
        unsigned verified=0;
        for (int i=2;i>=0;--i) {
            const unsigned bit=1u<<i;
            // A shortened world upload requires an independently proven
            // full matrix in the same draw. Keep ordinary replay unchanged.
            const bool affine=retime && bit==World && verified;
            if (!(semantics&bit) || !Locate(mesh,reference[i],bindings[i],affine)) continue;
            if (!verified) std::memcpy(scratch,mesh.constants,16*(mesh.low+mesh.high_count));
            auto* destination=scratch+4*bindings[i].offset;
            if (bindings[i].registers==3) std::memcpy(destination,rows.row,48);
            else if (bindings[i].transpose) math::Matrix_Transpose(destination,reference[i]);
            else std::memcpy(destination,reference[i],64);
            verified|=bit;
            if (!retime) break;
        }
        if (!verified) return false;
        if (retime && verified==(semantics&Supported)) Retime(mesh,scratch,bindings,reference[0],requested,changes);
        return true;
    }
};

struct Draw {
    frames::Mesh mesh;
    const Snapshot* pose;

    template<class Device> HRESULT Submit(Device* device) const noexcept {
        if (!pose) return mesh.Submit(device);
        alignas(16) float scratch[4*255];
        Snapshot::Changes changes;
        const bool rebuilt=pose->Rebuild(mesh,scratch,frames::sample_alpha,changes);
        auto& stats=frames::Results(*pose->result);
        if (!rebuilt) ++stats.world_rejected;
        auto hr=mesh.Submit(device,rebuilt ? scratch : nullptr);
        const auto at=changes.count && pose->observe && SUCCEEDED(hr) ? frames::Stamp() : 0;
        if (changes.count) hr=changes.Restore(device,mesh,hr);
        if (at && SUCCEEDED(hr)) frames::Observe_Retimed(pose->endpoints.id,changes.target.row,at);
        if (rebuilt && SUCCEEDED(hr)) {
            ++stats.world_draws;
            if (changes.count) ++stats.retimed_worlds;
            if (pose->endpoints.id>>63) ++stats.tick_worlds;
            else if (pose->endpoints.id>>62) ++stats.derived_worlds;
        }
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};
// The pointer fits the existing command alignment gap on the x64 target.
static_assert(sizeof(Draw)==((sizeof(frames::Mesh)+15u)&~std::size_t(15)));

// Index the actual commands after placement, never the transient task or
// native renderer. A collision only increases the number of fresh draws.
struct Library {
    const Draw* entries[2048]{};
    static unsigned Key(const frames::Mesh& mesh,rigid::Id id) noexcept {
        const auto key=(reinterpret_cast<std::uintptr_t>(mesh.stream.Get())>>4)^id;
        return static_cast<unsigned>((key*11400714819323198485ull)>>53);
    }
    static bool Same(const frames::Mesh& a,const frames::Mesh& b) noexcept {
        return a.indices.Get()==b.indices.Get() && a.stream.Get()==b.stream.Get() &&
            a.declaration.Get()==b.declaration.Get() && a.stride==b.stride &&
            a.base.vertices==b.base.vertices && a.base.triangles==b.base.triangles &&
            a.levels==b.levels && a.selected==b.selected && a.count==b.count &&
            (!a.count || !std::memcmp(a.table,b.table,a.count*sizeof(*a.table))) &&
            a.low==b.low && a.high_first==b.high_first && a.high_count==b.high_count;
    }
    const Draw* Find(const frames::Mesh& mesh,const Capture* capture) const noexcept {
        const auto id=capture ? capture->endpoints.id : 0;
        const auto key=Key(mesh,id);
        for (unsigned i=0;i<8;++i) {
            const auto* entry=entries[(key+i)&2047];
            if (!entry) break;
            if (bool(entry->pose)!=bool(capture) || !Same(entry->mesh,mesh)) continue;
            if (capture) {
                const auto& pair=entry->pose->endpoints;
                if (pair.id!=id || std::memcmp(&pair.previous,&capture->endpoints.previous,sizeof pair.previous) ||
                    std::memcmp(&pair.current,&capture->endpoints.current,sizeof pair.current)) continue;
            }
            return entry;
        }
        return nullptr;
    }
    static void Publish(frames::Tape& tape,const Draw* draw) noexcept {
        if (!tape.offer || !draw) return;
        if (!tape.mesh_index) tape.mesh_index=tape.Optional<Library>();
        auto* index=static_cast<Library*>(tape.mesh_index);
        if (!index) return;
        const auto key=Key(draw->mesh,draw->pose ? draw->pose->endpoints.id : 0);
        for (unsigned i=0;i<8;++i) {
            auto& entry=index->entries[(key+i)&2047];
            if (!entry) { entry=draw; return; }
        }
    }
};

inline bool Record(frames::Mesh& mesh,const Capture& capture,const void* rows,
                   const void* view,const void* projection) noexcept {
    auto* tape=frames::capturing;
    if (!tape || capture.serial!=tape->serial) return false;
    if ((capture.semantics&Supported) && (mesh.low>=4 || mesh.high_count>=4) &&
        !std::memcmp(rows,capture.sampled,sizeof(rigid::Matrix))) {
        if (auto* pose=tape->Optional<Snapshot>()) {
            pose->endpoints=capture.endpoints;
            std::memcpy(&pose->sampled,capture.sampled,sizeof pose->sampled);
            pose->alpha=capture.alpha;
            pose->semantics=capture.semantics;
            pose->inputs=capture.inputs;
            pose->observe=capture.observe;
            std::memcpy(pose->view,view,sizeof pose->view);
            std::memcpy(pose->projection,projection,sizeof pose->projection);
            pose->result=&tape->result;
            Draw draw{std::move(mesh),pose};
            if (auto* stored=tape->Store("DrawMesh",std::move(draw))) {
                Library::Publish(*tape,stored);
                return true;
            }
            // Push acquires command storage before moving the closure.
            // The ordinary command may fit at the very end of the arena.
            mesh=std::move(draw.mesh);
        }
    }
    ++tape->result.world_rejected;
    return false;
}
}
