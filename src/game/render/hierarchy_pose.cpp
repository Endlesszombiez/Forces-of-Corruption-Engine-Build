#include "game/render/hierarchy_pose.hpp"
#include "tick_transforms.hpp"
#include "game/anim/pose_session.hpp"
#include "game/anim/animated_pose.hpp"
#include "game/anim/skeleton.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {
struct Pose_Transform { float Values[12]; };
static_assert(sizeof(Pose_Transform)==0x30);
struct Pose_Type { void* Unknown; Pose_Type* Next; };
static_assert(offsetof(Pose_Type,Next)==8);
struct Pose_Child_View { void** Vtable; std::uint8_t Unknown08[0x28]; std::uint8_t Flags; std::uint8_t Type_Flags; std::uint8_t Unknown32[0xe6]; std::int32_t Bone; };
static_assert(offsetof(Pose_Child_View,Vtable)==0);
static_assert(offsetof(Pose_Child_View,Flags)==0x30);
static_assert(offsetof(Pose_Child_View,Type_Flags)==0x31);
static_assert(offsetof(Pose_Child_View,Bone)==0x118);
struct Bone_Attachment { std::int32_t Bone; std::uint32_t Unknown04; Pose_Child_View* Object; };
static_assert(offsetof(Bone_Attachment,Bone)==0);
static_assert(offsetof(Bone_Attachment,Object)==8);
static_assert(sizeof(Bone_Attachment)==0x10);
struct Hierarchy_Pose_View {
    std::uint8_t Unknown00[0x30]; std::uint8_t Flags; std::uint8_t Unknown31[7]; Pose_Transform Root;
    std::uint8_t Unknown68[0x48]; void* Parent; std::uint8_t Unknownb8[0x30]; animation::Skeleton* Skeleton;
    game_stl::Vector<Bone_Attachment> Attachments; std::uint8_t Unknown108[0x68];
    std::uint32_t Mode; std::uint32_t Unknown174; void* ClipA; float FrameA; std::uint32_t Unknown184;
    void* ClipB; float FrameB; float Blend;
};
static_assert(offsetof(Hierarchy_Pose_View,Flags)==0x30);
static_assert(offsetof(Hierarchy_Pose_View,Root)==0x38);
static_assert(offsetof(Hierarchy_Pose_View,Parent)==0xb0);
static_assert(offsetof(Hierarchy_Pose_View,Skeleton)==0xe8);
static_assert(offsetof(Hierarchy_Pose_View,Attachments)==0xf0);
static_assert(offsetof(Hierarchy_Pose_View,Mode)==0x170);
static_assert(offsetof(Hierarchy_Pose_View,ClipA)==0x178);
static_assert(offsetof(Hierarchy_Pose_View,FrameA)==0x180);
static_assert(offsetof(Hierarchy_Pose_View,ClipB)==0x188);
static_assert(offsetof(Hierarchy_Pose_View,FrameB)==0x190);
static_assert(offsetof(Hierarchy_Pose_View,Blend)==0x194);

}
void Update_Hierarchy_Pose(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* object=static_cast<Hierarchy_Pose_View*>(self);
    if(object->Parent) {
        // signature from call site 0x14012c7d8: rcx parent; entry integer arguments pass through.
        auto** slots=*static_cast<void***>(object->Parent);
        reinterpret_cast<void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(slots[15])(object->Parent,pass_rdx,pass_r8,pass_r9);
    }
    if(!(object->Flags&0x20)) return;
    // The old scene-owner lookup supplied only a discarded evaluator argument.
    // Its traversal has no pose effect; all three evaluators use owned state.
    constexpr std::uintptr_t unused=0;
    // The late path needs the same clip identity even if no batch was
    // submitted. A clip switch or reload always cuts interpolation.
    tick_transforms::Playback playback{};
    if (tick_transforms::rendering && object->Mode==1) {
        playback={tick_transforms::Token(reinterpret_cast<std::uintptr_t>(object->ClipA)),
            animation::Pose_Session::Generation(),std::bit_cast<unsigned>(object->FrameA)};
    }
    tick_transforms::Evaluation publication(object->Root.Values,object->Parent,playback);
    switch(object->Mode) {
    case 0: animation::Evaluate_Static_Skeleton(object->Skeleton,unused,object->Root.Values);break;
    case 1: animation::Evaluate_Animated_Skeleton(object->Skeleton,unused,&object->Root,object->ClipA,object->FrameA);break;
    case 2: animation::Evaluate_Blended_Skeleton(object->Skeleton,unused,object->Root.Values,object->ClipA,object->FrameA,object->ClipB,object->FrameB,object->Blend);break;
    }
    object->Flags&=0xdf;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(object->Attachments.Last-object->Attachments.First);++i) {
        auto& record=object->Attachments.First[i];auto* child=record.Object;std::int32_t bone=record.Bone;
        if (tick_transforms::rendering) {
            const bool eligible=!(child->Type_Flags&2) && bone>=0 && bone<object->Skeleton->Count &&
                !(object->Skeleton->Flags.First[bone]&0x78);
            publication.Bind(reinterpret_cast<const float*>(reinterpret_cast<const std::byte*>(child)+0x38),
                self,bone,eligible ? object->Skeleton->Matrices[0].First[bone].Row[0] : nullptr,i);
        }
        // signature from call site 0x14012c915: rcx child, rdx transform; r8 is slot-address scratch.
        reinterpret_cast<void(*)(void*,const animation::Bone_Matrix*)>(child->Vtable[11])(child,object->Skeleton->Matrices[0].First+bone);
        if(!bone) {
            // signature from call site 0x14012c923: rcx child, pointer return in rax.
            auto* node=reinterpret_cast<Pose_Type*(*)(void*)>(child->Vtable[4])(child);
            for(;node;node=node->Next) if(node==engine::graphics::Mesh_Type<Pose_Type>()) { if(child && (child->Type_Flags&8)) bone=child->Bone;break; }
        }
        child->Flags^=static_cast<std::uint8_t>((~(object->Skeleton->Flags.First[bone]>>1)^child->Flags)&2);
    }
}
REIMPL_REPLACE(0x14012c7c0,engine::graphics::Update_Hierarchy_Pose);
}
