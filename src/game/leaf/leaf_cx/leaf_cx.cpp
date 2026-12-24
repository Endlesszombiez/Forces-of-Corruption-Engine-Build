#include "game/modes/manager.hpp"
#include "leaf_api_cx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
namespace {
struct ObjectSlotsCX {std::uint8_t Gap0[0x2c8];void** Slots;std::int32_t Count;};
struct SlotContextCX {std::uint8_t Gap0[0x28];ObjectSlotsCX* Slots;};
struct GoalOwnerCX {std::uint8_t Gap0[0x28];SlotContextCX* Context;std::uint8_t Gap30[0xf0];std::int32_t* Indices;std::int32_t* End;};
static_assert(offsetof(ObjectSlotsCX,Slots)==0x2c8 && offsetof(ObjectSlotsCX,Count)==0x2d0 && offsetof(GoalOwnerCX,Indices)==0x120 && offsetof(GoalOwnerCX,End)==0x128);
struct Node38CX {std::uint8_t Gap[0x38];void* Target;};
struct Node50CX {std::uint8_t Gap[0x50];Node38CX* Next;};
struct Node28CX {std::uint8_t Gap[0x28];Node50CX* Next;};
struct Node90CX {std::uint8_t Gap[0x90];Node28CX* Next;};
struct NotifyOwnerCX {std::uint8_t Gap0[0x20];Node90CX* Context;std::uint8_t Gap28[0xd8];std::uint8_t Active;std::uint8_t Gap101[0x97];std::int32_t Mode;};
static_assert(offsetof(NotifyOwnerCX,Active)==0x100 && offsetof(NotifyOwnerCX,Mode)==0x198);
struct Record184CX {std::uint8_t Bytes[0xb8];};static_assert(sizeof(Record184CX)==0xb8);
struct PointerRangeCX {void** Begin;void** End;void** Capacity;};
struct GoalSetCX {std::uint8_t Gap0[0xd8];std::uint8_t Tree[0x148];foundation::IdentityMap Enabled;foundation::IdentityMap Blocked;PointerRangeCX Pending;};
static_assert(offsetof(GoalSetCX,Enabled)==0x220 && offsetof(GoalSetCX,Blocked)==0x260 && offsetof(GoalSetCX,Pending)==0x2a0);
struct Value50CX {std::uint8_t Gap[0x50];float Value;};
struct ProbabilityPairCX {float First,Second;};
struct TargetFilterCX {std::uint8_t Gap0[0x2a0];void* Type;std::uint8_t Gap2a8[0x8b];std::uint8_t State333;std::uint8_t Gap334[6];std::uint8_t State33a;std::uint8_t Gap33b[0x65];std::uint8_t Flags;std::uint8_t Gap3a1[6];std::uint8_t Busy;};
static_assert(offsetof(TargetFilterCX,State333)==0x333 && offsetof(TargetFilterCX,State33a)==0x33a && offsetof(TargetFilterCX,Flags)==0x3a0 && offsetof(TargetFilterCX,Busy)==0x3a7);
struct LuaControllerCX {std::uint8_t Gap0[0xd8];void** Begin;void** End;std::uint8_t Gape8[0x1a0];std::uint8_t Closing;};
struct LuaOwnerCX {std::uint8_t Gap0[0x138];std::uint32_t State,Index,Auxiliary;std::uint32_t Padding144;LuaControllerCX* Controller;};
static_assert(offsetof(LuaControllerCX,Closing)==0x288 && offsetof(LuaOwnerCX,Controller)==0x148);
struct LookupOwnerCX {std::uint8_t Gap0[0x18];std::uint8_t Name[0x20];};
struct LookupContextCX {std::uint8_t Gap0[0x140];std::int32_t DefaultID;};
struct LookupSourceCX {std::uint8_t Gap0[0x100];LookupContextCX* Context;};
struct LookupResultCX {void** First;std::uint64_t Count;};
struct IDRecordCX {std::uint8_t Gap[0x10];std::uint32_t ID;};
struct RegistryOwnerCX {std::uint8_t Gap[0x18];void* Registry;};
struct DynamicPointersCX {void* Vtable;void** Data;std::int32_t Count;std::uint32_t CapacityAndFlag;};
struct DynamicOwnerCX {std::uint8_t Gap[0x2a8];DynamicPointersCX Pointers;};
static_assert(offsetof(DynamicOwnerCX,Pointers)==0x2a8 && offsetof(DynamicPointersCX,Data)==8 && offsetof(DynamicPointersCX,Count)==0x10 && offsetof(DynamicPointersCX,CapacityAndFlag)==0x14);
__declspec(noinline) float AddCX(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
// Original name unknown: remove the first matching indexed object that accepts removal.
void Remove_Indexed_Goal_Object_CX(void* self,void* target) {
    if(!target)return;auto* owner=static_cast<GoalOwnerCX*>(self);auto* slots=owner->Context->Slots;auto* begin=owner->Indices;std::uint32_t index=0;
    if((reinterpret_cast<std::intptr_t>(owner->End)-reinterpret_cast<std::intptr_t>(begin))>>2) do {
        const auto id=begin[index];
        if(id>=0 && id<slots->Count && slots->Slots[id]==target && Player_Remove_Object_Slot(owner->Context->Slots,id))return;
        begin=owner->Indices;++index;
    }while(std::uint64_t(index)<std::uint64_t((reinterpret_cast<std::intptr_t>(owner->End)-reinterpret_cast<std::intptr_t>(begin))>>2));
}
REIMPL_REPLACE(0x1406c1dc0,Remove_Indexed_Goal_Object_CX);
void Notify_Active_Goal_CX(void* self) {
    auto* owner=static_cast<NotifyOwnerCX*>(self);if(owner->Mode && owner->Active) {auto* target=owner->Context->Next->Next->Next->Target;auto** table=*static_cast<void***>(target);reinterpret_cast<void(*)(void*,void*,void*)>(table[0xf0/8])(target,self,self);}
}
REIMPL_REPLACE(0x1406c24e0,Notify_Active_Goal_CX);
void* Copy_Goal_Record_Range_CX(void* allocator,const void* first,const void* last,void* output) {
    auto* cursor=static_cast<const Record184CX*>(first);auto* end=static_cast<const Record184CX*>(last);auto* destination=static_cast<Record184CX*>(output);
    for(;cursor!=end;++cursor,++destination)leaf::Move_Record_B8(allocator,destination,const_cast<Record184CX*>(cursor));return destination;
}
REIMPL_REPLACE(0x1406c6160,Copy_Goal_Record_Range_CX);
void Queue_Goal_Pointer_CX(void* self,void* value) {
    auto* owner=static_cast<GoalSetCX*>(self);leaf::Clear_Goal_Reference_Maps_ABR(owner->Tree);auto& range=owner->Pending;auto* end=range.End;
    if(end!=range.Capacity) {*end=value;++range.End;}else leaf::Insert_Qword_SV(&range,end,&value);
}
REIMPL_REPLACE(0x1406c7e80,Queue_Goal_Pointer_CX);
bool Is_Enabled_Unblocked_Goal_CX(void* self,std::uint64_t key) {
    auto* owner=static_cast<GoalSetCX*>(self);if((std::uintptr_t(owner->Pending.End)-std::uintptr_t(owner->Pending.Begin))&~std::uintptr_t(7))return false;
    foundation::IdentityNode* node;foundation::find_identity(&owner->Enabled,&node,&key);
    if(node==owner->Enabled.sentinel || std::bit_cast<std::int32_t>(std::uint32_t(node->value))<=0)return false;
    auto** result=foundation::find_identity(&owner->Blocked,&node,&key);node=*result;
    return node==owner->Blocked.sentinel || std::uint32_t(node->value)==0;
}
REIMPL_REPLACE(0x1406ca110,Is_Enabled_Unblocked_Goal_CX);
bool Add_Goal_Value_CX(void* self,std::uint64_t first,std::uint64_t second,float delta) {
    auto* owner=static_cast<GoalSetCX*>(self);auto* entry=reinterpret_cast<Value50CX*>(leaf::Find_Nested_Identity_Value_KN(owner->Tree,second,first));if(!entry)return false;
    Clamp_Store_Value_50(entry,AddCX(delta,entry->Value));return true;
}
REIMPL_REPLACE(0x1406ca1a0,Add_Goal_Value_CX);
void Decrement_Blocked_Goal_CX(void* self,std::uint64_t key) {
    auto* owner=static_cast<GoalSetCX*>(self);const auto value=(std::uint32_t(key)^0xdeadbeefU)&0x7fffffffU;
    const auto raw=std::int32_t((value%127773U)*16807U)-std::int32_t((value/127773U)*2836U);const auto hash=raw<0?raw+0x7fffffff:raw;
    auto& map=owner->Blocked;auto& bucket=map.buckets[std::uint64_t(std::int64_t(hash))&map.mask];auto* node=bucket.last;
    if(node==map.sentinel)return;while(key<node->key) {if(node==bucket.first)return;node=node->previous;}
    if(key>node->key)return;if(!node)node=map.sentinel;
    if(node!=map.sentinel) {auto* count=reinterpret_cast<std::int32_t*>(&node->value);if(*count>0)--*count;}
}
REIMPL_REPLACE(0x1406cb070,Decrement_Blocked_Goal_CX);
bool Validate_Probability_Pair_CX(const void* self) {
    auto* pair=static_cast<const ProbabilityPairCX*>(self);return !(pair->First<0.0f || pair->First>1.0f || pair->Second<0.0f || pair->Second>1.0f);
}
REIMPL_REPLACE(0x1406cc490,Validate_Probability_Pair_CX);
bool Can_Target_Infection_CX(const void* source,void* target,std::uint64_t mask) {
    if(!source || !target || source==target)return false;auto* object=static_cast<TargetFilterCX*>(target);
    if((object->Flags&0xc2) || object->State33a!=255 || object->State333==255 || !object->Type || object->Busy)return false;
    return Mask_Pair_Filter(target,mask,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x1406cc790,Can_Target_Infection_CX);
void Close_Cable_Lua_Controller_CX(void*,void* self) {
    if(!self)return;auto* owner=static_cast<LuaOwnerCX*>(self);auto* controller=owner->Controller;if(!controller)return;controller->Closing=1;
    const auto count=std::uint32_t((std::intptr_t(controller->End)-std::intptr_t(controller->Begin))>>3)-1U;const auto last=std::bit_cast<std::int32_t>(count);
    if(last>0)leaf::Set_Cable_Particle_Fixed_ACH(controller,last,0);leaf::Set_Cable_Particle_Fixed_ACH(controller,0,0);leaf::al3DCable_Clear_Collision_Bodies_ACL(controller);
    owner->Controller=nullptr;owner->Index=0xffffffffU;owner->State=7;owner->Auxiliary=0xffffffffU;
}
REIMPL_REPLACE(0x1406f2a30,Close_Cable_Lua_Controller_CX);
void* Resolve_Cable_Object_CX(void* self,void* source) {
    auto* context=static_cast<LookupSourceCX*>(source)->Context;if(!context)return nullptr;
    auto* result=static_cast<LookupResultCX*>(Find_Crc_Keyed_Entry(context,*reinterpret_cast<const std::string*>(static_cast<LookupOwnerCX*>(self)->Name)));std::uint32_t id;
    if(result->Count)id=static_cast<IDRecordCX*>(*result->First)->ID;else {if(context->DefaultID<0)return nullptr;id=std::uint32_t(context->DefaultID);}
    auto* registry=*engine::modes::Manager_Field<RegistryOwnerCX*,0x38>();return collision::Find_Object_By_Id(registry->Registry,id);
}
REIMPL_REPLACE(0x1406f2ad0,Resolve_Cable_Object_CX);
void Append_Garrison_Pointer_CX(void* self,void* value) {
    auto& vector=static_cast<DynamicOwnerCX*>(self)->Pointers;const auto capacity=std::bit_cast<std::int32_t>(vector.CapacityAndFlag<<1)>>1;
    if(vector.Count>=capacity) {const auto extra=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(&vector,std::uint32_t(capacity)+std::uint32_t(extra),0,1);}
    vector.Data[vector.Count]=value;vector.Count=std::bit_cast<std::int32_t>(std::uint32_t(vector.Count)+1U);
}
REIMPL_REPLACE(0x1406ffbf0,Append_Garrison_Pointer_CX);
}
