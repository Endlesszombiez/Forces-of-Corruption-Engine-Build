#include "game/modes/collision_grid.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/events/ev_a/invade_event.hpp"
#include "game/datapack/dp_c/lure_data_pack.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include <cmath>
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "core/hook.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_id/leaf_api_id.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/io/file_class.hpp"
#include "game/events/event.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <immintrin.h>
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"

namespace {
// Original names unknown except the RTTI classes noted below. Field offsets
// are established by the assigned instructions; no compiled vtables are used.
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; };
static_assert(offsetof(TreeNode,Left)==0 && offsetof(TreeNode,Parent)==8 && offsetof(TreeNode,Right)==0x10);
struct RouteNode { std::uint8_t Prefix[0x28]; void* Route; };
static_assert(offsetof(RouteNode,Route)==0x28);
struct RouteOwner { std::uint8_t Active; std::uint8_t Pad[0x27]; TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(RouteOwner,Active)==0 && offsetof(RouteOwner,Head)==0x28 && offsetof(RouteOwner,Size)==0x30);
struct FileCache { std::uint8_t Pad[8]; std::uint8_t MapPrefix[8]; void* Sentinel; };
static_assert(offsetof(FileCache,MapPrefix)==8 && offsetof(FileCache,Sentinel)==0x10);
struct Position { void* Before; void* Found; };
static_assert(sizeof(Position)==0x10);
struct InsertResult { void* Node; std::uint8_t Inserted; std::uint8_t Pad[7]; };
static_assert(offsetof(InsertResult,Node)==0 && offsetof(InsertResult,Inserted)==8 && sizeof(InsertResult)==16);
struct StringTime { game_stl::String Name; std::uint64_t Time; };
static_assert(offsetof(StringTime,Time)==0x20 && sizeof(StringTime)==0x28);
// TheDebugWindowManagerClass (RTTI 140873ac0).
struct DebugManager { void* Vtable; void* First; void* Last; void* End; std::uint8_t Pad[0x18]; std::uint8_t Flag; };
static_assert(offsetof(DebugManager,First)==8 && offsetof(DebugManager,Last)==0x10 && offsetof(DebugManager,End)==0x18 && offsetof(DebugManager,Flag)==0x38);
// InvadeEventClass (RTTI 140875408), ScheduledEventClass base.
struct Invade { std::uint8_t Base[0x20]; std::int32_t Type; std::uint8_t Pad[0x220]; std::int32_t Value; std::uint32_t Mask; std::uint8_t Flag; };
static_assert(offsetof(Invade,Type)==0x20 && offsetof(Invade,Value)==0x244 && offsetof(Invade,Mask)==0x248 && offsetof(Invade,Flag)==0x24c);
struct Triple { std::uint32_t X,Y,Z; };
static_assert(sizeof(Triple)==12 && offsetof(Triple,Y)==4 && offsetof(Triple,Z)==8);
struct TripleVector { void* Vtable; Triple* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(TripleVector,Data)==8 && offsetof(TripleVector,Count)==0x10 && offsetof(TripleVector,Capacity)==0x14);
struct IntNode { IntNode* Next; IntNode* Prev; std::int32_t Key; std::uint32_t Padding; void* Value; };
static_assert(offsetof(IntNode,Next)==0 && offsetof(IntNode,Prev)==8 && offsetof(IntNode,Key)==0x10 && offsetof(IntNode,Value)==0x18);
struct Bucket { IntNode* First; IntNode* Last; };
static_assert(sizeof(Bucket)==16);
struct Hash { std::uint32_t Prefix; float MaxLoad; IntNode* Head; std::uint64_t Count; Bucket* Buckets; void* BucketLast; void* BucketEnd; std::uint64_t Mask; std::uint64_t BucketCount; };
static_assert(offsetof(Hash,MaxLoad)==4 && offsetof(Hash,Head)==8 && offsetof(Hash,Count)==0x10 && offsetof(Hash,Buckets)==0x18 && offsetof(Hash,Mask)==0x30 && offsetof(Hash,BucketCount)==0x38);
struct PerceptionMaps { std::uint8_t Pad[0x38]; Hash Map; };
static_assert(offsetof(PerceptionMaps,Map)==0x38);
struct KeyValue { std::int32_t Key; std::uint32_t Pad; void* Value; };
static_assert(offsetof(KeyValue,Value)==8 && sizeof(KeyValue)==16);
// GalacticPerceptionSystemClass (RTTI 140879878).
struct Galactic { std::uint8_t Base[0xd0]; void* First; void* Last; void* End; };
static_assert(offsetof(Galactic,First)==0xd0 && offsetof(Galactic,Last)==0xd8 && offsetof(Galactic,End)==0xe0);
struct ActiveFlag { std::uint8_t Active; };
static_assert(offsetof(ActiveFlag,Active)==0);
struct BufferOwner { std::uint8_t Pad[0x18]; void* Buffer; };
static_assert(offsetof(BufferOwner,Buffer)==0x18);
struct NameRefNode { std::uint8_t Prefix[0x18]; std::uint8_t Value[8]; };
static_assert(offsetof(NameRefNode,Value)==0x18);
struct CalculationOwner { std::uint8_t Prefix[0x2c8]; std::uint8_t Calculation[0x28]; };
static_assert(offsetof(CalculationOwner,Calculation)==0x2c8);
struct VectorObject { std::uint8_t Bytes[0x18]; };
struct BufferVectors { VectorObject Base; VectorObject A; VectorObject B; };
static_assert(offsetof(BufferVectors,A)==0x18 && offsetof(BufferVectors,B)==0x30);
struct TreeState { TreeNode* Head; std::uint64_t Count; std::uint64_t Value; std::uint16_t Flags; std::uint8_t Pad[6]; };
static_assert(sizeof(TreeState)==0x20 && offsetof(TreeState,Head)==0 && offsetof(TreeState,Count)==8 && offsetof(TreeState,Value)==0x10 && offsetof(TreeState,Flags)==0x18);
struct TreeArray { TreeState Trees[11]; };
static_assert(sizeof(TreeArray)==0x160);
struct DwordNode { DwordNode* Next; DwordNode* Prev; std::int32_t Value; std::uint32_t Pad; };
static_assert(sizeof(DwordNode)==0x18 && offsetof(DwordNode,Value)==0x10);
struct ListMapNode { std::uint8_t Prefix[0x18]; DwordNode* Head; std::uint64_t Count; };
static_assert(offsetof(ListMapNode,Head)==0x18 && offsetof(ListMapNode,Count)==0x20);
struct EffectOwner { std::uint8_t Prefix[0x48]; Hash Effects; };
static_assert(offsetof(EffectOwner,Effects)==0x48);
struct ObjectId { std::uint8_t Prefix[0x50]; std::int32_t Id; };
static_assert(offsetof(ObjectId,Id)==0x50);
// LureDataPackClass (RTTI 1408a2848); the +0xc qword clears B and C.
struct Lure { void* Vtable; std::uint32_t A; std::uint32_t B; std::uint32_t C; std::uint32_t Pad; void* Object; };
static_assert(offsetof(Lure,A)==8 && offsetof(Lure,B)==0xc && offsetof(Lure,C)==0x10 && offsetof(Lure,Object)==0x18);
struct EvaluatorMap { Hash Map; void* Evaluators; };
static_assert(offsetof(EvaluatorMap,Evaluators)==0x40);
// AIDiagsNode (RTTI 1408a8a68), DebugTreeItem base occupies 0x58.
struct Diags { std::uint8_t Base[0x58]; void* Value; std::uint16_t Flags; };
static_assert(offsetof(Diags,Value)==0x58 && offsetof(Diags,Flags)==0x60);
struct PlayerResult { std::uint8_t Base[0x28]; void* Owner; void* Script; };
static_assert(offsetof(PlayerResult,Owner)==0x28 && offsetof(PlayerResult,Script)==0x30);
struct PairValue { void* Owner; void* Script; void* Value; };
static_assert(sizeof(PairValue)==0x18 && offsetof(PairValue,Value)==0x10);
struct PairNode { std::uint8_t Prefix[0x20]; void* Value; };
static_assert(offsetof(PairNode,Value)==0x20);
struct DetailSetting { std::uint32_t A; std::uint32_t Mode; std::uint64_t Count; std::uint8_t Flag; std::uint8_t Pad[3]; std::uint32_t B; void* Pointer; std::uint32_t C; };
static_assert(offsetof(DetailSetting,A)==0 && offsetof(DetailSetting,Mode)==4 && offsetof(DetailSetting,Count)==8 && offsetof(DetailSetting,Flag)==0x10 && offsetof(DetailSetting,B)==0x14 && offsetof(DetailSetting,Pointer)==0x18 && offsetof(DetailSetting,C)==0x20);

std::uint64_t HashKey(std::uint32_t key) {
    const auto n=(key^0xdeadbeefU)&0x7fffffffU;
    const auto bits=(n%0x1f31dU)*0x41a7U-(n/0x1f31dU)*0xb14U;
    const auto value=static_cast<std::int32_t>(bits);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value<0 ? static_cast<std::int32_t>(bits+0x7fffffffU) : value));
}
IntNode* Find(Hash* map,std::int32_t key,std::uint64_t hash,IntNode*& before) {
    auto& b=map->Buckets[hash&map->Mask]; auto* node=b.Last; before=map->Head;
    if(node==map->Head) return nullptr;
    while(key<node->Key) { if(node==b.First) { before=node; return nullptr; } node=node->Prev; }
    before=node->Next; return node->Key>=key ? node : nullptr;
}
float UnsignedFloat(std::uint64_t value) {
    if(value<0x8000000000000000ULL) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1))); return half+half;
}
std::uint64_t Growth(Hash* map) {
    float value=std::ceil(UnsignedFloat(map->Count+1)/map->MaxLoad);
    constexpr float limit=9223372036854775808.0f; // 0x140800808
    std::uint64_t high=0;
    if(value>=limit) { value-=limit; if(!(value>=limit)) high=0x8000000000000000ULL; }
    const auto converted=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value)))+high;
    const auto minimum=converted>8 ? converted : 8;
    auto count=map->BucketCount;
    if(count<minimum) { if(count<0x200) count*=8; if(count<minimum || map->BucketCount>=0x200) count=minimum; }
    return count;
}
bool InsertAbsent(Hash* map,std::uint32_t key,void* value,bool normalize_null) {
    IntNode* before; auto* found=Find(map,static_cast<std::int32_t>(key),HashKey(key),before);
    if(normalize_null && !found) found=map->Head;
    if(found && found!=map->Head) return false;
    KeyValue record{static_cast<std::int32_t>(key),0,value}; InsertResult result;
    leaf::Insert_Integer_Pointer_QJ(map,&result,&record); return true;
}
ListMapNode* EffectList(void* self,const void* name,InsertResult& result) {
    const auto* text=static_cast<const game_stl::String*>(name);
    const auto key=leaf::crc32_bytes_Entry(text->c_str(),static_cast<std::uint32_t>(text->Size),0);
    auto* answer=static_cast<InsertResult*>(leaf::Insert_Dword_List_QM(&static_cast<EffectOwner*>(self)->Effects,&result,&key));
    return static_cast<ListMapNode*>(answer->Node);
}
}
namespace leaf {
std::uintptr_t Global_Rotation_Key_QQ(void*,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached) {
    return Forward_Rotation_Key_LU(engine::camera::Motion_Field<void,0x0>(),position,x,y,z,polar,object,flag,attached);
}
REIMPL_REPLACE(0x14044ca20,leaf::Global_Rotation_Key_QQ);
void Clear_Trade_Routes_QQ(void* self) {
    auto* owner=static_cast<RouteOwner*>(self); if(owner->Active!=1) return;
    while(owner->Size) {
        auto* node=owner->Head->Left; void* route=reinterpret_cast<RouteNode*>(node)->Route;
        if(route) { Destroy_Trade_Route_Data_QM(route); game_stl::Game_Delete(route,0x80); }
        game_stl::Game_Delete(Extract_Tree_Node_LH(&owner->Head,node),0x30);
    }
    Clear_Name_And_Two_Maps_Entry(self);
}
REIMPL_REPLACE(0x1404724c0,leaf::Clear_Trade_Routes_QQ);
void Cache_File_Timestamp_QQ(void* self,const void* filename) {
    FileClass file(*static_cast<const std::string*>(filename));
    if(file.FileClass::Open(0,false)) {
        auto* cache=static_cast<FileCache*>(self);void* map=cache->MapPrefix;Position position;
        const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map),static_cast<const std::string*>(filename));
        auto* answer=static_cast<Position*>(Find_String_Hash_Position_KO(map,&position,filename,static_cast<std::uint64_t>(hash)));
        void* node=answer->Found?answer->Found:cache->Sentinel;
        if(node!=cache->Sentinel){void* next;Erase_Named_Timestamp_Node_JL(map,&next,node);}
        const auto time=file.FileClass::Get_Date_Time();file.FileClass::Close();
        struct Temporary {StringTime Value;Temporary(){game_stl::Construct_Empty(&Value.Name);}~Temporary(){game_stl::Tidy(&Value.Name);}} temporary;
        Copy_String_Construct(&temporary.Value.Name,filename);temporary.Value.Time=time;
        InsertResult result;Insert_String_Pointer_QJ(map,&result,&temporary.Value);
    }
}
REIMPL_REPLACE(0x140475140,leaf::Cache_File_Timestamp_QQ);
void* Construct_Debug_Manager_QQ(void* self) {
    auto* s=static_cast<DebugManager*>(self); engine::application::Install_Debug_Manager_Table(s);
    s->First=nullptr; s->Last=nullptr; s->End=nullptr; s->Flag=0; return self;
}
REIMPL_REPLACE(0x14047fb40,leaf::Construct_Debug_Manager_QQ);

void* Construct_Invade_Event_QQ(void* self) {
    return new(self) InvadeEventClass();
}
REIMPL_REPLACE(0x14048fce0,leaf::Construct_Invade_Event_QQ);
bool Prepend_Triple_QQ(void* self,const void* value) {
    auto* s=static_cast<TripleVector*>(self); const auto capacity=static_cast<std::int32_t>(s->Capacity<<1)>>1;
    auto count=s->Count;
    if(count>=capacity) { auto extra=capacity/10; if(extra<10) extra=10; Resize_Vector3_Vector_CE_Entry(self,static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(extra)),false,true); count=s->Count; }
    if(count>0) Relocate_Triples_QK(self,1,0,count);
    const auto* triple=static_cast<const Triple*>(value); auto* data=s->Data;
    data->X=triple->X; data->Y=triple->Y; data->Z=triple->Z; s->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Count)+1); return true;
}
REIMPL_REPLACE(0x140499d40,leaf::Prepend_Triple_QQ);
bool Insert_Perception_Value_QQ(void* self,std::uint32_t key,void* value) { return InsertAbsent(&static_cast<PerceptionMaps*>(self)->Map,key,value,true); }
REIMPL_REPLACE(0x1404db4f0,leaf::Insert_Perception_Value_QQ);
bool Insert_Global_Perception_Value_QQ(std::uint32_t key,void* value) { return InsertAbsent(reinterpret_cast<Hash*>(&engine::ai::Global_Perception_Evaluators()),key,value,false); }
REIMPL_REPLACE(0x1404db800,leaf::Insert_Global_Perception_Value_QQ);
void* Construct_Galactic_Perception_QQ(void* self,void* context) {
    AIPerceptionSystem_Construct_QE(self,context); auto* s=static_cast<Galactic*>(self);
    engine::ai::Install_Perception_Table(s,true); s->First=nullptr; s->Last=nullptr; s->End=nullptr; return self;
}
REIMPL_REPLACE(0x1404e1880,leaf::Construct_Galactic_Perception_QQ);
void Release_Buffer_And_Collisions_QQ(void* self,std::uint64_t bytes) {
    auto* s=static_cast<BufferOwner*>(self); if(s->Buffer) { game_stl::Game_Delete(s->Buffer,bytes); s->Buffer=nullptr; }
    Clear_Collision_Arrays_LA(&engine::modes::Collision_Grid());
}
REIMPL_REPLACE(0x1405117f0,leaf::Release_Buffer_And_Collisions_QQ);
void* Name_Reference_Value_QQ(void* self,const void* key) {
    InsertResult result; auto* output=static_cast<InsertResult*>(Insert_Signed_NameRef_NG(self,&result,key)); return static_cast<NameRefNode*>(output->Node)->Value;
}
REIMPL_REPLACE(0x1405176b0,leaf::Name_Reference_Value_QQ);
bool Inverted_Boolean_Calculation_QQ(void* self) {
    return engine::calculation::And_Values(static_cast<CalculationOwner*>(self)->Calculation)==0;
}
REIMPL_REPLACE(0x140527f00,leaf::Inverted_Boolean_Calculation_QQ);
void Destroy_Buffer_Vectors_QQ(void* self) {
    auto* s=static_cast<BufferVectors*>(self); Reset_Owned_Buffer_OS(self);
    reimpl::original<void(*)(void*)>(0x140527fb0)(&s->B); reimpl::original<void(*)(void*)>(0x140528020)(&s->A);
}
REIMPL_REPLACE(0x140528090,leaf::Destroy_Buffer_Vectors_QQ);
void Grow_Dword_Hash_QQ(void* self) { Rehash_Unsigned_Dword_Nodes_QK(self,Growth(static_cast<Hash*>(self))); }
REIMPL_REPLACE(0x1405307a0,leaf::Grow_Dword_Hash_QQ);
void* Insert_Damage_Count_QQ(void* self,void* output,const std::uint32_t* key) {
    auto* map=static_cast<Hash*>(self); auto* result=static_cast<InsertResult*>(output);
    const auto hash=HashKey(*key); IntNode* before; auto* found=Find(map,static_cast<std::int32_t>(*key),hash,before);
    if(found) { result->Node=found; result->Inserted=0; return output; }
    if(map->Count==0xaaaaaaaaaaaaaaaULL) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
    // This specialization's node is only 0x18 bytes: key + zero count.
    auto* node=static_cast<DwordNode*>(game_stl::Game_New(0x18)); node->Value=static_cast<std::int32_t>(*key); node->Pad=0;
    try{if(UnsignedFloat(map->Count+1)/UnsignedFloat(map->BucketCount)>map->MaxLoad) {
        Rehash_Integer_Table_KU(map,Growth(map)); Find(map,node->Value,hash,before);
    }
    }catch(...){game_stl::Game_Delete(node,0x18);throw;}
    auto* previous=before->Prev; ++map->Count;
    node->Next=reinterpret_cast<DwordNode*>(before); node->Prev=reinterpret_cast<DwordNode*>(previous);
    previous->Next=reinterpret_cast<IntNode*>(node); before->Prev=reinterpret_cast<IntNode*>(node);
    auto& bucket=map->Buckets[hash&map->Mask];
    if(bucket.First==map->Head) { bucket.First=reinterpret_cast<IntNode*>(node); bucket.Last=reinterpret_cast<IntNode*>(node); }
    else if(bucket.First==before) bucket.First=reinterpret_cast<IntNode*>(node);
    else if(bucket.Last==previous) bucket.Last=reinterpret_cast<IntNode*>(node);
    result->Node=node; result->Inserted=1; return output;
}
REIMPL_REPLACE(0x140551f30,leaf::Insert_Damage_Count_QQ);
bool Add_Effect_Object_QQ(void* self,const void* name,void* object) {
    if(!object) return false; InsertResult result; auto* list=EffectList(self,name,result);
    const auto id=static_cast<ObjectId*>(object)->Id; auto* head=list->Head;
    if(list->Count==0xaaaaaaaaaaaaaaaULL) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
    auto* node=static_cast<DwordNode*>(game_stl::Game_New(0x18)); node->Value=id; ++list->Count;
    auto* previous=head->Prev; node->Next=head; node->Prev=previous; head->Prev=node; previous->Next=node; return true;
}
REIMPL_REPLACE(0x14055e100,leaf::Add_Effect_Object_QQ);
bool Remove_Effect_Object_QQ(void* self,const void* name,void* object) {
    if(!object) return false; InsertResult result; auto* list=EffectList(self,name,result); const auto id=static_cast<ObjectId*>(object)->Id;
    auto* head=list->Head;
    for(auto* node=head->Next;node!=head;node=node->Next) if(node->Value==id) {
        node->Prev->Next=node->Next; node->Next->Prev=node->Prev; --list->Count; game_stl::Game_Delete(node,0x18); return true;
    }
    return false;
}
REIMPL_REPLACE(0x14055f120,leaf::Remove_Effect_Object_QQ);
void Reset_Lure_Data_Pack_QQ(void* self) {
    auto* s=static_cast<Lure*>(self); datapack::Install_Lure_Data_Table(s); s->B=0; s->C=0; s->A=0; s->Object=nullptr;
}
REIMPL_REPLACE(0x14058c480,leaf::Reset_Lure_Data_Pack_QQ);
std::uint32_t Insert_Evaluator_Alias_QQ(void* self,std::int32_t key,std::int32_t source) {
    if(key==-1 || source==-1) return 0;
    const auto value=engine::ai::Lookup_Perception_Value(static_cast<EvaluatorMap*>(self)->Evaluators,static_cast<std::uint32_t>(source));
    if(!value) return 0; KeyValue record{key,0,reinterpret_cast<void*>(value)}; InsertResult result;
    Insert_Integer_Pointer_QJ(self,&result,&record); return result.Inserted;
}
REIMPL_REPLACE(0x1405b41c0,leaf::Insert_Evaluator_Alias_QQ);
void* Construct_AI_Diags_Node_QQ(void* self) {
    Construct_Debug_Tree_Item(self); auto* s=static_cast<Diags*>(self); s->Value=nullptr;
    reimpl::use_original_vtable(s,0x1408a8a68); s->Flags=0; return self;
}
REIMPL_REPLACE(0x1405f6170,leaf::Construct_AI_Diags_Node_QQ);
void Register_Player_Result_QQ(void* self) {
    // Callback pushed by 140602580; its caller discards RAX.
    auto* s=static_cast<PlayerResult*>(self); if(!s->Owner || !s->Script) return;
    PairValue value{s->Owner,s->Script,self}; InsertResult result;
    Insert_Pair_QJ(&engine::lua::Player_Wrapper_Cache(),&result,&value);
}
REIMPL_REPLACE(0x140600cc0,leaf::Register_Player_Result_QQ);
void* Get_Player_Result_QQ(void* owner,void* script) {
 return engine::lua::Wrap_Player(owner,script);
}
REIMPL_REPLACE(0x1406019f0,leaf::Get_Player_Result_QQ);

} // namespace leaf
