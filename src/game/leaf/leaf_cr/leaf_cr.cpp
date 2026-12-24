#include "game/render/light_database.hpp"
#include "leaf_api_cr.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <bit>
#include <cstring>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace leaf { bool Flags_Mask_Test_Or_Call_810(void*,void*); }
namespace game { std::uint32_t crc32_words(const void*,std::uint32_t,std::uint32_t) noexcept; }
namespace {
struct BoundsCR { float Center[3],Extent[3]; };
struct BoundsOwnerCR { std::uint8_t Pad0[0x8c];BoundsCR Box; };
static_assert(offsetof(BoundsOwnerCR,Box)==0x8c);
struct BoundsSourceCR { std::uint8_t Pad0[0x110];BoundsOwnerCR* BoundsOwner; };
struct BehaviorCR { std::uint8_t Pad0[0x28];BoundsSourceCR* Object; };
static_assert(offsetof(BehaviorCR,Object)==0x28);
static_assert(offsetof(BoundsSourceCR,BoundsOwner)==0x110);
struct PathRecordCR { std::uint8_t Pad0[0x24];std::int32_t Kind;void* Object;std::uint8_t Pad30[0x38]; };
static_assert(sizeof(PathRecordCR)==0x68);
static_assert(offsetof(PathRecordCR,Kind)==0x24);
static_assert(offsetof(PathRecordCR,Object)==0x28);
struct PathOwnerCR { std::uint8_t Pad0[0x10];std::uintptr_t EntriesBegin,EntriesEnd;std::uint8_t Pad20[0xf8-0x20];std::uintptr_t RecordsBegin,RecordsEnd; };
static_assert(offsetof(PathOwnerCR,RecordsBegin)==0xf8);
static_assert(offsetof(PathOwnerCR,RecordsEnd)==0x100);
struct IDObjectCR { std::uint8_t Pad0[0x50];std::uint32_t ID; };
struct PointerListCR { void* VTable;void** Entries;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(PointerListCR,Entries)==8);
static_assert(offsetof(PointerListCR,Count)==0x10);
static_assert(offsetof(PointerListCR,Capacity)==0x14);
struct CommandCR { std::uint8_t Pad0[0x48];std::uint32_t TargetID;std::int32_t Count;std::uint32_t IDs[127];std::uint32_t Value;std::int32_t Command;std::uint32_t Flags; };
static_assert(offsetof(CommandCR,TargetID)==0x48);
static_assert(offsetof(CommandCR,IDs)==0x50);
static_assert(offsetof(CommandCR,Value)==0x24c);
static_assert(offsetof(CommandCR,Command)==0x250);
static_assert(offsetof(CommandCR,Flags)==0x254);
struct ObjectListCR { std::uint8_t Pad0[0x10];void** Entries;std::int32_t Count; };
struct ContainmentTypeCR { std::uint8_t Pad0[0x1a00];float Value; };
static_assert(offsetof(ContainmentTypeCR,Value)==0x1a00);
struct ContainmentObjectCR { void** VTable;std::uint8_t Pad8[0xc0-8];ObjectListCR* Children;std::uint8_t Padc8[0x298-0xc8];ContainmentTypeCR* Type;std::uint8_t Pad2a0[0x336-0x2a0];std::uint8_t Kind; };
static_assert(offsetof(ContainmentObjectCR,Children)==0xc0);
static_assert(offsetof(ContainmentObjectCR,Type)==0x298);
static_assert(offsetof(ContainmentObjectCR,Kind)==0x336);
struct ContainmentBehaviorCR { std::uint8_t Pad0[0x28];ContainmentObjectCR* Object; };
struct ChildListCR { ObjectListCR Children;std::uint8_t Pad20[0x78-0x20];float Value; };
static_assert(offsetof(ChildListCR,Value)==0x78);
struct TrackingOwnerCR { std::uint8_t Pad0[0x2a0];PointerListCR Objects; };
static_assert(offsetof(TrackingOwnerCR,Objects)==0x2a0);
struct PointRecordCR { std::uint32_t Unknown0;float X,Y;std::uint8_t Padc[0xc]; };
static_assert(sizeof(PointRecordCR)==0x18);
struct PointRecordsCR { std::uint8_t Pad0[0x10];PointRecordCR* Records;std::int32_t Count; };
struct HashNodeCR { HashNodeCR* Next;HashNodeCR* Previous;std::uint64_t Key;void* Value; };
struct HashBucketCR { HashNodeCR* First;HashNodeCR* Last; };
struct HashOwnerCR { std::uint8_t Pad0[8];HashNodeCR* Head;std::uint64_t Count;HashBucketCR* Buckets;std::uint8_t Pad20[0x10];std::uint64_t Mask; };
static_assert(offsetof(HashNodeCR,Key)==0x10);
static_assert(offsetof(HashOwnerCR,Head)==8);
static_assert(offsetof(HashOwnerCR,Buckets)==0x18);
static_assert(offsetof(HashOwnerCR,Mask)==0x30);
__declspec(noinline) float Maximum_CR(float left,float right) {
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(left),_mm_set_ss(right)));
}
}
namespace leaf {
// Original name unknown. The fallback is a shared six-float box, cleared on
// every call rather than a separate allocation or a per-owner value.
void* Object_Bounds_Or_Zero_CR(void* object) {
    auto* source=static_cast<BehaviorCR*>(object)->Object->BoundsOwner;
    if (source) return &source->Box;
    auto* box=reimpl::at<BoundsCR>(0x140b2eff0);
    box->Center[0]=0.0f;box->Center[1]=0.0f;box->Center[2]=0.0f;
    box->Extent[1]=0.0f;box->Extent[0]=0.0f;box->Extent[2]=0.0f;
    return box;
}
REIMPL_REPLACE(0x140405320,Object_Bounds_Or_Zero_CR);
// Original name unknown. Native checks the low DWORD of both range counts.
bool Path_State_Is_Idle_CR(void* object) {
    auto* self=static_cast<PathOwnerCR*>(object);
    const auto count=static_cast<std::int64_t>(self->RecordsEnd-self->RecordsBegin)/0x68;
    if (static_cast<std::int32_t>(count)!=0) {
        auto* first=count ? reinterpret_cast<PathRecordCR*>(self->RecordsBegin) : reimpl::at<PathRecordCR>(0x140a28950);
        if (first->Kind==0 || (first->Kind==3 && !first->Object)) return true;
    }
    return static_cast<std::int32_t>(static_cast<std::int64_t>(self->EntriesEnd-self->EntriesBegin)>>3)==0;
}
REIMPL_REPLACE(0x14041ce90,Path_State_Is_Idle_CR);
// Invalid commands leave the old command record intact. Source storage and
// output count are reloaded while copying, retaining alias-visible ordering.
void Capture_Command_Object_IDs_CR(void* object,void* objects,void* target,std::uint32_t value,std::int32_t command,std::uint32_t flags) {
    if (static_cast<std::uint32_t>(command)-1u>=0x4c) return;
    auto* self=static_cast<CommandCR*>(object);
    auto* list=static_cast<PointerListCR*>(objects);
    self->Count=list->Count<127 ? list->Count : 127;
    for (std::int32_t index=0;index<self->Count;++index)
        self->IDs[index]=static_cast<IDObjectCR*>(list->Entries[index])->ID;
    self->TargetID=target ? static_cast<IDObjectCR*>(target)->ID : 0x3fffff;
    self->Flags=flags;self->Value=value;self->Command=command;
}
REIMPL_REPLACE(0x140429da0,Capture_Command_Object_IDs_CR);
bool Any_Contained_Type_Matches_CR(void*,void* container,void* target) {
    if (!container || !target) return false;
    auto* type=static_cast<ContainmentObjectCR*>(target)->Type;
    if (!type) return false;
    auto* children=static_cast<ContainmentObjectCR*>(container)->Children;
    if (!children) return false;
    for (std::int32_t i=0;i<children->Count;++i) {
        void* child=children->Entries[i];
        if (child && static_cast<std::uint8_t>(Flags_Mask_Test_Or_Call_810(type,static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(child))))==1) return true;
    }
    return false;
}
REIMPL_REPLACE(0x140431770,Any_Contained_Type_Matches_CR);
float Maximum_Contained_Type_Value_CR(void* behavior,float stopValue) {
    auto* children=static_cast<ContainmentBehaviorCR*>(behavior)->Object->Children;
    float maximum=0.0f;
    for (std::int32_t i=0;i<children->Count;++i) {
        auto* child=static_cast<ContainmentObjectCR*>(children->Entries[i]);
        float value;
        if (child->Kind==0xff) value=child->Type->Value;
        else {
            using QueryFn=void*(*)(void*,std::int32_t);
            void* nested=reinterpret_cast<QueryFn>(child->VTable[2])(child,4);
            auto* owner=reinterpret_cast<ChildListCR*>(static_cast<ContainmentObjectCR*>(children->Entries[i])->Children);
            value=Maximum_Contained_Type_Value_CR(nested,owner->Value);
            owner->Value=value;
        }
        if (value==stopValue) return stopValue;
        maximum=Maximum_CR(value,maximum);
    }
    return maximum;
}
REIMPL_REPLACE(0x140431b50,Maximum_Contained_Type_Value_CR);
void Set_Unique_Tracked_Object_CR(void* object,void* entry,std::uint8_t enabled) {
    auto* list=&static_cast<TrackingOwnerCR*>(object)->Objects;
    const auto count=list->Count;
    for (std::int32_t i=0;i<count;++i) {
        if (list->Entries[i]==entry) {
            if (!enabled) Erase_Pointer_Vector_BP(list,i);
            return;
        }
    }
    if (enabled!=1) return;
    auto capacity=std::bit_cast<std::int32_t>(list->Capacity<<1)>>1;
    if (list->Count>=capacity) {
        auto growth=capacity/10;
        if (growth<10) growth=10;
        Resize_Pointer_Vector_BV(list,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
    }
    list->Entries[list->Count]=entry;
    list->Count=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(list->Count)+1u);
}
REIMPL_REPLACE(0x14044aae0,Set_Unique_Tracked_Object_CR);
std::int32_t Find_Type_In_Category_CR(std::int32_t type,std::int32_t category) {
    std::uintptr_t address;std::int32_t count;
    if (category==1) {address=0x140875d58;count=5;}
    else if (((static_cast<std::uint32_t>(category)-2u)&0xfffffffdu)==0) {address=0x140875d70;count=4;}
    else if (category==3) {address=0x140875d80;count=4;}
    else return 0;
    for (std::int32_t i=0;i<count;++i) if (reimpl::at<std::int32_t>(address)[i]==type) return i;
    return 0;
}
REIMPL_REPLACE(0x1404acd50,Find_Type_In_Category_CR);
std::int32_t Last_Matching_Vector2_Record_CR(void* object,const float* point) {
    auto* self=static_cast<PointRecordsCR*>(object);
    const auto count=self->Count;
    if (count<=0) return -1;
    auto* records=self->Records;
    const float x=point[0];
    std::int32_t found=-1;
    for (std::int32_t i=0;i<count;++i)
        if (records[i].X==x && records[i].Y==point[1]) found=i;
    return found;
}
REIMPL_REPLACE(0x1404b7ab0,Last_Matching_Vector2_Record_CR);
void** Find_U64_Hash_Node_CR(void* object,void** result,const std::uint8_t* key) {
    auto* self=static_cast<HashOwnerCR*>(object);
    std::uint64_t hash=0xcbf29ce484222325;
    for (std::size_t i=0;i<8;++i) hash=(hash^key[i])*0x100000001b3;
    auto* bucket=&self->Buckets[hash&self->Mask];
    auto* node=bucket->Last;
    if (node!=self->Head) {
        for (;;) {
            std::uint64_t value;std::memcpy(&value,key,8);
            if (node->Key==value) { *result=node ? node : self->Head;return result; }
            if (node==bucket->First) break;
            node=node->Previous;
        }
    }
    *result=self->Head;
    return result;
}
REIMPL_REPLACE(0x140496570,Find_U64_Hash_Node_CR);
void* Find_Named_Registry_Object_CR(const char* name){return engine::graphics::Find_Light_Type(name);}
REIMPL_REPLACE(0x140488e00,Find_Named_Registry_Object_CR);
}
