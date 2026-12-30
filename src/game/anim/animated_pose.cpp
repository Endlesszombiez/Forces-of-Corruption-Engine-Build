#include "game/anim/animated_pose.hpp"
#include "pose_publication.hpp"
#include "game/render/tick_transforms.hpp"
#include "game/anim/pose_session.hpp"
#include "game/anim/animation_math.hpp"
#include "game/anim/skeleton.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/render_statistics.hpp"
#include "core/hook.hpp"
#include <memory>
#include <stdexcept>
namespace engine::animation {
namespace {
// Both inlined matrix products use this grouping; translation's final pair is
// added separately in the machine code (unlike a left-associated four-term sum).
void Compose_Bone_Scalar(const Bone_Matrix* parent,const Bone_Matrix* local,Bone_Matrix* result,bool bind);
void Compose_Bone(const Bone_Matrix* parent,const Bone_Matrix* local,Bone_Matrix* result,bool bind) {
    Pose_Session::Compose(*parent,*local,*result,[&](Bone_Matrix& matrix) {
        Compose_Bone_Scalar(parent,local,&matrix,bind);
    });
}
void Compose_Bone_Scalar(const Bone_Matrix* parent,const Bone_Matrix* local,Bone_Matrix* result,bool bind) {
    for(std::size_t r=0;r<3;++r) {
        const auto* a=parent->Row[r];
        result->Row[r][0]=(a[0]*local->Row[0][0]+local->Row[1][0]*a[1])+a[2]*local->Row[2][0];
        result->Row[r][1]=(local->Row[1][1]*a[1]+a[0]*local->Row[0][1])+a[2]*local->Row[2][1];
        result->Row[r][2]=(local->Row[0][2]*a[0]+a[1]*local->Row[1][2])+a[2]*local->Row[2][2];
        const float pair=bind?(a[0]*local->Row[0][3]+a[1]*local->Row[1][3]):(a[1]*local->Row[1][3]+local->Row[0][3]*a[0]);
        result->Row[r][3]=pair+(a[2]*local->Row[2][3]+a[3]);
    }
}
}
void Evaluate_Animated_Skeleton(void* self,std::uintptr_t,const void* root,void* animation,float time) {
    poses::publication.Revoke(self);
    auto* skeleton=static_cast<Skeleton*>(self); const auto* transform=static_cast<const Bone_Matrix*>(root);
    if(skeleton->Count<0) throw std::invalid_argument("Negative bone count");
    if(!skeleton->Count) return;
    if(!animation) throw std::invalid_argument("Missing animation clip");
    const auto count=static_cast<std::size_t>(skeleton->Count);
    // Per-evaluation storage supports concurrent and reentrant sampling. Allocate
    // before mutating the pose so allocation failure preserves the prior state.
    const bool native=Pose_Session::Known(animation);
    const bool check=native && poses::publication.Checking();
    const float* selected=nullptr;
    if (native && !check && graphics::tick_transforms::evaluation) {
        selected=graphics::tick_transforms::Evaluation::Select(transform->Row[0]);
        if (const auto pose=poses::publication.Lookup(*skeleton,selected,animation,time)) {
            pose.Commit(*skeleton);
            auto* counter=graphics::Statistics_Field<float,0x24>()+graphics::Statistics().Index*12;
            *counter+=static_cast<float>(skeleton->Count);
            return;
        }
    }
    // Raw and quantized counts both return the track count in EAX.
    const auto tracks=native ? reinterpret_cast<unsigned (*)(void*)>(
        (*static_cast<void***>(animation))[8])(animation) : 0u;
    Sample_Lease<Bone_Matrix> lease(native && tracks==count-1 ? count : 0);
    const auto capacity=tracks>count ? tracks : count;
    std::unique_ptr<Bone_Matrix,decltype(&foundation::Deallocate)> storage(
        lease.Get() ? nullptr : static_cast<Bone_Matrix*>(foundation::Allocate(capacity*sizeof(Bone_Matrix))),
        &foundation::Deallocate);
    auto* matrices=lease.Get() ? lease.Get() : storage.get();
    // Signature from call site 0x140146907, slot 11: rcx animation,
    // xmm1 sample time, r8 output matrices (rdx is volatile scratch).
    auto sample=[&] {
        reinterpret_cast<void (*)(void*,float,void*)>((*static_cast<void***>(animation))[11])(animation,time,matrices);
    };
    if (lease.Get()) Pose_Session::Current()->Sample_Local(animation,time,tracks,matrices,sample);
    else sample();
    if (!selected) selected=graphics::tick_transforms::Evaluation::Select(transform->Row[0]);
    std::memmove(skeleton->Matrices[0].First,selected,sizeof(Bone_Matrix));
    for(std::int32_t bone=1;bone<skeleton->Count;++bone) {
        const auto parent=skeleton->Constants->Parents.First[bone];
        if(((static_cast<std::uint8_t>((skeleton->Flags.First[bone]&0x78)-0x30))&0xf7)==0) {
            for(std::size_t r=0;r<3;++r) for(std::size_t c=0;c<4;++c) skeleton->Matrices[0].First[bone].Row[r][c]=skeleton->Matrices[0].First[parent].Row[r][c];
        } else Compose_Bone(&skeleton->Matrices[0].First[parent],matrices+bone-1,&skeleton->Matrices[0].First[bone],false);
        // Signature from call site 0x140146ac6, slot 14: rcx animation,
        // edx track index, xmm2 time; AL used as the visibility flag.
        using Visible=std::uint8_t (*)(void*,std::int32_t,float);
        const auto visible=reinterpret_cast<Visible>((*static_cast<void***>(animation))[14])(animation,bone-1,time);
        skeleton->Flags.First[bone]^=static_cast<std::uint8_t>(((visible<<2)^skeleton->Flags.First[bone])&4);
        if(skeleton->Animation) {
            void* other=skeleton->Animation;
            // Signature from call site 0x140146aea, slot 15: rcx, edx; AL tested.
            if(!reinterpret_cast<bool (*)(void*,std::int32_t)>((*static_cast<void***>(other))[15])(other,bone-1)) {
                Bone_Matrix sampled;
                // Signature from call site 0x140146b04, slot 12: rcx, edx,
                // xmm2 alternate time, r9 output 0x30-byte matrix.
                other=skeleton->Animation;
                reinterpret_cast<void (*)(void*,std::int32_t,float,void*)>((*static_cast<void***>(other))[12])(other,bone-1,skeleton->Rate,&sampled);
                multiply_resource_transforms(&skeleton->Matrices[0].First[skeleton->Constants->Parents.First[bone]].Row[0][0],&sampled.Row[0][0],&skeleton->Matrices[0].First[bone].Row[0][0]);
            }
            other=skeleton->Animation;
            // Signature from call site 0x140146b49, slot 14: rcx, edx, xmm2; AL read.
            const auto otherVisible=reinterpret_cast<Visible>((*static_cast<void***>(other))[14])(other,bone-1,skeleton->Rate);
            const auto flags=skeleton->Flags.First[bone];
            if(otherVisible!=(flags&1)) skeleton->Flags.First[bone]=static_cast<std::uint8_t>(((otherVisible<<2)^flags)&4)^flags;
        }
        if(skeleton->Flags.First[bone]&2) {
            const auto previous=skeleton->Matrices[0].First[bone];
            multiply_resource_transforms(&previous.Row[0][0],&skeleton->Matrices[2].First[bone].Row[0][0],&skeleton->Matrices[0].First[bone].Row[0][0]);
        }
        Compose_Bone(&skeleton->Matrices[0].First[bone],&skeleton->Constants->Inverse_Bind.First[bone],&skeleton->Matrices[1].First[bone],true);
    }
    // In verification mode finish all native sampling calls first, then
    // acquire the result. A lease never spans an application callback.
    if (check) {
        if (const auto pose=poses::publication.Lookup(*skeleton,selected,animation,time))
            pose.Commit(*skeleton);
    }
    auto* counter=graphics::Statistics_Field<float,0x24>()+graphics::Statistics().Index*12;
    *counter+=static_cast<float>(skeleton->Count);
}
REIMPL_REPLACE(0x1401467b0,engine::animation::Evaluate_Animated_Skeleton);
namespace {
template<class Fn> Fn Slot(void* object,std::size_t slot){return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);}

}

namespace {
void Compose_Skeleton_Scalar(const Bone_Matrix& parent, const Bone_Matrix& local, Bone_Matrix& output, bool bind_pose);
void Compose_Skeleton(const Bone_Matrix& parent, const Bone_Matrix& local, Bone_Matrix& output, bool bind_pose) {
    Pose_Session::Compose(parent,local,output,[&](Bone_Matrix& matrix) {
        Compose_Skeleton_Scalar(parent,local,matrix,bind_pose);
    });
}
void Compose_Skeleton_Scalar(const Bone_Matrix& parent, const Bone_Matrix& local, Bone_Matrix& output, bool bind_pose) {
    for (std::size_t r = 0; r < 3; ++r) {
        const auto& p = parent.Row[r]; auto& d = output.Row[r];
        // The unanimated first component adds x then y; animated/bind adds y then x.
        if (bind_pose) d[0] = (local.Row[1][0] * p[1] + p[0] * local.Row[0][0]) + local.Row[2][0] * p[2];
        else d[0] = (local.Row[0][0] * p[0] + local.Row[1][0] * p[1]) + p[2] * local.Row[2][0];
        d[1] = (local.Row[1][1] * p[1] + local.Row[0][1] * p[0]) + p[2] * local.Row[2][1];
        d[2] = (local.Row[1][2] * p[1] + local.Row[0][2] * p[0]) + local.Row[2][2] * p[2];
        d[3] = (p[1] * local.Row[1][3] + p[0] * local.Row[0][3]) + (local.Row[2][3] * p[2] + p[3]);
    }
}
}
float Evaluate_Static_Skeleton(void* self, std::uintptr_t, const float* root) {
    poses::publication.Revoke(self);
    auto* skeleton = static_cast<Skeleton*>(self);
    if(skeleton->Count<0) throw std::invalid_argument("Negative bone count");
    if(!skeleton->Count) return *(graphics::Statistics_Field<float,0x24>()+graphics::Statistics().Index*12);
    auto* first = &skeleton->Matrices[0].First[0];
    root=graphics::tick_transforms::Evaluation::Select(root);
    bool deferred=false;
    const auto prepared=poses::publication.Lookup(*skeleton,root,nullptr,0,&deferred);
    if (!prepared || prepared.verify) {
        for (std::size_t i = 0; i < 12; ++i) first->Row[i / 4][i % 4] = root[i];
        for (std::int32_t i = 1; i < skeleton->Count; ++i) {
            const auto parent_index = skeleton->Constants->Parents.First[i];
            if (!skeleton->Animation) {
                Compose_Skeleton(skeleton->Matrices[0].First[parent_index], skeleton->Constants->Local.First[i], skeleton->Matrices[0].First[i], false);
                const auto flags = skeleton->Flags.First[i];
                skeleton->Flags.First[i] = static_cast<std::uint8_t>(flags ^ (((flags << 2) ^ flags) & 4));
            } else {
                Bone_Matrix local;
                // alAnim slots 12/14: alRawAnim 19e780/19eba0 and alQuantizedAnim
                // 1a0240/1a0570. Arguments (this,joint,float frame[,Bone_Matrix*]); slot14 AL.
                Slot<void (*)(void*, std::int32_t, float, Bone_Matrix*)>(skeleton->Animation, 12)(skeleton->Animation, i - 1, skeleton->Rate, &local);
                Compose_Skeleton(skeleton->Matrices[0].First[parent_index], local, skeleton->Matrices[0].First[i], true);
                const auto enabled = Slot<std::uint8_t (*)(void*, std::int32_t, float)>(skeleton->Animation, 14)(skeleton->Animation, i - 1, skeleton->Rate);
                skeleton->Flags.First[i] = static_cast<std::uint8_t>(skeleton->Flags.First[i] ^ (((enabled << 2) ^ skeleton->Flags.First[i]) & 4));
            }
            if (skeleton->Flags.First[i] & 2) {
                Bone_Matrix local = skeleton->Matrices[0].First[i];
                multiply_resource_transforms(&local.Row[0][0], &skeleton->Matrices[2].First[i].Row[0][0], &skeleton->Matrices[0].First[i].Row[0][0]);
            }
            Compose_Skeleton(skeleton->Matrices[0].First[i], skeleton->Constants->Inverse_Bind.First[i], skeleton->Matrices[1].First[i], true);
        }
    }
    if (prepared) prepared.Commit(*skeleton);
    else if (deferred) poses::publication.Late_Static(*skeleton,root);
    auto* counter=graphics::Statistics_Field<float,0x24>()+graphics::Statistics().Index*12;
    *counter+=static_cast<float>(skeleton->Count);
    return *counter;
}
REIMPL_REPLACE(0x140146310,engine::animation::Evaluate_Static_Skeleton);

namespace {
void Copy_Bone(Bone_Matrix& out,const Bone_Matrix& in) { out=in; }
// Preserve the evaluator's scalar SSE addition order (different from its helper).
void Compose_Blended_Scalar(const Bone_Matrix& parent,const Bone_Matrix& local,Bone_Matrix& out,bool bind);
void Compose_Blended(const Bone_Matrix& parent,const Bone_Matrix& local,Bone_Matrix& out,bool bind) {
    Pose_Session::Compose(parent,local,out,[&](Bone_Matrix& matrix) {
        Compose_Blended_Scalar(parent,local,matrix,bind);
    });
}
void Compose_Blended_Scalar(const Bone_Matrix& parent,const Bone_Matrix& local,Bone_Matrix& out,bool bind) {
    const auto* m=&local.Row[0][0];
    for(int row=0;row<3;++row) {
        const auto* p=parent.Row[row]; auto* q=out.Row[row];
        q[0]=bind ? (m[4]*p[1]+m[0]*p[0])+m[8]*p[2] : (m[0]*p[0]+m[4]*p[1])+m[8]*p[2];
        q[1]=(m[1]*p[0]+m[5]*p[1])+m[9]*p[2];
        q[2]=(m[2]*p[0]+m[6]*p[1])+m[10]*p[2];
        q[3]=(m[7]*p[1]+m[3]*p[0])+(m[11]*p[2]+p[3]);
    }
}

}
void* Evaluate_Blended_Skeleton(void* self,std::uintptr_t,const float* root,void* clipA,float frameA,void* clipB,float frameB,float blend) {
    poses::publication.Revoke(self);
    auto* state=static_cast<Skeleton*>(self);
    if(state->Count<0) throw std::invalid_argument("Negative bone count");
    if(!state->Count) return graphics::Statistics_Field<float,0x24>();
    if(!clipA||!clipB) throw std::invalid_argument("Missing blend clip");
    root=graphics::tick_transforms::Evaluation::Select(root);
    for(int r=0;r<3;++r)for(int c=0;c<4;++c)state->Matrices[0].First[0].Row[r][c]=root[r*4+c];
    for(std::int32_t i=1;i<state->Count;++i) {
        const auto parent=state->Constants->Parents.First[i]; const auto track=i-1;
        const auto flags=state->Flags.First[i]&0x78;
        if(flags==0x30 || flags==0x38) Copy_Bone(state->Matrices[0].First[i],state->Matrices[0].First[parent]);
        else {
            float qa[4],qb[4],q[4],ta[4],tb[4]; Bone_Matrix local;
            // alAnim slots12/13/14/15; alRawAnim 14019e780/19ea50/19eba0/13b7d0,
            // alQuantizedAnim 1401a0240/1a02d0/1a0570/1a1ca0 agree on parameters.
            using Sample=void(*)(void*,std::int32_t,float,float*,float*);
            Slot<Sample>(clipA,13)(clipA,track,frameA,qa,ta); Slot<Sample>(clipB,13)(clipB,track,frameB,qb,tb);
            const float x=(tb[0]-ta[0])*blend+ta[0],y=(tb[1]-ta[1])*blend+ta[1],z=(tb[2]-ta[2])*blend+ta[2];
            interpolate_animation_quaternion(qa,qb,blend,q); quaternion_animation_matrix(q,&local.Row[0][0]);
            local.Row[0][3]=x; local.Row[1][3]=y; local.Row[2][3]=z;
            Compose_Blended(state->Matrices[0].First[parent],local,state->Matrices[0].First[i],false);
        }
        using Active=bool(*)(void*,std::int32_t,float);
        const auto a=Slot<Active>(clipA,14)(clipA,track,frameA); const auto b=Slot<Active>(clipB,14)(clipB,track,frameB);
        state->Flags.First[i]^=static_cast<std::uint8_t>(((a|b)<<2 ^ state->Flags.First[i])&4);
        if(state->Animation) {
            if(!Slot<bool(*)(void*,std::int32_t)>(state->Animation,15)(state->Animation,track)) {
                Bone_Matrix local; auto* clip=state->Animation;
                Slot<void(*)(void*,std::int32_t,float,float*)>(clip,12)(clip,track,state->Rate,&local.Row[0][0]);
                multiply_resource_transforms(&state->Matrices[0].First[state->Constants->Parents.First[i]].Row[0][0],&local.Row[0][0],&state->Matrices[0].First[i].Row[0][0]);
            }
            auto* clip=state->Animation; const auto active=Slot<Active>(clip,14)(clip,track,state->Rate);
            const auto f=state->Flags.First[i]; if(active!=(f&1)) state->Flags.First[i]=static_cast<std::uint8_t>(((active<<2 ^ f)&4)^f);
        }
        if(state->Flags.First[i]&2) { Bone_Matrix local; Copy_Bone(local,state->Matrices[0].First[i]); multiply_resource_transforms(&local.Row[0][0],&state->Matrices[2].First[i].Row[0][0],&state->Matrices[0].First[i].Row[0][0]); }
        Compose_Blended(state->Matrices[0].First[i],state->Constants->Inverse_Bind.First[i],state->Matrices[1].First[i],true);
    }
    auto* profile=graphics::Statistics_Field<float,0x24>();
    profile[graphics::Statistics().Index*12]+=static_cast<float>(state->Count);return profile;
}
REIMPL_REPLACE(0x140146d50,engine::animation::Evaluate_Blended_Skeleton);

}
