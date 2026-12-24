#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
namespace {
struct GoalCounterOwnerCX {std::uint8_t Gap0[0x260];foundation::IdentityMap Map;};
static_assert(offsetof(GoalCounterOwnerCX,Map)==0x260);
struct CounterPairCX {std::uint64_t Key;std::uint32_t Count;};
struct CounterInsertResultCX {void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];};
struct GoalRecordCX {void* Reference;std::uint64_t Value;std::uint64_t VectorBegin,VectorEnd,VectorCapacity;std::uint32_t ID;std::uint8_t Padding2c[0xc];std::uint8_t Enabled;std::uint8_t Padding39[7];std::uint64_t Additional;std::uint64_t Padding48;};
static_assert(sizeof(GoalRecordCX)==0x50 && offsetof(GoalRecordCX,Enabled)==0x38 && offsetof(GoalRecordCX,Additional)==0x40);
struct GoalRecordRangeCX {GoalRecordCX* Begin;GoalRecordCX* End;GoalRecordCX* Capacity;};
struct HealingAbilityCX {std::uint8_t Gap0[0x17c];float Fraction,Amount;};
struct HardpointTypeCX {std::uint8_t Gap0[0x4d];std::uint8_t RepairMode;};
struct HardpointCX {std::uint8_t Gap0[0x20];HardpointTypeCX* Type;float Health;};
struct HardpointListCX {std::uint8_t Gap0[0x10];std::int32_t Count;};
struct HealingTargetCX {std::uint8_t Gap0[0x5c];float Health;std::uint8_t Gap60[0x238];void* Definition;void* Model;std::uint8_t Gap2a8[0x28];HardpointListCX* Hardpoints;std::uint8_t Gap2d8[0xca];std::uint8_t Flags;};
static_assert(offsetof(HealingAbilityCX,Amount)==0x180 && offsetof(HealingTargetCX,Definition)==0x298 && offsetof(HealingTargetCX,Model)==0x2a0 && offsetof(HealingTargetCX,Hardpoints)==0x2d0 && offsetof(HealingTargetCX,Flags)==0x3a2);
__declspec(noinline) float MulHealCX(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddHealCX(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float MinHealCX(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
void Increment_Blocked_Goal_CX(void* self,std::uint64_t key) {
    auto& map=static_cast<GoalCounterOwnerCX*>(self)->Map;const auto value=(std::uint32_t(key)^0xdeadbeefU)&0x7fffffffU;
    const auto raw=std::int32_t((value%127773U)*16807U)-std::int32_t((value/127773U)*2836U);const auto hash=raw<0?raw+0x7fffffff:raw;
    auto& bucket=map.buckets[std::uint64_t(std::int64_t(hash))&map.mask];auto* node=bucket.last;
    if(node!=map.sentinel) {
        while(key<node->key) {if(node==bucket.first)goto insert;node=node->previous;}
        if(key<=node->key) {if(!node)node=map.sentinel;if(node!=map.sentinel) {auto* count=reinterpret_cast<std::uint32_t*>(&node->value);++*count;return;}}
    }
insert:
    CounterPairCX pair;pair.Key=key;pair.Count=1;CounterInsertResultCX result;
    leaf::Insert_Qword_Dword_Map_KY(&map,&result,&pair);
}
REIMPL_REPLACE(0x1406ca8c0,Increment_Blocked_Goal_CX);
void Resize_Goal_Records_CX(void* self,std::uint64_t size) {
    auto* range=static_cast<GoalRecordRangeCX*>(self);auto* begin=range->Begin;auto* end=range->End;
    const auto count=std::uint64_t((std::intptr_t(end)-std::intptr_t(begin))/0x50);
    if(size<count) {auto* next=begin+size;leaf::Destroy_Lua_Record_Range_MC(next,end);range->End=next;return;}
    if(size==count)return;
    if(std::uint64_t((std::intptr_t(range->Capacity)-std::intptr_t(begin))/0x50)<size) {leaf::Resize_LuaRecord80_Reallocate_SS(self,size);return;}
    for(auto remaining=size-count;remaining;--remaining,++end) {
        end->Reference=nullptr;end->Value=0;end->VectorBegin=0;end->VectorEnd=0;end->VectorCapacity=0;end->ID=0;end->Enabled=1;end->Additional=0;
    }
    leaf::Destroy_Lua_Record_Range_MC(end,end);range->End=end;
}
// Deferred: pure STL vector resize; kept as audited analysis, not registered.
// Heal the weakest eligible hardpoint, otherwise the object. Preserve native
// unordered comparisons and MINSS operand order, including NaN payloads.
void Apply_Force_Healing_CX(void* self,void* object) {
    if(!object)return;auto* ability=static_cast<HealingAbilityCX*>(self);auto* target=static_cast<HealingTargetCX*>(object);
    if(ability->Amount<=0.0f && ability->Fraction<=0.0f)return;
    if(!target->Model || (target->Flags&4))return;HardpointCX* best=nullptr;
    if(target->Hardpoints) {
        const auto count=target->Hardpoints->Count;
        for(std::int32_t index=0;index<count;++index) {
            auto* current=static_cast<HardpointCX*>(leaf::Vector_Element_Or_Null(object,index));if(!current)continue;
            auto* type=current->Type;const auto mode=type->RepairMode;if(!mode)continue;
            if(type && mode==1 && 0.0f>=current->Health)continue;
            if(static_cast<float>(leaf::Clamp_Field_28_By_Value(current))>=1.0f)continue;
            if(best) {const float currentRatio=static_cast<float>(leaf::Clamp_Field_28_By_Value(current));const float bestRatio=static_cast<float>(leaf::Clamp_Field_28_By_Value(best));if(!(bestRatio>currentRatio))continue;}
            best=current;
        }
    }
    if(best) {
        const float maximum=static_cast<float>(leaf::Get_Modified_Mode_Value_RI(best));
        const float value=AddHealCX(AddHealCX(MulHealCX(maximum,ability->Fraction),ability->Amount),best->Health);
        const float clamped=0.0f>value?0.0f:MinHealCX(maximum,value);
        leaf::Set_Clamped_Scalar_0_To_Limit(best,clamped);
    }else {
        const float maximum=static_cast<float>(leaf::Get_Modified_Speed_RJ(target->Definition,object));
        const float value=AddHealCX(AddHealCX(MulHealCX(maximum,ability->Fraction),ability->Amount),target->Health);
        leaf::Set_Object_Health_Clamped(object,value);
    }
    leaf::Update_Damage_Animation_YE(object);
}
REIMPL_REPLACE(0x1406fb940,Apply_Force_Healing_CX);
}
