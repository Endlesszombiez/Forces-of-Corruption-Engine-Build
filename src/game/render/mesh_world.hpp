#pragma once
#include "frame_mesh.hpp"
#include "rigid_snapshot.hpp"
#include "sky_facing.hpp"
#include "sky_world.hpp"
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
struct Draw;
inline thread_local Capture* active=nullptr;
struct Capture {
    Capture* outer=active;
    const void* task;
    const rigid::Pose& endpoints;
    const void* sampled;
    float alpha;
    unsigned semantics=0;
    // ACT only. A residual high constant range need not belong to this draw.
    unsigned applications=0,world_flushes=0;
    int technique=-1;
    const sky_world::Upload* fixed=nullptr;
    bool observe=false,grouped=false,clean_commit=false;
    // ACT verification receipt. Never copied into a snapshot.
    const sky_facing::Recipe* facing=nullptr;
    mutable const Draw* placed=nullptr;
    mutable bool channels=false;
    Object_Inputs inputs{};
    unsigned long long serial=frames::Serial();

    // An ACT-only receipt from the two actual shader multiplications.
    // Never infer a product from cache dirtiness or an effect handle.
    struct Products {
        unsigned available=0,controls;
        float world[16],view[16],eye[16],projection[16],clip[16];
        void View(const void* left,const void* right,const void* result) noexcept {
            std::memcpy(world,left,64);
            std::memcpy(view,right,64);
            std::memcpy(eye,result,64);
            controls=_mm_getcsr()&~63u;
            available=World_View;
        }
        void Project(const void* left,const void* right,const void* result) noexcept {
            available&=World_View;
            if (!available || controls!=(_mm_getcsr()&~63u) || std::memcmp(left,eye,64)) return;
            std::memcpy(projection,right,64);
            std::memcpy(clip,result,64);
            available|=Clip;
        }
        bool Read(const float* w,const void* v,const void* p,unsigned required,float (&out)[3][16]) const noexcept {
            if ((required&available)!=required || !required || controls!=(_mm_getcsr()&~63u) ||
                std::memcmp(world,w,64) || std::memcmp(view,v,64) ||
                ((required&Clip) && std::memcmp(projection,p,64))) return false;
            std::memcpy(out[1],eye,64);
            if (required&Clip) std::memcpy(out[2],clip,64);
            return true;
        }
    } products;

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

    struct Binding {
        unsigned offset; // Packed float4 index, not the device register.
        unsigned registers,lanes;
        bool transpose,ambiguous;
    };
    // Reserved on ACT, written only by the first graphics submission.
    // A dependent tape can see it only after that submission has joined.
    // Locations index the immutable source payload, never a device cache.
    struct Channels {
        Binding slots[5]{};
        const float* payload=nullptr;
        unsigned low=0,first=0,high=0,mask=0;
        bool valid=false;
        // Copy only the gaps between shader destinations. Runs are lane
        // based because a float3 may share its last register with material data.
        struct Gap { unsigned short start,length; };
        Gap gaps[6]{};
        unsigned gap_count=0,static_lanes=0;
        bool Compile() noexcept {
            gap_count=static_lanes=0;
            if (!(mask&(World_View|Clip)) || (mask&~(Supported|Eye|Light)) ||
                low>255 || high>255-low || (high && (first<72 || first<low || first>255-high))) return false;
            auto gap=[&](unsigned start,unsigned end) {
                if (end==start) return;
                gaps[gap_count++]={static_cast<unsigned short>(start),static_cast<unsigned short>(end-start)};
                static_lanes+=end-start;
            };
            unsigned cursor=0;
            for (unsigned left=mask;left;) {
                unsigned next=5;
                for (unsigned i=0;i<5;++i)
                    if ((left&(1u<<i)) && (next==5 || slots[i].offset<slots[next].offset)) next=i;
                const auto& b=slots[next];
                const unsigned end=b.offset<low ? low : low+high;
                if (b.ambiguous || b.offset>=end || b.registers>end-b.offset || 4*b.offset<cursor) return false;
                if (next<3) {
                    if (b.lanes!=4*b.registers || (b.registers!=4 &&
                        !(next==0 && b.registers==3 && b.transpose))) return false;
                } else if (b.transpose || b.registers!=1 || (b.lanes!=4 && !(next==4 && b.lanes==3))) return false;
                gap(cursor,4*b.offset);
                cursor=4*b.offset+b.lanes;
                left&=~(1u<<next);
            }
            gap(cursor,4*(low+high));
            return true;
        }

        bool Matches(const frames::Mesh& mesh,unsigned semantics) const noexcept {
            return valid && mask==semantics && payload==mesh.constants && low==mesh.low &&
                high==mesh.high_count && first==mesh.high_first;
        }
    };
    Channels* channels=nullptr;
    // Ordinary paid rigid meshes have their own compiler output, separate
    // from the moving alternate-layout gate. ACT never reads this output
    // until the source submission has completed on the graphics worker.
    Channels* rigid_layout=nullptr;
    const Channels* Layout() const noexcept { return channels ? channels : rigid_layout; }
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
    // A reusable source has an explicit graphics output span. Neither the
    // recorder nor a later sample can read it before the first CPU join.
    struct Output {
        float* registers=nullptr;
        unsigned matrix=0,controls=0;
        bool transpose=false;
        // Extra destinations are relative to the packed register payload,
        // never to a live device cache. 255 is outside both legal spans.
        unsigned char world=255,eye=255,light=255;
        float* payload=nullptr;
    } output;

    // The common rigid layout uses affine world rows plus a full clip
    // matrix. Require a unique disjoint location for every object-space
    // value, preserving W when the light shares a register with a scalar.
    bool Compile_Object(const frames::Mesh& mesh,const float* world,const Binding& clip,
                        float* storage) noexcept {
        if (semantics!=(World|Clip|Eye|Light)) return false;
        float eye[4],light[4];
        Binding rows{},e{},l{};
        if (!Locate(mesh,world,rows,true) || rows.ambiguous || rows.registers!=3 ||
            !Object_Vectors(world,eye,light) || !Locate_Vector(mesh,eye,4,e) ||
            !Locate_Vector(mesh,light,inputs.light_lanes,l)) return false;
        const Binding slots[]={clip,rows,e,l};
        for (unsigned i=1;i<4;++i) {
            const auto& a=slots[i];
            for (unsigned j=0;j<i;++j) {
                const auto& b=slots[j];
                if (a.offset<b.offset+b.registers && b.offset<a.offset+a.registers) return false;
            }
            for (unsigned j=0;j<a.lanes;++j)
                if (!std::isfinite(storage[4*a.offset+j])) return false;
        }
        output.payload=storage;
        output.world=static_cast<unsigned char>(rows.offset);
        output.eye=static_cast<unsigned char>(e.offset);
        output.light=static_cast<unsigned char>(l.offset);
        for (auto span:{rows,e,l}) std::memset(storage+4*span.offset,0,span.lanes*sizeof(float));
        return true;
    }

    static bool Reference(const Capture& capture,const rigid::Matrix& target,const void* view,
                          const void* projection,float (&out)[3][16]) noexcept {
        const unsigned products=capture.semantics&(Clip|World_View);
        Project(target,view,projection,World,out);
        if (!products) return false;
        if (capture.products.Read(out[0],view,projection,products,out)) return true;
        math::Matrix_Multiply(out[1],out[0],view);
        if (products&Clip) math::Matrix_Multiply(out[2],out[1],projection);
        return false;
    }
    // Called only after successful command placement. The offered range
    // cannot depend on any earlier slot. Keep the other registers intact,
    // including float3 padding and state inherited by subsequent passes.
    void Compile_Source(frames::Tape& tape,const frames::Mesh& mesh,const Capture& capture,
                        float* storage) noexcept {
        if (!tape.offer || tape.source || tape.view_source || !endpoints.id ||
            !storage || storage!=mesh.constants || mesh.low>255 || mesh.high_count>255-mesh.low ||
            (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
            ((_mm_getcsr()^tape.controls)&~63u)) return;
        // Different shader masks can need multiple matrices, a partial
        // world matrix, or an object-space vector. Leave the ABI reference
        // intact. All interpolation, inversion and layout work belongs to
        // the graphics owner, including on the first view.
        if (capture.channels && capture.grouped && (semantics&(Clip|World_View)) &&
            !(semantics&~(Supported|Eye|Light)) &&
            (!mesh.high_count || (mesh.high_first>=72 && mesh.high_first>=mesh.low)) &&
            (channels=tape.Optional<Channels>())) {
            ++tape.result.channels.planned;
            return;
        }
        // Hand the full ABI upload to graphics. Avoid ACT interpolation,
        // matrix lookup, inverse lighting, constant patching and neighbor
        // template selection on this branch. A failed proof can submit
        // the untouched native spans once, with no dependency on ACT.
        if (frames::independent_registers && capture.grouped && !capture.channels &&
            mesh.paid && tape.tick_geometry && tape.tick_material && tape.Publishing_Assets() &&
            (semantics&(Clip|World_View)) && !(semantics&~(Supported|Eye|Light)) &&
            (!mesh.high_count || mesh.high_first>=72)) {
            if ((rigid_layout=tape.Optional<Channels>())) {
                ++tape.result.rigid_layouts.planned;
                return;
            }
            ++tape.result.rigid_layouts.capacity;
        }
        rigid::Matrix target;
        if (!endpoints.Interpolate(alpha,target) || std::memcmp(&target,&sampled,sizeof target)) return;
        float reference[3][16];
        const bool cached=Reference(capture,target,view,projection,reference);
        for (int i=2;i>=0;--i) {
            Binding found{};
            if (!(semantics&(1u<<i)) || !Locate(mesh,reference[i],found) || found.ambiguous) continue;
            for (float x:reference[i]) if (!std::isfinite(x)) return;
            output={storage+4*found.offset,unsigned(i),tape.controls,found.transpose};
            if (capture.grouped && i==2 && Compile_Object(mesh,reference[0],found,storage))
                ++tape.result.object_outputs;
            std::memset(output.registers,0,64);
            ++tape.result.deferred_sources;
            if (cached) ++tape.result.cached_sources;
            return;
        }
    }
    bool Materialize() const noexcept {
        struct Restore {
            unsigned saved=_mm_getcsr();
            ~Restore() { _mm_setcsr(saved); }
        } restore;
        _mm_setcsr(output.controls);
        rigid::Matrix target;
        if (!endpoints.Interpolate(alpha,target) || std::memcmp(&target,&sampled,sizeof target)) return false;
        float matrices[3][16];
        Project(target,view,projection,1u<<output.matrix,matrices);
        if (output.payload) {
            float eye[4],light[4];
            if (!Object_Vectors(matrices[0],eye,light)) return false;
            std::memcpy(output.payload+4*output.world,target.row,48);
            std::memcpy(output.payload+4*output.eye,eye,16);
            std::memcpy(output.payload+4*output.light,light,inputs.light_lanes*sizeof(float));
        }
        if (output.transpose) math::Matrix_Transpose(output.registers,matrices[output.matrix]);
        else std::memcpy(output.registers,matrices[output.matrix],64);
        return true;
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
    // Resolve a complete, non-overlapping set of dynamic bindings from the
    // actual shader upload. A translated draw must independently prove its
    // own positions and widths against the first view. On failure the
    // caller can still use the untouched, fully owned native data.
    bool Resolve(const frames::Mesh& mesh,const rigid::Matrix& rows,const void* camera,
                 const Object_Inputs& values,Channels& layout,float* packed,
                 const frames::Mesh* original=nullptr,bool* changed=nullptr) const noexcept {
        if (!(semantics&(Clip|World_View)) || (semantics&~(Supported|Eye|Light)) ||
            !mesh.constants || mesh.low>255 || mesh.high_count>255-mesh.low ||
            (mesh.high_count && (mesh.high_first<72 || mesh.high_first<mesh.low ||
             mesh.high_first>255-mesh.high_count))) return false;
        if (original && (!channels || !channels->Matches(*original,semantics) || !original->constants ||
            original->low!=mesh.low || original->high_first!=mesh.high_first ||
            original->high_count!=mesh.high_count)) return false;
        float world[3][16],eye[4],light[4];
        Project(rows,camera,projection,semantics,world);
        if (semantics&(Eye|Light)) {
            Snapshot vectors{};
            vectors.semantics=semantics;
            vectors.inputs=values;
            if (!vectors.Object_Vectors(world[0],eye,light)) return false;
        }
        float* output_values[]={world[0],world[1],world[2],eye,light};
        bool different=false;
        for (unsigned i=0;i<5;++i) {
            if (!(semantics&(1u<<i))) continue;
            auto& b=layout.slots[i];
            auto* data=output_values[i];
            if (i<3) {
                if (!Locate(mesh,data,b,i==0) || b.ambiguous) return false;
                if (b.transpose) math::Matrix_Transpose(data,data);
            } else if (!Locate_Vector(mesh,data,i==3 ? 4u : values.light_lanes,b)) return false;
            for (unsigned j=0;j<i;++j) {
                const auto& prior=layout.slots[j];
                if (prior.registers && prior.offset<b.offset+b.registers && b.offset<prior.offset+prior.registers)
                    return false;
            }
            if (original) {
                const auto& prior=channels->slots[i];
                if (prior.offset!=b.offset || prior.registers!=b.registers || prior.lanes!=b.lanes ||
                    prior.transpose!=b.transpose) return false;
            }
            for (unsigned lane=0;lane<b.lanes;++lane) {
                if (!std::isfinite(data[lane])) return false;
                if (original && (i==1 || i==2))
                    different|=data[lane]!=original->constants[4*b.offset+lane];
            }
            if (std::memcmp(mesh.constants+4*b.offset,data,4*b.lanes)) return false;
        }
        if (!original) {
            layout.payload=mesh.constants;
            layout.low=mesh.low;
            layout.first=mesh.high_first;
            layout.high=mesh.high_count;
            layout.mask=semantics;
            if (!layout.Compile()) return false;
        }
        // Populate every dynamic lane from the pose and vector inputs.
        // Only the gaps come from the ABI, including the fourth lane of a
        // float3 register. The translated case just proved identical slots.
        const auto& plan=original ? *channels : layout;
        if (packed!=mesh.constants) {
            for (unsigned i=0;i<plan.gap_count;++i) {
                const auto gap=plan.gaps[i];
                std::memcpy(packed+gap.start,mesh.constants+gap.start,4*gap.length);
            }
        }
        for (unsigned i=0;i<5;++i) {
            if (!(semantics&(1u<<i))) continue;
            const auto& b=layout.slots[i];
            std::memcpy(packed+4*b.offset,output_values[i],4*b.lanes);
        }
        if (changed) *changed=different;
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
            if (!Object_Vectors(matrices[0],eye,light)) return;
            if (world) {
                if (!Object_Vectors(world,old_eye,old_light)) return;
                if ((semantics&Eye) && !Locate_Vector(mesh,old_eye,4,bindings[3])) return;
                if ((semantics&Light) && !Locate_Vector(mesh,old_light,inputs.light_lanes,bindings[4])) return;
            } else if (!Layout() || !Layout()->valid) return;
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
        if (const auto* layout=Layout(); layout && layout->Matches(mesh,semantics)) {
            // This packet was proved by its first draw. Only the later
            // sample varies. Keep the original W and all static registers.
            std::memcpy(scratch,mesh.constants,16*(mesh.low+mesh.high_count));
            if (alpha<requested && requested<=1.f) {
                Binding slots[5];
                std::memcpy(slots,layout->slots,sizeof slots);
                Retime(mesh,scratch,slots,nullptr,requested,changes);
            }
            return true;
        }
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

// Count each successful world submission once on the packet that drew it.
// Tags 1010 and 1011 distinguish static and sampled tick attachments.
template<class Stats> inline void Record_World_Draw(Stats& stats,rigid::Id id) noexcept {
    ++stats.world_draws;
    if (id>>63) {
        ++stats.tick_worlds;
        if constexpr (requires { stats.sky_draws; })
            stats.sky_draws+=(id>>60)==9;
        if constexpr (requires { stats.attachment_draws; })
            stats.attachment_draws+=(id>>60)==10;
        if constexpr (requires { stats.clip_draws; })
            stats.clip_draws+=(id>>60)==11;
    } else if (id>>62) ++stats.derived_worlds;
}

struct Draw {
    frames::Mesh mesh;
    const Snapshot* pose;

    template<class Device> static HRESULT Execute(Device* device,const frames::Mesh& mesh,const Snapshot* pose,
                                                   frames::Tape::Result& stats) noexcept {
        if (!pose) return mesh.Submit(device);
        if (pose->output.registers && !frames::sample_result) {
            if (!pose->Materialize()) return D3DERR_INVALIDCALL;
            const auto hr=mesh.Submit(device);
            if (SUCCEEDED(hr)) {
                ++stats.source_draws;
                stats.object_draws+=pose->output.payload!=nullptr;
                Record_World_Draw(stats,pose->endpoints.id);
            }
            return hr;
        }
        alignas(16) float scratch[4*255];
        Snapshot::Changes changes;
        auto* compile=frames::sample_result ? nullptr : pose->channels ? pose->channels : pose->rigid_layout;
        bool rebuilt;
        if (compile) {
            *compile={};
            rigid::Matrix rows=pose->endpoints.current;
            const bool sampled=pose->alpha==1.f || pose->endpoints.Interpolate(pose->alpha,rows);
            rebuilt=sampled && !std::memcmp(&rows,&pose->sampled,sizeof rows) &&
                pose->Resolve(mesh,rows,pose->view,pose->inputs,*compile,scratch);
        } else rebuilt=pose->Rebuild(mesh,scratch,frames::sample_alpha,changes);
        if (!rebuilt) ++stats.world_rejected;
        auto hr=mesh.Submit(device,rebuilt ? scratch : nullptr);
        const auto at=changes.count && pose->observe && SUCCEEDED(hr) ? frames::Stamp() : 0;
        if (changes.count) hr=changes.Restore(device,mesh,hr);
        if (at && SUCCEEDED(hr)) frames::Observe_Retimed(pose->endpoints.id,changes.target.row,at);
        if (compile && pose->rigid_layout && SUCCEEDED(hr)) {
            compile->valid=rebuilt;
            stats.rigid_layouts.exact+=rebuilt;
            stats.rigid_layouts.fallback+=!rebuilt;
        } else if (compile && SUCCEEDED(hr)) {
            if (rebuilt) {
                pose->channels->valid=true;
                ++stats.channels.exact;
                stats.channels.matrices+=unsigned(bool(pose->semantics&World))+
                    unsigned(bool(pose->semantics&World_View))+unsigned(bool(pose->semantics&Clip));
                stats.channels.eyes+=bool(pose->semantics&Eye);
                stats.channels.lights+=bool(pose->semantics&Light);
            } else ++stats.channels.fallback;
        }
        if (changes.count && pose->channels && pose->channels->Matches(mesh,pose->semantics) && SUCCEEDED(hr))
            ++stats.channels.retimed;
        if (rebuilt && SUCCEEDED(hr)) {
            if (changes.count) ++stats.retimed_worlds;
            Record_World_Draw(stats,pose->endpoints.id);
        }
        return hr;
    }
    template<class Device> HRESULT Submit(Device* device,frames::Tape::Result& stats) const noexcept {
        return Execute(device,mesh,pose,stats);
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9* device) const noexcept {
        return Submit(device,out.result);
    }
};
// The pointer fits the existing command alignment gap on the x64 target.
static_assert(sizeof(Draw)==((sizeof(frames::Mesh)+15u)&~std::size_t(15)));

// Index the actual commands after placement, never the transient task or
// native renderer. A collision only increases the number of fresh draws.
struct Mapped_Index;
struct Library {
    const Draw* entries[2048]{};
    Mapped_Index* mapped=nullptr;
    static unsigned Key(const frames::Mesh& mesh,rigid::Id id) noexcept {
        const auto key=(reinterpret_cast<std::uintptr_t>(mesh.Resources().stream.Get())>>4)^id;
        return static_cast<unsigned>((key*11400714819323198485ull)>>53);
    }
    static bool Same(const frames::Mesh& a,const frames::Mesh& b) noexcept {
        const auto& x=a.Resources();
        const auto& y=b.Resources();
        return x.indices.Get()==y.indices.Get() && x.stream.Get()==y.stream.Get() &&
            x.declaration.Get()==y.declaration.Get() && a.stride==b.stride &&
            a.base.vertices==b.base.vertices && a.base.triangles==b.base.triangles &&
            a.levels==b.levels && a.selected==b.selected && a.count==b.count &&
            (!a.count || !std::memcmp(a.table,b.table,a.count*sizeof(*a.table))) &&
            a.low==b.low && a.high_first==b.high_first && a.high_count==b.high_count;
    }
    const Draw* Find(const frames::Mesh& mesh,const Capture* capture,
                     const void* projection=nullptr) const noexcept {
        const Draw* fallback=nullptr;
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
            // Several effect passes may use the same geometry and pose.
            // Prefer a proven matching layout, keeping the first exact
            // geometry match available for the ordinary delta path.
            if (!capture || !projection) return entry;
            if (!fallback) fallback=entry;
            const auto& p=*entry->pose;
            if (entry->mesh.paid && p.channels && p.channels->Matches(entry->mesh,capture->semantics) &&
                p.endpoints.laser==capture->endpoints.laser &&
                (!(p.semantics&Light) || p.inputs.light_lanes==capture->inputs.light_lanes) &&
                !std::memcmp(p.projection,projection,64)) return entry;
        }
        return fallback;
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
                   const void* view,const void* projection,float* storage=nullptr) noexcept {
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
            if (tape->offer && (!storage || mesh.low>255 || mesh.high_count>255-mesh.low || mesh.count>256 ||
                !tape->Last_Reservation(storage,16*(mesh.low+mesh.high_count)+mesh.count*sizeof(*mesh.table)) ||
                (mesh.count && mesh.table!=reinterpret_cast<const frames::Mesh::Level*>(storage+4*(mesh.low+mesh.high_count)))))
                storage=nullptr;
            Draw draw{std::move(mesh),pose};
            if (auto* stored=tape->Store("DrawMesh",std::move(draw))) {
                pose->Compile_Source(*tape,stored->mesh,capture,storage);
                capture.placed=stored;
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
