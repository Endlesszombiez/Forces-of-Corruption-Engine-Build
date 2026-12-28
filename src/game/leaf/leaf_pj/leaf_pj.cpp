#include "game/players/owner_permission_state.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "leaf_api_pj.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/statics/msvc_stl.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown. Layouts follow the loads/stores in the assigned routines.
struct Pair { std::uint32_t First, Second; };
static_assert(sizeof(Pair)==8 && offsetof(Pair,First)==0 && offsetof(Pair,Second)==4);
struct PairVector { void* Vtable; Pair* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(PairVector,Data)==8 && offsetof(PairVector,Count)==0x10 && offsetof(PairVector,Capacity)==0x14);
struct Record48 { std::uint32_t Words[12]; };
static_assert(sizeof(Record48)==0x30 && offsetof(Record48,Words)==0);
struct DrawText {
    std::uint8_t Primitive[0x40]; void* SecondaryVtable; std::uint32_t State;
    std::uint8_t Padding4c[4]; std::uint8_t TextRecord[0x50];
    float ColorA[4], ColorB[4]; void* Texture;
};
static_assert(offsetof(DrawText,SecondaryVtable)==0x40 && offsetof(DrawText,State)==0x48);
static_assert(offsetof(DrawText,TextRecord)==0x50 && offsetof(DrawText,ColorA)==0xa0 && offsetof(DrawText,ColorB)==0xb0 && offsetof(DrawText,Texture)==0xc0);
struct Mode { std::uint8_t Padding[0x18]; void* Queries; };
static_assert(offsetof(Mode,Queries)==0x18);
void* Queries() { return (*engine::modes::Manager_Field<Mode*,0x38>())->Queries; }
struct TimedOwner { std::uint8_t Padding[0x4c]; std::int32_t Index; std::uint8_t Padding50[0x20]; float Current, Maximum; };
static_assert(offsetof(TimedOwner,Index)==0x4c && offsetof(TimedOwner,Current)==0x70 && offsetof(TimedOwner,Maximum)==0x74);
struct QueryResult { std::uint8_t Padding[0x10]; std::int32_t Count; };
static_assert(offsetof(QueryResult,Count)==0x10);
struct FactionObject { std::uint8_t Padding[0x38]; std::int32_t Id; std::uint8_t Padding3c[0x12c]; std::uint8_t Enabled; };
static_assert(offsetof(FactionObject,Id)==0x38 && offsetof(FactionObject,Enabled)==0x168);
struct OwnerId { std::uint8_t Padding[0x58]; std::int32_t Id; };
static_assert(offsetof(OwnerId,Id)==0x58);
struct OwnerValues { std::uint32_t Padding; std::int32_t First; std::uint32_t Middle; std::int32_t Second; };
static_assert(offsetof(OwnerValues,First)==4 && offsetof(OwnerValues,Second)==0xc);
struct Positioned { std::uint8_t Padding[0x78]; float Position[3]; };
static_assert(offsetof(Positioned,Position)==0x78);
struct HashCopy {
    std::uint64_t Traits; game_stl::List Nodes; game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask, BucketCount;
};
static_assert(offsetof(HashCopy,Traits)==0 && offsetof(HashCopy,Nodes)==8 && offsetof(HashCopy,Buckets)==0x18 && offsetof(HashCopy,Mask)==0x30 && offsetof(HashCopy,BucketCount)==0x38);
void InitializeHash(HashCopy* dst,const HashCopy* src) {
    dst->Traits=src->Traits; dst->Nodes.Head=nullptr; dst->Nodes.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));
    head->Next=head; head->Prev=head; dst->Nodes.Head=head;
    dst->Buckets.First=nullptr; dst->Buckets.Last=nullptr; dst->Buckets.End=nullptr;
    dst->Mask=src->Mask; dst->BucketCount=src->BucketCount;
    leaf::Assign_Qword_Storage_KO(&dst->Buckets,
        (reinterpret_cast<std::uintptr_t>(src->Buckets.Last)-reinterpret_cast<std::uintptr_t>(src->Buckets.First))>>3,
        reinterpret_cast<std::uintptr_t>(dst->Nodes.Head));
}
struct ObjectNode { ObjectNode* Next; ObjectNode* Previous; void* Object; };
struct ObjectList { ObjectNode* Head; std::uint64_t Size; };
static_assert(offsetof(ObjectNode,Next)==0 && offsetof(ObjectNode,Previous)==8 && offsetof(ObjectNode,Object)==0x10 && sizeof(ObjectNode)==0x18);
static_assert(offsetof(ObjectList,Head)==0 && offsetof(ObjectList,Size)==8);
struct GridNode { GridNode* Next; GridNode* Previous; std::uint32_t Packed; };
struct GridOwner { std::uint64_t Traits; GridNode* Head; };
static_assert(offsetof(GridNode,Next)==0 && offsetof(GridNode,Packed)==0x10 && offsetof(GridOwner,Head)==8);
struct TargetOwner { std::uint8_t Padding[0x98]; void* Target; };
struct Context { std::uint8_t Padding[0x58]; void* PlayerInfo; };
struct PlayerInfo { std::uint8_t Padding[0x50]; void* Player; };
static_assert(offsetof(TargetOwner,Target)==0x98 && offsetof(Context,PlayerInfo)==0x58 && offsetof(PlayerInfo,Player)==0x50);
}
namespace leaf {
void* Assign_Pair_Vector_PJ(void* self,const void* source) {
    auto* dst=static_cast<PairVector*>(self); const auto* src=static_cast<const PairVector*>(source);
    if(dst!=src) {
        foundation::free_dynamic_vector_storage(dst);
        dst->Capacity^=(dst->Capacity^src->Capacity)&0x7fffffffu;
        dst->Capacity=((dst->Capacity^src->Capacity)&0x7fffffffu)^src->Capacity;
        const auto capacity=std::bit_cast<std::int32_t>(dst->Capacity<<1)>>1;
        if(capacity) {
            Resize_Pair32_Vector_NQ(dst,capacity,0,1);
            std::int32_t count=src->Count;
            for(std::int32_t i=0;i<count;++i) {
                dst->Data[i].First=src->Data[i].First;
                dst->Data[i].Second=src->Data[i].Second;
                count=src->Count;
            }
            dst->Count=count;
        }
    }
    return self;
}
REIMPL_REPLACE(0x14002c5f0,leaf::Assign_Pair_Vector_PJ);
void Copy_Records48_PJ(void*,const void* first,const void* last,void* output) {
    auto* src=static_cast<const Record48*>(first); auto* end=static_cast<const Record48*>(last);
    auto* dst=static_cast<Record48*>(output);
    // Preserve forward dword ordering, including overlapping ranges.
    while(src!=end) { for(unsigned i=0;i<12;++i) dst->Words[i]=src->Words[i]; ++src; ++dst; }
}
REIMPL_REPLACE(0x14014e490,leaf::Copy_Records48_PJ);
void* Copy_DrawText_PJ(void* self,const void* source) {
    return engine::graphics::Copy_Draw_Text(self,source);
}
REIMPL_REPLACE(0x14025afb0,leaf::Copy_DrawText_PJ);
float Update_Query_Time_PJ(void* self) {
    auto* owner=static_cast<TimedOwner*>(self);
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1) {
        owner->Maximum=-1.0f; return (-0x1p+0f);
    }
    float point[4]={0,0,0,0}; // Original local spans rsp+40 through rsp+50.
    auto* result=static_cast<QueryResult*>(Filter_Objects_KX(Queries(),3,owner->Index,-1,point,0.0f,0x7fffffff,-1));
    if(!result) return owner->Maximum;
    float time=static_cast<float>(result->Count);
    const float one=(1.0f);
    time=time>one?time:one; // MAXSS chooses the memory operand on NaN/equality.
    time*=*engine::config::Game_Constants_Field<float,0x17c>();
    const float current=owner->Current;
    owner->Maximum=time; owner->Current=current<time?current:time;
    return time;
}
REIMPL_REPLACE(0x140288f40,leaf::Update_Query_Time_PJ);
bool Is_Faction_Compatible_PJ(void* self,void* object) {
    if(!players::Owner_Permission_Restrictions() || Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return true;
    if(!object) return false;
    auto* faction=static_cast<FactionObject*>(object);
    if(!faction->Enabled) return true;
    void* value=Find_Ptr_Matching_Value(static_cast<void*>(&engine::resources::Black_Market_Items()),faction->Id);
    if(!value) return true;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<OwnerId*>(self)->Id);
    return !player || reimpl::original<bool(*)(void*,void*)>(0x140282070)(player,value);
}
REIMPL_REPLACE(0x14039b0b0,leaf::Is_Faction_Compatible_PJ);
void* Find_Object_For_Owner_PJ(void*,void* object,std::int32_t owner) {
    if(!object) return nullptr;
    auto* values=static_cast<OwnerValues*>(Get_Cached_Owner_Value_KR(object));
    if(values->First==owner && static_cast<OwnerValues*>(Get_Cached_Owner_Value_KR(object))->Second==owner) return object;
    engine::planets::Scoped_Filter filter(owner);
    auto predicate = reimpl::original<bool(*)(void*)>(0x1403ffda0);
    return Find_Closest_Filtered_Object_NT(Queries(),static_cast<Positioned*>(object)->Position,
        nullptr,3,-1,-1,-1,reinterpret_cast<void*>(predicate),nullptr);
}
REIMPL_REPLACE(0x1403f7e70,leaf::Find_Object_For_Owner_PJ);
void* Copy_Integer_Quad_Hash_PJ(void* self,const void* source) {
    auto* dst=static_cast<HashCopy*>(self); auto* src=static_cast<const HashCopy*>(source);
    InitializeHash(dst,src); Insert_Integer_Quad_Range_NN(dst,src->Nodes.Head->Next,src->Nodes.Head); return self;
}
REIMPL_REPLACE(0x14040cf20,leaf::Copy_Integer_Quad_Hash_PJ);
void* Copy_Signed_Qword_Hash_PJ(void* self,const void* source) {
    auto* dst=static_cast<HashCopy*>(self); auto* src=static_cast<const HashCopy*>(source);
    InitializeHash(dst,src); Insert_Signed_Qword_Range_NG(dst,src->Nodes.Head->Next,src->Nodes.Head); return self;
}
REIMPL_REPLACE(0x1404e17e0,leaf::Copy_Signed_Qword_Hash_PJ);
void* Append_Mask_Record_PJ(void* self,const void* source) {
    void* allocation=game_stl::Game_New(0xd0);
    if(!allocation) return nullptr;
    void* object=Construct_Mask_Record_OB(allocation,source);
    if(!object) return nullptr;
    auto* list=static_cast<ObjectList*>(self); auto* head=list->Head;
    if(list->Size==0xaaaaaaaaaaaaaaaULL) {
        reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0);
    }
    auto* node=static_cast<ObjectNode*>(game_stl::Game_New(0x18));
    node->Object=object; ++list->Size;
    auto* previous=head->Previous;
    node->Next=head; node->Previous=previous; head->Previous=node; previous->Next=node;
    return object;
}
REIMPL_REPLACE(0x140537840,leaf::Append_Mask_Record_PJ);
std::uint32_t Match_Grid_List_PJ(void* self,void* source,void* selector,void* player,std::uint8_t flag,void* excluded) {
    auto* list=static_cast<GridOwner*>(source); std::uint32_t result=0;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        const auto value=node->Packed;
        result|=Match_Grid_Units_NI(self,static_cast<std::int32_t>(value&0xffff),static_cast<std::int32_t>(value>>16),selector,player,flag,excluded);
    }
    return result;
}
REIMPL_REPLACE(0x140654ce0,leaf::Match_Grid_List_PJ);
bool Evaluate_Target_Radius_PJ(void* self,void* context,double* output,std::uint8_t flag) {
    auto* owner=static_cast<TargetOwner*>(self);
    if(!owner->Target) return false;
    void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
    if(!mode) return false;
    auto* info=static_cast<PlayerInfo*>(static_cast<Context*>(context)->PlayerInfo);
    float point[4]; // Original stack local occupies 0x10 bytes (rsp+20..30).
    const float* position=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(owner->Target),point);
    const bool matches=In_Land_Object_Radius_NT(mode,position,info->Player,flag);
    *output=matches?(0x1p+0):0.0;
    return true;
}
REIMPL_REPLACE(0x1406d7210,leaf::Evaluate_Target_Radius_PJ);
}
