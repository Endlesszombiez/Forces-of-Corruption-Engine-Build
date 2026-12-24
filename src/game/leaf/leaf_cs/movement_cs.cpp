#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <xmmintrin.h>
float Wrap_Degrees_180(float angle);
namespace {
struct MovementControllerCS {
    std::uint8_t Pad0[0xec];float Speed;
    std::uint8_t Padf0[0x268-0xf0];float Angles[3];
};
struct RecoveryRateCS {std::uint8_t Pad0[0xc];float Rate;};
struct RecoveryEntriesCS {std::uint8_t Pad0[0x10];std::int32_t Count;};
struct MovementObjectCS {
    std::uint8_t Pad0[0x5c];float Recovery;
    std::uint8_t Pad60[0x78-0x60];float Position[3];float Angles[3];
    std::uint8_t Pad90[0xa8-0x90];MovementControllerCS* Controller;
    std::uint8_t Padb0[0x1a0-0xb0];RecoveryRateCS* RecoveryRate;
    std::uint8_t Pad1a8[0x298-0x1a8];void* Type;
    std::uint8_t Pad2a0[0x2d0-0x2a0];RecoveryEntriesCS* Entries;
};
struct MovementBehaviorCS {void** Vtable;std::uint8_t Pad8[0x28-8];MovementObjectCS* Object;};
struct RecoveryTypeCS {std::uint8_t Pad0[0x4d];std::uint8_t Enabled;};
struct RecoveryEntryCS {std::uint8_t Pad0[0x20];RecoveryTypeCS* Type;float Recovery;};
static_assert(offsetof(MovementBehaviorCS,Object)==0x28);
static_assert(offsetof(MovementObjectCS,Recovery)==0x5c);
static_assert(offsetof(MovementObjectCS,Position)==0x78);
static_assert(offsetof(MovementObjectCS,Angles)==0x84);
static_assert(offsetof(MovementObjectCS,Controller)==0xa8);
static_assert(offsetof(MovementObjectCS,RecoveryRate)==0x1a0);
static_assert(offsetof(MovementObjectCS,Type)==0x298);
static_assert(offsetof(MovementObjectCS,Entries)==0x2d0);
static_assert(offsetof(MovementControllerCS,Speed)==0xec);
static_assert(offsetof(MovementControllerCS,Angles)==0x268);
static_assert(offsetof(RecoveryEntryCS,Type)==0x20);
static_assert(offsetof(RecoveryEntryCS,Recovery)==0x28);
static_assert(offsetof(RecoveryTypeCS,Enabled)==0x4d);
static_assert(offsetof(RecoveryRateCS,Rate)==0xc);
static_assert(offsetof(RecoveryEntriesCS,Count)==0x10);
__declspec(noinline) float MinimumCS(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float MaximumCS(float a,float b) {return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddMovementCS(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float SubMovementCS(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float TurnBudgetCS(const float* target,float* oldAngles,float* budget) {
    float difference[3];
    leaf::Subtract_Euler_Once_CE(target,difference,oldAngles);
    const float delta=Wrap_Degrees_180(difference[2]);
    float angle=Wrap_Degrees_180(oldAngles[2]);
    const float available=*budget;
    float remaining=0.0f;
    if (delta>0.0f) {
        if (delta>available) angle=AddMovementCS(angle,available);
        else {remaining=SubMovementCS(available,delta);angle=AddMovementCS(angle,delta);}
    } else {
        const float negative=std::bit_cast<float>(std::bit_cast<std::uint32_t>(delta)^0x80000000u);
        if (negative>available) angle=SubMovementCS(angle,available);
        else {remaining=AddMovementCS(available,delta);angle=AddMovementCS(angle,delta);}
    }
    *budget=remaining;
    return leaf::Wrap_Degrees_To_0_360(angle);
}
}
namespace leaf {
float Object_Recovery_Duration_CS(void* behavior) {
    auto* self=static_cast<MovementBehaviorCS*>(behavior);
    auto* rate=self->Object->RecoveryRate;
    if (!rate) return 1.0e18f;
    bool found=false;
    float total=0.0f;
    std::uint32_t index=0;
    MovementObjectCS* object;
    for (;;) {
        object=self->Object;
        const auto count=object->Entries ? object->Entries->Count : 0;
        if (std::bit_cast<std::int32_t>(index)>=count) break;
        auto* entry=static_cast<RecoveryEntryCS*>(Vector_Element_Or_Null(object,std::bit_cast<std::int32_t>(index)));
        if (entry->Type->Enabled) {found=true;total=AddMovementCS(total,MaximumCS(0.0f,entry->Recovery));}
        ++index;
    }
    if (!found) total=object->Recovery;
    const float extra=Read_Float_FC_Or_Zero(object);
    const float divisor=rate->Rate;
    total=AddMovementCS(total,extra);
    return divisor==0.0f ? 1.0e18f : total/divisor;
}
REIMPL_REPLACE(0x14058ba40,Object_Recovery_Duration_CS);
void Step_Locomotor_Speed_CS(void* behavior,float requested) {
    auto* self=static_cast<MovementBehaviorCS*>(behavior);
    auto* object=self->Object;
    if (!object->Type) return;
    const float maximum=collision::Collision_Type_Speed(object->Type,object);
    auto* controller=self->Object->Controller;
    if (!controller) return;
    const float target=0.0f>requested ? 0.0f : MinimumCS(maximum,requested);
    float current=controller->Speed;
    using RateFn=float(*)(void*);
    if (target>current) {
        const float step=reinterpret_cast<RateFn>(self->Vtable[0x2d8/8])(self);
        const float accelerated=AddMovementCS(step,current);
        current=0.0f>accelerated ? 0.0f : MinimumCS(target,accelerated);
    } else if (current>target) {
        const float step=reinterpret_cast<RateFn>(self->Vtable[0x2e0/8])(self);
        const float decelerated=SubMovementCS(current,step);
        current=target>decelerated ? target : MinimumCS(maximum,decelerated);
    }
    controller->Speed=current;
}
REIMPL_REPLACE(0x14062d520,Step_Locomotor_Speed_CS);
void Turn_Object_Using_Angle_Budget_CS(void* behavior,const float* target,float* budget) {
    auto* self=static_cast<MovementBehaviorCS*>(behavior);
    const auto* object=self->Object;
    float oldAngles[3]={object->Angles[0],object->Angles[1],object->Angles[2]};
    const float angle=TurnBudgetCS(target,oldAngles,budget);
    const float angles[3]={0.0f,0.0f,angle};
    Set_Object_Position_Pair(self->Object,angles);
    using RefreshFn=void(*)(void*,float*);
    reinterpret_cast<RefreshFn>(self->Vtable[0x2f8/8])(self,self->Object->Position);
}
REIMPL_REPLACE(0x14061e730,Turn_Object_Using_Angle_Budget_CS);
void Turn_Controller_Using_Angle_Budget_CS(void* behavior,const float* target,float* budget) {
    auto* self=static_cast<MovementBehaviorCS*>(behavior);
    auto* controller=self->Object->Controller;
    float oldAngles[3]={controller->Angles[0],controller->Angles[1],controller->Angles[2]};
    const float angle=TurnBudgetCS(target,oldAngles,budget);
    controller->Angles[0]=0.0f;controller->Angles[1]=0.0f;controller->Angles[2]=angle;
}
REIMPL_REPLACE(0x14061e840,Turn_Controller_Using_Angle_Budget_CS);
}
