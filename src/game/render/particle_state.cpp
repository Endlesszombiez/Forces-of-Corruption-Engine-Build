#include "particle_state.hpp"
#include "particles.hpp"
#include "particle_geometry.hpp"
#include "transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include <windows.h>
#include <cstring>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Object at +0x118 of AoOwner: flags and a pair of links used by the
// relink routine.
struct AoInner {
    std::uint8_t Pad0[0x410];
    std::int32_t Value_410;
    std::uint8_t Pad414[0x87f - 0x414];
    std::uint8_t Flag_87f;
    std::uint8_t Pad880[0x8a0 - 0x880];
    std::uint8_t Flag_8a0;
    std::uint8_t Pad8a1[0x8c4 - 0x8a1];
    std::int32_t Count_8c4;
    std::uint8_t Pad8c8[0x1107 - 0x8c8];
    std::uint8_t Flag_1107;
    AoInner* Link_1108;
    AoInner* Link_1110;
};
static_assert(offsetof(AoInner, Value_410) == 0x410);
static_assert(offsetof(AoInner, Flag_87f) == 0x87f);
static_assert(offsetof(AoInner, Flag_8a0) == 0x8a0);
static_assert(offsetof(AoInner, Count_8c4) == 0x8c4);
static_assert(offsetof(AoInner, Flag_1107) == 0x1107);
static_assert(offsetof(AoInner, Link_1108) == 0x1108);
static_assert(offsetof(AoInner, Link_1110) == 0x1110);
static_assert(sizeof(AoInner) == 0x1118);

// Object at +0x100 of AoOwner (a small context with one flag at +0xc8).
struct AoCtx {
    std::uint8_t Pad0[0xc8];
    std::uint8_t Flag_c8;
};
static_assert(offsetof(AoCtx, Flag_c8) == 0xc8);

// `this` for the routines that work on the AoCtx/AoInner pair.
struct AoOwner {
    std::uint8_t Pad0[0xf8];
    std::int32_t Count_f8;
    std::uint8_t Padfc[0x4];
    AoCtx* Ctx_100;
    std::uint8_t Pad108[0x10];
    AoInner* Inner_118;
    std::uint8_t Pad120[0x194 - 0x120];
    std::uint8_t Flag_194;
    std::uint8_t Pad195[0x1bd - 0x195];
    std::uint8_t Flag_1bd;
    std::uint8_t Pad1be[0x1c4 - 0x1be];
    float Vec_1c4[3];
    float Vec_1d0[3];
    float Vec_1dc[3];
    float Vec_1e8[3];
    std::uint8_t Pad1f4[0x258 - 0x1f4];
    std::int32_t Int_258;
    std::int32_t Int_25c;
    std::uint8_t Pad260[0x268 - 0x260];
    std::uint8_t Flag_268;
};
static_assert(offsetof(AoOwner, Count_f8) == 0xf8);
static_assert(offsetof(AoOwner, Ctx_100) == 0x100);
static_assert(offsetof(AoOwner, Inner_118) == 0x118);
static_assert(offsetof(AoOwner, Flag_194) == 0x194);
static_assert(offsetof(AoOwner, Flag_1bd) == 0x1bd);
static_assert(offsetof(AoOwner, Vec_1c4) == 0x1c4);
static_assert(offsetof(AoOwner, Vec_1d0) == 0x1d0);
static_assert(offsetof(AoOwner, Vec_1dc) == 0x1dc);
static_assert(offsetof(AoOwner, Vec_1e8) == 0x1e8);
static_assert(offsetof(AoOwner, Int_258) == 0x258);
static_assert(offsetof(AoOwner, Int_25c) == 0x25c);
static_assert(offsetof(AoOwner, Flag_268) == 0x268);

struct SelectionInfo { std::uint8_t Pad[0x410]; std::int32_t Id; std::uint8_t Selected; };
FIELD(SelectionInfo,Id,0x410); FIELD(SelectionInfo,Selected,0x414);
struct SelectionItem { std::uint8_t Pad[0x118]; SelectionInfo* Info; };
FIELD(SelectionItem,Info,0x118);
struct SelectionOwner { std::uint8_t Pad[0xc8]; std::uint8_t Active; std::uint8_t Padc9[7]; SelectionItem** First; SelectionItem** Last; std::uint64_t Capacity; std::int32_t SelectedIndex; };
FIELD(SelectionOwner,Active,0xc8); FIELD(SelectionOwner,First,0xd0); FIELD(SelectionOwner,Last,0xd8); FIELD(SelectionOwner,SelectedIndex,0xe8);

float Clear_Sign(float value){std::uint32_t bits;std::memcpy(&bits,&value,4);bits&=0x7fffffff;std::memcpy(&value,&bits,4);return value;}
#undef FIELD
}
namespace leaf {
void Set_Particle_Transient_Flag(void* self,std::uint8_t flag){static_cast<engine::graphics::Particles*>(self)->Flag108=flag;}
void Clear_Particle_Transient_Flag(void* self){static_cast<engine::graphics::Particles*>(self)->Flag108=0;}
std::uint64_t Relink_Inner_1108_1110(void* self_) {
    auto* self = static_cast<AoOwner*>(self_);
    if (self->Ctx_100 == nullptr) {
        return 0;  // rax is not set on this path
    }
    AoOwner* found = static_cast<AoOwner*>(leaf::Find_Holder_Index_By_Id(self->Ctx_100, self->Int_258,
                                            static_cast<std::uint32_t*>(nullptr)));
    if (found != nullptr) {
        AoInner* inner = found->Inner_118;
        self->Inner_118->Link_1108 = inner;
        inner->Flag_1107 = 1;
    }
    found = static_cast<AoOwner*>(leaf::Find_Holder_Index_By_Id(self->Ctx_100, self->Int_25c,
                                   static_cast<std::uint32_t*>(nullptr)));
    if (found != nullptr) {
        AoInner* inner = found->Inner_118;
        self->Inner_118->Link_1110 = inner;
        inner->Flag_1107 = 1;
    }
    // Tail call: its rax is the result.
    return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self_, std::uint8_t{0}));
}

std::uint64_t Set_Inner_410_And_Refresh(void* self_, std::uint32_t value) {
    auto* self = static_cast<AoOwner*>(self_);
    self->Inner_118->Value_410 = static_cast<std::int32_t>(value);
    if (self->Flag_268 == 0 && self->Inner_118->Flag_87f == 0) {
        // The early exit leaves the +0x118 pointer in rax.
        return reinterpret_cast<std::uintptr_t>(self->Inner_118);
    }
    return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self_, std::uint8_t{1}));
}

void Reset_Flag_194_If_Pending(void* self_) {
    auto* self = static_cast<AoOwner*>(self_);
    AoInner* inner = self->Inner_118;
    if (inner->Flag_1107 != 0 || (inner->Flag_8a0 != 0 && inner->Count_8c4 != 0)) {
        leaf::Reset_State_And_Record_Indices_BV(self_);
        self->Flag_194 = 0;
    }
}

void Init_Vectors_1c4_1d0(void* self_) {
    auto* self = static_cast<AoOwner*>(self_);
    if (self->Ctx_100->Flag_c8 == 0 || *engine::graphics::Particle_Override_Field() != 0) {
        self->Flag_1bd = 0;
        if (self->Count_f8 > 0) {
            // The box helper consumes only RCX/RDX/R8; entry R9 is unused.
            leaf::Set_Box_From_Corners_BY(self->Vec_1c4, self->Vec_1dc, self->Vec_1e8);
            return;
        }
        for (int i = 0; i < 3; ++i) {
            self->Vec_1c4[i] = 0.5f;
            self->Vec_1d0[i] = 0.5f;
        }
    }
}
std::uint32_t Select_Item_NT(void* self,std::int32_t id) {
    using ThreadId=std::uint32_t(*)();
    const auto thread=::GetCurrentThreadId();
    if (thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return thread&0xffffff00U;
    auto* p=static_cast<SelectionOwner*>(self); p->SelectedIndex=-1; bool found=false;
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(p->Last-p->First);++i) {
        auto* info=p->First[i]->Info;
        if (!found && info->Id==id) { p->SelectedIndex=static_cast<std::int32_t>(i); found=true; p->First[i]->Info->Selected=1; }
        else info->Selected=static_cast<std::uint8_t>(id==-1);
    }
    p->Active=static_cast<std::uint8_t>(p->SelectedIndex!=-1);
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(p->Last-p->First);++i) {
        auto* item=p->First[i]; Reset_State_And_Record_Indices_BV(item);
        Clear_Particle_Transient_Flag(item);
    }
    return found?1U:0U;
}
void Set_Box_From_Corners_BY(float* box,const float* first,const float* second) {
    const float sx=first[0]+second[0]; box[0]=sx;
    const float sy=second[1]+first[1]; box[1]=sy;
    const float sz=first[2]+second[2];
    box[0]=sx*0.5f; box[1]=sy*0.5f; box[2]=sz*0.5f; // 0x1408007c0
    const float dx=second[0]-first[0]; box[3]=dx;
    const float dy=second[1]-first[1]; box[4]=dy;
    const float dz=second[2]-first[2];
    box[3]=Clear_Sign(dx); box[4]=Clear_Sign(dy); box[5]=Clear_Sign(dz);
    box[3]=box[3]*0.5f; box[4]=box[4]*0.5f; box[5]=box[5]*0.5f;
}
}
REIMPL_REPLACE(0x140160410,leaf::Relink_Inner_1108_1110);
REIMPL_REPLACE(0x140161520,leaf::Set_Inner_410_And_Refresh);
REIMPL_REPLACE(0x1401639e0,leaf::Reset_Flag_194_If_Pending);
REIMPL_REPLACE(0x140163b50,leaf::Init_Vectors_1c4_1d0);
REIMPL_REPLACE(0x140172bd0,leaf::Select_Item_NT);
REIMPL_REPLACE(0x14016f660,leaf::Set_Box_From_Corners_BY);
REIMPL_REPLACE(0x140161040,leaf::Clear_Particle_Transient_Flag);

REIMPL_REPLACE(0x140161030,leaf::Set_Particle_Transient_Flag);
