#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/render/particles.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include <windows.h>
#include <cmath>
namespace {
using U8=std::uint8_t;using U32=std::uint32_t;using U64=std::uint64_t;using I32=std::int32_t;
constexpr std::int32_t kIntegerIndefinite = static_cast<std::int32_t>(0x80000000u);

std::int32_t Truncate_Float_To_Int32(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return kIntegerIndefinite;
}

struct PtrVectorOwner {
    std::uint8_t Pad0[0xd0];
    void** Begin_d0;
    void** End_d8;
};
static_assert(offsetof(PtrVectorOwner, Begin_d0) == 0xd0);
static_assert(offsetof(PtrVectorOwner, End_d8) == 0xd8);

std::uint64_t Element_Count(const PtrVectorOwner* owner) {
    return (owner->Begin_d0?static_cast<std::uint64_t>(owner->End_d8 - owner->Begin_d0):0);
}

struct ParticleContext {U8 Pad00[0xd0]; game_stl::Vector<void*> Particles; U8 PadE8[0x1d4]; float Detail; U8 Pad2c0[0x5c]; U8 Flags;};
static_assert(offsetof(ParticleContext,Particles)==0xd0);static_assert(offsetof(ParticleContext,Detail)==0x2bc);static_assert(offsetof(ParticleContext,Flags)==0x31c);
struct Hierarchy_Type_VM { std::uint8_t pad[0x410]; std::int32_t Id; };
static_assert(offsetof(Hierarchy_Type_VM, Id)==0x410);
struct Hierarchy_Metadata_VM { std::uint8_t pad[0x1107]; std::uint8_t Propagate; Hierarchy_Type_VM* Left; Hierarchy_Type_VM* Right; };
static_assert(offsetof(Hierarchy_Metadata_VM, Propagate)==0x1107);
static_assert(offsetof(Hierarchy_Metadata_VM, Left)==0x1108);
static_assert(offsetof(Hierarchy_Metadata_VM, Right)==0x1110);
struct Hierarchy_VM { std::uint8_t pad[0x100]; void* Owner; std::uint8_t gap[0x10]; Hierarchy_Metadata_VM* Type; std::uint8_t tail[0x1ac]; std::uint8_t Flag; };
static_assert(offsetof(Hierarchy_VM, Owner)==0x100);
static_assert(offsetof(Hierarchy_VM, Type)==0x118);
static_assert(offsetof(Hierarchy_VM, Flag)==0x2cc);
}
namespace leaf {
void Update_Active_Element_Count(void* self_void) {
    auto* self = static_cast<engine::graphics::Particles*>(self_void);
    if (self->Definition->Flags87c[3] == 0) {
        return;
    }

    const float* source = static_cast<const float*>(leaf::Select_Slot_Address_By_Index_Entry(self->Group, 0));
    const float raw = *source;
    const float clamped = raw >= 0.0f ? (raw < 1.0f ? raw : 1.0f) : 0.0f;

    const std::int32_t count = self->Count;
    float product = static_cast<float>(count) * clamped;
    std::int32_t whole = Truncate_Float_To_Int32(product);
    if (whole != kIntegerIndefinite) {
        // ucomiss: equal (or unordered) skips the round-away step.
        if (static_cast<float>(whole) != product) {
            whole += std::signbit(product) ? 0 : 1;
            product = static_cast<float>(whole);
        }
    }
    const std::int32_t target = Truncate_Float_To_Int32(product);
    const auto delta = static_cast<std::int32_t>(static_cast<std::uint32_t>(target) -
                                                 static_cast<std::uint32_t>(self->CountF8));
    if (delta == 0) {
        return;
    }

    engine::graphics::Particle_Record* elements = self->Records;
    std::int32_t changed = 0;
    if (delta > 0) {
        std::int32_t activated = 0;
        for (std::int32_t i = 0; i < count && activated < delta; ++i) {
            engine::graphics::Particle_Record* element = &elements[i];
            if (element->Active == 0) {
                element->Active = 1;
                ++activated;
                if (!(0.0f > element->Time)) {
                    ++changed;
                }
            }
        }
    } else {
        std::int32_t deactivated = 0;
        const std::int32_t limit = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(delta));
        for (std::int32_t i = 0; i < count && deactivated < limit; ++i) {
            engine::graphics::Particle_Record* element = &elements[i];
            if (element->Active != 0) {
                element->Active = 0;
                ++deactivated;
                if (!(0.0f > element->Time)) {
                    --changed;
                }
            }
        }
    }
    self->CountF8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->CountF8) +
                                                     static_cast<std::uint32_t>(changed));
}

REIMPL_REPLACE(0x140163c40,leaf::Update_Active_Element_Count);
void Set_Hierarchy_Flag_VM(void* self, std::uint8_t enabled) {
    auto* node=static_cast<Hierarchy_VM*>(self); node->Flag=enabled;
    if (!enabled) return;
    while (node->Type->Propagate) {
        auto* child=node->Type->Left;
        if (child && node->Owner) {
            void* found=Find_Holder_Index_By_Id(node->Owner,child->Id,nullptr);
            if (found) Set_Hierarchy_Flag_VM(found,1);
        }
        child=node->Type->Right;
        if (!child || !node->Owner) return;
        node=static_cast<Hierarchy_VM*>(Find_Holder_Index_By_Id(node->Owner,child->Id,nullptr));
        if (!node) return;
        node->Flag=1;
    }
}
REIMPL_REPLACE(0x140164010, leaf::Set_Hierarchy_Flag_VM);
void Update_Particle_Detail_YR(void* self,U32 mode) {
 auto* p=static_cast<ParticleContext*>(self);
 // IAT 0x1407fd358 is GetCurrentThreadId.
 if(GetCurrentThreadId()==*engine::threading::Main_Id_Field<U32>()&&*engine::graphics::Render_Pass_Active_Field<U8>())return;
 if(mode>5)return;
 if(mode==0){engine::graphics::Refresh_Particle_Activation(self);return;}
 if(mode!=2)return;
 const float detail=p->Detail;float multiplier=0.5f;U32 limit;
 const auto count=(p->Particles.First?static_cast<U64>(p->Particles.Last-p->Particles.First):0);
 if(detail>0.5f) {
  multiplier=0.7f;
  if(detail>multiplier) {
   if(detail<=1.0f)p->Flags|=7;
   limit=static_cast<U32>(count);
  }else {p->Flags=static_cast<U8>((p->Flags&0xf9)|1);limit=0;}
 }else {p->Flags&=0xf8;limit=0;}
 if(!(detail>0.7f)) {
  float amount;
  if(static_cast<std::int64_t>(count)>=0)amount=static_cast<float>(static_cast<std::int64_t>(count));
  else {amount=static_cast<float>(static_cast<std::int64_t>((count>>1)|(count&1)));amount=amount+amount;}
  amount=amount*multiplier;
  I32 rounded=_mm_cvttss_si32(_mm_set_ss(amount));
  if(rounded!=INT32_MIN && !std::isnan(amount) && static_cast<float>(rounded)!=amount) {
   rounded+=std::signbit(amount)?0:1;amount=static_cast<float>(rounded);
  }
  limit=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(amount)));
 }
 for(U32 i=0;i<(p->Particles.First?static_cast<U64>(p->Particles.Last-p->Particles.First):0);++i) {
  Set_Hierarchy_Flag_VM(p->Particles.First[i],static_cast<U8>(i>=limit));
  Update_Particle_Activity_YI(p->Particles.First[i]);
 }
}
REIMPL_REPLACE(0x140173610,leaf::Update_Particle_Detail_YR);
}
void Call_Each_Entry_Unless_Owner_Thread(void* self) {
    auto* owner = static_cast<PtrVectorOwner*>(self);
    const DWORD thread_id = GetCurrentThreadId();
    if (thread_id == *engine::threading::Main_Id_Field<std::uint32_t>() &&
        *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() != 0) {
        return;
    }
    if (Element_Count(owner) != 0) {
        std::uint32_t index = 0;
        do {
            leaf::Update_Active_Element_Count(owner->Begin_d0[index]);
            index = static_cast<std::uint32_t>(index + 1);
        } while (static_cast<std::uint64_t>(index) < Element_Count(owner));
    }
}
REIMPL_REPLACE(0x1401731a0,Call_Each_Entry_Unless_Owner_Thread);
namespace engine::graphics {
void Refresh_Particle_Activation(void* group){Call_Each_Entry_Unless_Owner_Thread(group);}
}
