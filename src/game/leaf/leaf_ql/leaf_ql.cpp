#include <stdexcept>
#include "game/modes/collision_grid.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Recovery group ql. Original names unknown; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
using game_stl::String;
template<class T> using Vector=game_stl::Vector<T>;
// Rotation key, copied as twenty dwords followed by three individual bytes.
struct Key84 { std::uint32_t Words[20]; std::uint8_t Flags[3]; std::uint8_t Padding; };
FIELD(Key84,Words,0); FIELD(Key84,Flags,0x50); static_assert(sizeof(Key84)==0x54);
void Copy_Key(Key84* to,const Key84* from) { for(int i=0;i<20;++i) to->Words[i]=from->Words[i]; for(int i=0;i<3;++i) to->Flags[i]=from->Flags[i]; }
struct RegisteredName { void* Text; std::uint64_t Tag; };
FIELD(RegisteredName,Text,0); FIELD(RegisteredName,Tag,8); static_assert(sizeof(RegisteredName)==0x10);
struct NameInt { RegisteredName Name; std::uint32_t Value; std::uint32_t Padding; };
FIELD(NameInt,Name,0); FIELD(NameInt,Value,0x10); static_assert(sizeof(NameInt)==0x18);
struct NameString { RegisteredName Name; String Text; };
FIELD(NameString,Name,0); FIELD(NameString,Text,0x10); static_assert(sizeof(NameString)==0x30);
struct Links { Links* Next; Links* Prev; };
FIELD(Links,Next,0); FIELD(Links,Prev,8); static_assert(sizeof(Links)==0x10);
struct Bucket { Links* First; Links* Last; };
FIELD(Bucket,First,0); FIELD(Bucket,Last,8);
struct Hash { std::uint32_t Unknown; float Load; Links* Head; std::uint64_t Size; Bucket* Buckets; void* Last; void* End; std::uint64_t Mask; std::uint64_t Count; };
FIELD(Hash,Load,4); FIELD(Hash,Head,8); FIELD(Hash,Size,0x10); FIELD(Hash,Buckets,0x18); FIELD(Hash,Mask,0x30); FIELD(Hash,Count,0x38); static_assert(sizeof(Hash)==0x40);
struct IntNode { Links Link; std::int32_t Key; std::uint32_t Value; };
FIELD(IntNode,Link,0); FIELD(IntNode,Key,0x10); FIELD(IntNode,Value,0x14); static_assert(sizeof(IntNode)==0x18);
struct PointerNode { Links Link; std::int32_t Key; std::uint32_t Padding; void* Value; };
FIELD(PointerNode,Link,0); FIELD(PointerNode,Key,0x10); FIELD(PointerNode,Value,0x18); static_assert(sizeof(PointerNode)==0x20);
struct VectorNode { Links Link; std::int32_t Key; std::uint32_t Padding; Vector<std::int32_t> Values; };
FIELD(VectorNode,Link,0); FIELD(VectorNode,Key,0x10); FIELD(VectorNode,Values,0x18);
struct InsertResult { Links* Node; std::uint8_t Inserted; };
FIELD(InsertResult,Node,0); FIELD(InsertResult,Inserted,8);
std::uint64_t Hash_Key(std::uint32_t key) { const auto mixed=(key^0xdeadbeefU)&0x7fffffffU; const auto value=static_cast<std::int32_t>((mixed%127773U)*16807U-(mixed/127773U)*2836U); return static_cast<std::uint64_t>(static_cast<std::int64_t>(value<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+0x7fffffffU):value)); }
float Count_Float(std::uint64_t n) { if(!(n>>63)) return static_cast<float>(static_cast<std::int64_t>(n)); const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half; }
struct Position { Links* Before; Links* Found; };
Position Locate(Hash* h,std::uint64_t hash,std::int32_t key) {
    const auto b=h->Buckets[hash&h->Mask]; auto* n=b.Last;
    if(n==h->Head) return {h->Head,nullptr};
    while(key<reinterpret_cast<IntNode*>(n)->Key) { if(n==b.First) return {n,nullptr}; n=n->Prev; }
    return {n->Next,reinterpret_cast<IntNode*>(n)->Key>=key ? n:nullptr};
}
template<class Node> void* Insert_Integer(void* self,void* output,const std::uint32_t* key) {
    auto* h=static_cast<Hash*>(self); auto* result=static_cast<InsertResult*>(output); const auto hash=Hash_Key(*key);
    Position p=Locate(h,hash,static_cast<std::int32_t>(*key));
    if(p.Found) { result->Node=p.Found; result->Inserted=0; return output; }
    constexpr std::uint64_t limit=sizeof(Node)==0x18 ? 0xaaaaaaaaaaaaaaaULL:0x7ffffffffffffffULL;
    if(h->Size==limit) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
    auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node))); n->Key=static_cast<std::int32_t>(*key); n->Value={};
    if(Count_Float(h->Size+1)/Count_Float(h->Count)>h->Load) { leaf::Grow_Integer_Table_NB(h); p=Locate(h,hash,n->Key); }
    Links* previous=p.Before->Prev; ++h->Size; n->Link.Next=p.Before; n->Link.Prev=previous; previous->Next=&n->Link; p.Before->Prev=&n->Link;
    auto& b=h->Buckets[hash&h->Mask];
    if(b.First==h->Head) { b.First=&n->Link; b.Last=&n->Link; }
    else if(b.First==p.Before) b.First=&n->Link;
    else if(b.Last==previous) b.Last=&n->Link;
    result->Node=&n->Link; result->Inserted=1; return output;
}
// Fields used by the six visibility/production predicates.
struct Production { std::uint8_t Pad0[0x124]; std::int32_t GroundRelation; std::uint8_t Pad128[8]; std::int32_t GroundLevel; std::uint8_t Pad134[8]; std::int32_t SpaceRelation; std::uint8_t Pad140[8]; std::int32_t SpaceLevel; std::uint8_t Pad14c[0x2f4-0x14c]; std::int32_t Special; };
FIELD(Production,GroundRelation,0x124); FIELD(Production,GroundLevel,0x130); FIELD(Production,SpaceRelation,0x13c); FIELD(Production,SpaceLevel,0x148); FIELD(Production,Special,0x2f4);
struct Type { std::uint8_t Pad0[0xbb]; std::uint8_t Space; std::uint8_t Ground; std::uint8_t Padbd[0x10b-0xbd]; std::uint8_t Special; std::uint8_t Pad10c[0x20ac-0x10c]; std::int32_t RequiredLevel; };
FIELD(Type,Space,0xbb); FIELD(Type,Ground,0xbc); FIELD(Type,Special,0x10b); FIELD(Type,RequiredLevel,0x20ac);
struct Unit { std::uint8_t Pad0[0xb8]; Production* ProductionData; std::uint8_t Padc0[0x298-0xc0]; Type* ObjectType; };
FIELD(Unit,ProductionData,0xb8); FIELD(Unit,ObjectType,0x298);
struct Player { std::uint8_t Pad0[0x68]; Type* Faction; };
FIELD(Player,Faction,0x68);
Player* Find_Player(std::int32_t id) { return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)); }
bool Special_Passes(Unit* u,std::int32_t id) { if(!u || !u->ProductionData || u->ProductionData->Special==-1) return false; auto* p=Find_Player(id); return p && p->Faction && p->Faction->Special==1; }
bool Requirement_Passes(Unit* u,std::int32_t id,bool space) {
    if(!(space ? u->ObjectType->Space:u->ObjectType->Ground)) return true;
    auto* p=Find_Player(id); if(!p || !u->ProductionData) return false;
    const auto relation=space ? u->ProductionData->SpaceRelation:u->ProductionData->GroundRelation;
    return relation==-1 || leaf::Flag_Table_Is_Clear(p,relation);
}
bool Production_Passes(Unit* u,std::int32_t id,std::uint32_t flags,bool space) {
    if(!Requirement_Passes(u,id,space)) return false;
    if(flags&(space ? 2U:4U)) return true;
    auto* p=Find_Player(id); if(!p) return false; auto* prod=u->ProductionData; if(!prod) return false;
    const auto relation=space ? prod->SpaceRelation:prod->GroundRelation;
    if(relation!=-1 && leaf::Flag_Table_Is_Clear(p,relation)) return true;
    return p->Faction && p->Faction->RequiredLevel<=(space ? prod->SpaceLevel:prod->GroundLevel);
}
// Child countdown state, +38 child pointer array / +40 signed count.
struct Child { std::uint8_t Pad0[0x78]; float Position[3]; std::uint8_t Pad84[0xa8-0x84]; void* Movement; };
FIELD(Child,Position,0x78); FIELD(Child,Movement,0xa8);
struct Countdown { std::uint8_t Enabled,Immediate; std::uint8_t Pad2[2]; std::int32_t Fixed,Base; std::uint8_t Padc[0x28-0xc]; std::uint8_t UseChildren; std::uint8_t Pad29[0x38-0x29]; Child** Children; std::int32_t Count; };
FIELD(Countdown,Enabled,0); FIELD(Countdown,Immediate,1); FIELD(Countdown,Fixed,4); FIELD(Countdown,Base,8); FIELD(Countdown,UseChildren,0x28); FIELD(Countdown,Children,0x38); FIELD(Countdown,Count,0x40);
// Modifier hash owner and returned node's modifier tree, from 140496d80.
struct ModifierOwner { std::uint8_t Pad0[0x30]; std::int32_t PlayerId; std::uint8_t Pad34[0x78-0x34]; Hash Modifiers; };
FIELD(ModifierOwner,PlayerId,0x30); FIELD(ModifierOwner,Modifiers,0x78);
struct ModifierNode { Links Link; void* Key; std::uint8_t Tree[0x20]; };
FIELD(ModifierNode,Key,0x10); FIELD(ModifierNode,Tree,0x18);
struct Composite { std::uint64_t Key; String Name; std::uint8_t Value; };
FIELD(Composite,Key,0); FIELD(Composite,Name,8); FIELD(Composite,Value,0x28);
struct CompositeNode { Links Link; Composite Pair; };
FIELD(CompositeNode,Pair,0x10);
struct CompositeOwner { std::uint8_t Pad0[0x78]; Hash Values; };
FIELD(CompositeOwner,Values,0x78);
// Four pointer vectors, destroyed in reverse member order.
struct CollisionArrays { Vector<void*> Arrays[4]; };
FIELD(CollisionArrays,Arrays,0); static_assert(sizeof(CollisionArrays)==0x60);
struct ValueNode { Links Link; void* Value; };
FIELD(ValueNode,Link,0); FIELD(ValueNode,Value,0x10); static_assert(sizeof(ValueNode)==0x18);
struct ValueList { ValueNode* Head; std::uint64_t Size; };
FIELD(ValueList,Head,0); FIELD(ValueList,Size,8);
// Path records: +18 is a vector of 0x34-byte points, record stride 0x70.
struct PathPoint { float Position[3]; std::uint8_t Rest[0x34-12]; };
FIELD(PathPoint,Position,0); static_assert(sizeof(PathPoint)==0x34);
struct Path { std::uint8_t Pad0[0x18]; Vector<PathPoint> Points; std::uint8_t Pad30[0x40]; };
FIELD(Path,Points,0x18); static_assert(sizeof(Path)==0x70);
struct PathOwner { std::uint8_t Pad0[0x138]; Vector<Path> Paths; };
FIELD(PathOwner,Paths,0x138);
// Chunk writer's nested unordered-map lists. Each outer element occupies 0x40.
struct SerializedValue { Links Link; std::uint32_t Key; std::uint32_t Padding; std::uint64_t Value; };
FIELD(SerializedValue,Link,0); FIELD(SerializedValue,Key,0x10); FIELD(SerializedValue,Value,0x18);
struct SerializedName { Links Link; String Name; Hash Values; };
FIELD(SerializedName,Link,0); FIELD(SerializedName,Name,0x10); FIELD(SerializedName,Values,0x30);
// Grid rectangle records and scratch arena used by the neighbour scan.
struct Rectangle { std::uint32_t X,Y,Width,Height; std::uint8_t Rest[12]; };
FIELD(Rectangle,X,0); FIELD(Rectangle,Y,4); FIELD(Rectangle,Width,8); FIELD(Rectangle,Height,12); static_assert(sizeof(Rectangle)==0x1c);
struct Grid { std::uint8_t Pad0[0x68]; std::uint32_t Width,Height; };
FIELD(Grid,Width,0x68); FIELD(Grid,Height,0x6c);
struct Regions { std::uint8_t Pad0[0x10]; Rectangle* Rectangles; std::uint32_t Count; std::uint32_t Padding; std::int32_t** Neighbours; };
FIELD(Regions,Rectangles,0x10); FIELD(Regions,Count,0x18); FIELD(Regions,Neighbours,0x20);
struct Arena { std::int32_t* Data; std::uint32_t Capacity,Used; std::uint8_t Busy; };
FIELD(Arena,Data,0); FIELD(Arena,Capacity,8); FIELD(Arena,Used,12); FIELD(Arena,Busy,16);
// Hash-map owner used when removing a region and its reverse references.
struct IdObject { std::uint8_t Pad0[0x50]; std::int32_t Id; };
FIELD(IdObject,Id,0x50);
struct Region { std::uint8_t Pad0[0x38]; std::uint32_t Id; std::uint32_t Padding; Vector<IdObject*> Objects; };
FIELD(Region,Id,0x38); FIELD(Region,Objects,0x40);
struct RegionOwner { std::uint8_t Pad0[0x38]; Hash Regions; Hash Objects; };
FIELD(RegionOwner,Regions,0x38); FIELD(RegionOwner,Objects,0x78);
// MT19937 state has two 624-dword buffers, index at +0 and temper mask +1384.
struct RandomState { std::uint32_t Index; std::uint32_t State[1248]; std::uint32_t Mask; };
FIELD(RandomState,Index,0); FIELD(RandomState,State,4); FIELD(RandomState,Mask,0x1384);
struct RandomAdaptor { RandomState* Engine; std::uint64_t Bits,Maximum; };
FIELD(RandomAdaptor,Engine,0); FIELD(RandomAdaptor,Bits,8); FIELD(RandomAdaptor,Maximum,0x10);
struct ShuffleRecord { std::uint64_t Values[4]; };
FIELD(ShuffleRecord,Values,0); static_assert(sizeof(ShuffleRecord)==0x20);
std::uint64_t Next_Random(RandomState* s) {
    auto twist=[](std::uint32_t a,std::uint32_t b,std::uint32_t c) { const auto v=((a^b)&0x7fffffffU)^a; return (0U-(v&1U))&0x9908b0dfU ^ c ^ (v>>1); };
    if(s->Index==624) { for(unsigned i=0;i<624;++i) s->State[i+624]=twist(s->State[i],s->State[i+1],s->State[i+397]); }
    else if(s->Index>=1248) {
        for(unsigned i=0;i<227;++i) s->State[i]=twist(s->State[i+624],s->State[i+625],s->State[i+1021]);
        for(unsigned i=227;i<623;++i) s->State[i]=twist(s->State[i+624],s->State[i+625],s->State[i-227]);
        s->State[623]=twist(s->State[1247],s->State[0],s->State[396]); s->Index=0;
    }
    auto v=s->State[s->Index++]; v^=s->Mask&(v>>11); v^=(v&0xff3a58adU)<<7; v^=(v&0xffffdf8cU)<<15; return v^(v>>18);
}
// Rotation-track fields touched by 1404abdf0; complete 0x54-byte stack key.
struct RotationTrack { std::uint8_t Pad0[0x18]; DynamicVectorClass<Key84> Keys; std::uint8_t Pad30[0xa8-0x30]; float Position[3]; std::uint8_t Padb4[0x154-0xb4]; std::uint32_t Time; std::uint8_t Pad158[8]; void* Pending; };
FIELD(RotationTrack,Keys,0x18); FIELD(RotationTrack,Position,0xa8); FIELD(RotationTrack,Time,0x154); FIELD(RotationTrack,Pending,0x160);
struct RotationIdentity { std::uint8_t Pad0[0x50]; std::uint32_t Id; };
FIELD(RotationIdentity,Id,0x50);
#undef FIELD
}

namespace leaf {
std::int32_t Child_Path_Countdown_QL(void* self,std::int32_t offset) {
    auto* s=static_cast<Countdown*>(self); if(!s->Enabled) return -1; if(s->Immediate && !s->UseChildren) return offset; if(!s->UseChildren) return s->Fixed;
    float maximum=0.0f;
    for(std::int32_t i=0;i<s->Count;++i) {
        auto* child=s->Children[i]; if(!child->Movement) continue; void* ticket=collision::Collision_Last_Ticket(child->Movement); if(!ticket) continue;
        float position[3]={child->Position[0],child->Position[1],child->Position[2]};
        const float remaining=Remaining_Path_Projection_OL(ticket,position); void* type=GameObject_Get_Effective_Type_OV(child); const float speed=collision::Collision_Type_Speed(type,child);
        if(speed>0.0f) { const float ratio=remaining/speed; maximum=ratio>maximum ? ratio:maximum; }
    }
    const auto ticks=_mm_cvttss_si32(_mm_set_ss(maximum)); return static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Base)+static_cast<std::uint32_t>(ticks)+static_cast<std::uint32_t>(offset));
}
REIMPL_REPLACE(0x1404950f0,leaf::Child_Path_Countdown_QL);
float Modified_Object_Cost_QL(void* self,void* object) {
    if(!object) return (0x1.bc16d6p+59f); auto* s=static_cast<ModifierOwner*>(self);
    const float base=static_cast<float>(Int32_9F8_Or_9FC_Entry(object)); void* node=nullptr; void* key=object;
    Find_U64_Hash_Node_CR(&s->Modifiers,&node,reinterpret_cast<const std::uint8_t*>(&key));
    if(node==s->Modifiers.Head) return base; auto* n=static_cast<ModifierNode*>(node);
    Remove_Expired_Key_Records_KS(n->Tree);
    if(reimpl::original<bool(*)(void*)>(0x140282450)(n->Tree)) { void* next; reimpl::original<void**(*)(void*,void**,void*)>(0x140496460)(&s->Modifiers,&next,node); return base; }
    void* combine=engine::modifiers::Float_Plus_Table(); void* compare=engine::modifiers::Float_Greater_Table();
    const float reduction=Reduce_Float_Modifiers_OV(n->Tree,&combine,&compare); const float residual=(1.0f)-reduction; float factor=(1.0f);
    if(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),*engine::modes::Manager_Field<void*,0x38>())) {
        bool special=false; if(void* current=Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>())) special=Target_Field_2f4_Not_Minus_One(current);
        Player* p=Find_Player(s->PlayerId); if(p && p->Faction) factor=reimpl::original<float(*)(const std::uint8_t*,std::int32_t)>(0x14033e470)(reinterpret_cast<const std::uint8_t*>(p->Faction),static_cast<std::int32_t>(special));
    }
    return (residual*base)*factor;
}
REIMPL_REPLACE(0x140496d80,leaf::Modified_Object_Cost_QL);
bool Append_State_Key_QL(void* self,const void* value) {
    auto* v=static_cast<DynamicVectorClass<Key84>*>(self); if(v->ActiveCount>=v->VectorMax) { const int cap=v->VectorMax; Resize_State_Vector_NX(v,cap+(cap/10<10?10:cap/10),0,1); }
    auto* target=&v->Vector[v->ActiveCount++]; Copy_Key(target,static_cast<const Key84*>(value)); return true;
}
REIMPL_REPLACE(0x140499ac0,leaf::Append_State_Key_QL);
bool Insert_State_Key_QL(void* self,const void* value,std::int32_t index) {
    auto* v=static_cast<DynamicVectorClass<Key84>*>(self); if(v->ActiveCount>=v->VectorMax) { const int cap=v->VectorMax; Resize_State_Vector_NX(v,cap+(cap/10<10?10:cap/10),0,1); }
    if(index<v->ActiveCount) Move_Record84_Range_PZ(v,index+1,index,v->ActiveCount-index);
    Copy_Key(&v->Vector[index],static_cast<const Key84*>(value)); ++v->ActiveCount; return true;
}
REIMPL_REPLACE(0x1404a78d0,leaf::Insert_State_Key_QL);
void* Insert_Integer_Value_QL(void* self,void* out,const std::uint32_t* key) { return Insert_Integer<IntNode>(self,out,key); }
REIMPL_REPLACE(0x1404d1510,leaf::Insert_Integer_Value_QL);
void* Insert_Integer_Pointer_QL(void* self,void* out,const std::uint32_t* key) { return Insert_Integer<PointerNode>(self,out,key); }
REIMPL_REPLACE(0x1404e11c0,leaf::Insert_Integer_Pointer_QL);
void Set_Composite_Flag_QL(void* self,const void* name,std::uint64_t key,std::uint8_t flag) {
    Composite value; value.Key=key; game_stl::Construct_Empty(&value.Name);
    struct Tidy {game_stl::String* Text;~Tidy(){game_stl::Tidy(Text);}} tidy{&value.Name};
    Copy_String_Construct(&value.Name,name); InsertResult result;
    auto* owner=static_cast<CompositeOwner*>(self); auto* out=static_cast<InsertResult*>(Insert_Composite_Move_QC(&owner->Values,&result,&value));
    reinterpret_cast<CompositeNode*>(out->Node)->Pair.Value=flag;
}
REIMPL_REPLACE(0x1404e0190,leaf::Set_Composite_Flag_QL);
bool Can_Produce_Space_Fallback_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self);
    if(Special_Passes(u,id)) return true; if(!Requirement_Passes(u,id,true)) return false;
    return (flags&0x10)!=0 || Object_Is_Visible_Or_Special_OR(self,id)==true;
}
REIMPL_REPLACE(0x14050b4c0,leaf::Can_Produce_Space_Fallback_QL);
bool Can_Produce_Ground_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self); if(Special_Passes(u,id)) return true; return Production_Passes(u,id,flags,false);
}
REIMPL_REPLACE(0x14050b840,leaf::Can_Produce_Ground_QL);
bool Has_Ground_Visibility_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self); if(Special_Passes(u,id)) return true; return Requirement_Passes(u,id,false) && (flags&0x100)!=0;
}
REIMPL_REPLACE(0x14050b970,leaf::Has_Ground_Visibility_QL);
bool Has_Ground_Visibility_Or_Bit7_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self); if(Special_Passes(u,id)) return true; return Requirement_Passes(u,id,false) && (flags&0x180)!=0;
}
REIMPL_REPLACE(0x14050ba40,leaf::Has_Ground_Visibility_Or_Bit7_QL);
bool Has_Combined_Production_Visibility_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self); if(Special_Passes(u,id)) return true;
    if(!Requirement_Passes(u,id,true)) return false; if(!Requirement_Passes(u,id,false)) return false; return (flags&0x200)!=0;
}
REIMPL_REPLACE(0x14050c300,leaf::Has_Combined_Production_Visibility_QL);
bool Can_Produce_Space_QL(void* self,std::int32_t id) {
    const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&id)); auto* u=static_cast<Unit*>(self); if(Special_Passes(u,id)) return true; return Production_Passes(u,id,flags,true);
}
REIMPL_REPLACE(0x14050c420,leaf::Can_Produce_Space_QL);
void Destroy_Collision_Arrays_QL(void* self) {
    Clear_Collision_Arrays_LA(self); auto* s=static_cast<CollisionArrays*>(self);
    for(int i=3;i>=0;--i) if(s->Arrays[i].First) game_stl::Free_Storage(&s->Arrays[i]);
}
REIMPL_REPLACE(0x14050cbd0,leaf::Destroy_Collision_Arrays_QL);
void* Copy_Name_Int_Range_QL(void*,void* first,void* last,void* destination) {
    auto* p=static_cast<NameInt*>(first); auto* end=static_cast<NameInt*>(last); auto* out=static_cast<NameInt*>(destination);
    while(p!=end) { Copy_Registered_String_QE(&out->Name,&p->Name); out->Value=p->Value; ++p; ++out; } return out;
}
REIMPL_REPLACE(0x14051f160,leaf::Copy_Name_Int_Range_QL);
void* Copy_Name_Int_Range_Alternate_QL(void*,void* first,void* last,void* destination) {
    auto* p=static_cast<NameInt*>(first); auto* end=static_cast<NameInt*>(last); auto* out=static_cast<NameInt*>(destination);
    while(p!=end) { Copy_Registered_String_QE(&out->Name,&p->Name); out->Value=p->Value; ++p; ++out; } return out;
}
REIMPL_REPLACE(0x14051f1e0,leaf::Copy_Name_Int_Range_Alternate_QL);
void* Move_Name_String_Range_QL(void*,void* first,void* last,void* destination) {
    auto* p=static_cast<NameString*>(first); auto* end=static_cast<NameString*>(last); auto* out=static_cast<NameString*>(destination);
    while(p!=end) {
        Copy_Registered_String_QE(&out->Name,&p->Name); out->Text.Pointer=nullptr; out->Text.Size=0; out->Text.Capacity=0;
        // Preserve the two separate 16-byte reads/writes, including overlapping ranges.
        const __m128i low=_mm_loadu_si128(reinterpret_cast<const __m128i*>(&p->Text)); _mm_storeu_si128(reinterpret_cast<__m128i*>(&out->Text),low);
        const __m128i high=_mm_loadu_si128(reinterpret_cast<const __m128i*>(&p->Text.Size)); _mm_storeu_si128(reinterpret_cast<__m128i*>(&out->Text.Size),high);
        game_stl::Construct_Empty(&p->Text); ++p; ++out;
    } return out;
}
REIMPL_REPLACE(0x14051f260,leaf::Move_Name_String_Range_QL);
void Copy_Name_String_Range_QL(void*,void* first,void* last,void* destination) {
    auto* p=static_cast<NameString*>(first); auto* end=static_cast<NameString*>(last); auto* out=static_cast<NameString*>(destination);
    while(p!=end) { Copy_Registered_String_QE(&out->Name,&p->Name); Copy_String_Construct(&out->Text,&p->Text); ++p; ++out; }
}
REIMPL_REPLACE(0x14051f380,leaf::Copy_Name_String_Range_QL);
void Destroy_Score_List_QL(void* self) {
    auto* s=static_cast<ValueList*>(self);
    while(s->Size) {
        auto* node=static_cast<ValueNode*>(static_cast<void*>(s->Head->Link.Next)); void* value=node->Value; ValueNode* found=nullptr;
        if(value) for(auto* n=node;n!=s->Head;n=static_cast<ValueNode*>(static_cast<void*>(n->Link.Next))) if(n->Value==value) { found=n; break; }
        if(found) { found->Link.Prev->Next=found->Link.Next; found->Link.Next->Prev=found->Link.Prev; --s->Size; game_stl::Game_Delete(found,0x18); Destroy_Score_Owner_OA(value); game_stl::Game_Delete(value,0xd0); }
        else { node->Link.Prev->Next=node->Link.Next; node->Link.Next->Prev=node->Link.Prev; --s->Size; game_stl::Game_Delete(node,0x18); }
    }
    s->Head->Link.Prev->Next=nullptr; auto* n=s->Head->Link.Next;
    while(n) { auto* next=n->Next; game_stl::Game_Delete(n,0x18); n=next; }
    game_stl::Game_Delete(s->Head,0x18);
}
REIMPL_REPLACE(0x140537740,leaf::Destroy_Score_List_QL);
float Sum_Remaining_Paths_QL(void* self,const float* position) {
    auto* s=static_cast<PathOwner*>(self); float point[3]={position[0],position[1],position[2]}; float sum=0;
    auto count=static_cast<std::uint32_t>(s->Paths.Last-s->Paths.First); if(!count) return 0;
    do { --count; auto* path=&s->Paths.First[count]; sum+=Remaining_Path_Projection_OL(path,point);
        const auto index=static_cast<std::uint32_t>(path->Points.Last-path->Points.First)-1U;
        auto* p=static_cast<PathPoint*>(Get_Entry_Clamped(&path->Points,index)); point[0]=p->Position[0]; point[1]=p->Position[1]; point[2]=p->Position[2];
    } while(count); return sum;
}
REIMPL_REPLACE(0x140556840,leaf::Sum_Remaining_Paths_QL);
void Update_Rotation_Track_QL(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identity_flag) {
    auto* s=static_cast<RotationTrack*>(self); const float step=(1.0f)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    // COMISS/JB takes the long-duration branch for unordered operands too.
    const bool long_duration=!(step>=duration); if(!long_duration && !s->Pending) return;
    foundation::free_dynamic_vector_storage(&s->Keys);
    float delta[3]={x,y,z};
    if(polar) {
        delta[0]=0; delta[1]=-x; delta[2]=0;
        const float scale=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
        Rotate_Float_Pair_By_Angle_KS_Entry(delta,scale*(-y));
        Rotate_Vec2_By_Angle_KS_Entry(delta,scale*z);
    }
    position[0]=delta[0]+position[0]; position[1]=delta[1]+position[1]; position[2]=delta[2]+position[2];
    Key84 key{};
    auto store_float=[&](unsigned index,float value) { std::memcpy(&key.Words[index],&value,4); };
    for(unsigned i=0;i<3;++i) store_float(i,long_duration ? s->Position[i]:position[i]);
    for(unsigned i=0;i<3;++i) store_float(i+6,delta[i]);
    key.Words[9]=s->Time; key.Words[10]=long_duration?1U:2U; key.Words[11]=0xffffffffU; key.Words[12]=0xffffffffU;
    store_float(14,0.5f);
    if(long_duration) { store_float(17,0.5f); store_float(18,0.5f); }
    key.Words[19]=300; key.Flags[0]=0; key.Flags[1]=flag^1; key.Flags[2]=0;
    if(long_duration) {
        Insert_Rotation_Key(self,&key);
        if(identity) { key.Words[11]=static_cast<RotationIdentity*>(identity)->Id; key.Flags[2]=identity_flag; }
        for(unsigned i=0;i<3;++i) store_float(i,position[i]);
        const auto ticks=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration));
        key.Words[9]=s->Time+static_cast<std::uint32_t>(ticks);
    } else {
        if(identity) { key.Words[11]=static_cast<RotationIdentity*>(identity)->Id; key.Flags[2]=identity_flag; }
        s->Position[0]=position[0]; s->Position[1]=position[1]; s->Position[2]=position[2];
    }
    Insert_Rotation_Key(self,&key);
}
REIMPL_REPLACE(0x1404abdf0,leaf::Update_Rotation_Track_QL);
std::uint32_t Save_Global_Name_Maps_QL(void* output) {
    auto* writer=static_cast<ChunkWriterClass*>(output); std::uint8_t ok=static_cast<std::uint8_t>(writer->Begin_Chunk(0x20002));
    auto* names=static_cast<Vector<String>*>(engine::ai::Player_Hint_Names_Vector());
    std::uint32_t index=0;
    if(names->Last!=names->First) do {
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); const auto& name=names->First[index];
        ok&=static_cast<std::uint8_t>(writer->Write_String(name.c_str(),nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ++index;
    } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(names->Last-names->First));
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    auto* maps=static_cast<Vector<Hash>*>(engine::ai::Player_Hint_Maps_Vector()); index=0;
    if(maps->Last!=maps->First) do {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x20003));
        auto* node=maps->First[index].Head->Next;
        while(node!=maps->First[index].Head) {
            auto* named=reinterpret_cast<SerializedName*>(node);
            ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x20004)); ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
            ok&=static_cast<std::uint8_t>(writer->Write_String(named->Name.c_str(),nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok&=static_cast<std::uint8_t>(writer->End_Chunk());
            std::uint8_t part=0;
            if(reinterpret_cast<std::uintptr_t>(&named->Values)!=0 && writer) {
                part=static_cast<std::uint8_t>(writer->Begin_Chunk(0x20005))&1;
                for(auto* n=named->Values.Head->Next;n!=named->Values.Head;n=n->Next) {
                    auto* value=reinterpret_cast<SerializedValue*>(n); std::uint8_t item=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
                    item&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); item&=static_cast<std::uint8_t>(writer->Write(&value->Key,4,nullptr)); item&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
                    item&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); item&=static_cast<std::uint8_t>(writer->Write(&value->Value,8,nullptr)); item&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); item&=static_cast<std::uint8_t>(writer->End_Chunk()); part&=item;
                }
                part&=static_cast<std::uint8_t>(writer->End_Chunk());
            }
            node=node->Next; ok&=part;
        }
        ok&=static_cast<std::uint8_t>(writer->End_Chunk()); ++index;
    } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(maps->Last-maps->First));
    return ok;
}
REIMPL_REPLACE(0x1404e4270,leaf::Save_Global_Name_Maps_QL);
void Shuffle_Records32_QL(void* first,void* last,void* random) {
    auto* begin=static_cast<ShuffleRecord*>(first); auto* end=static_cast<ShuffleRecord*>(last); auto* adaptor=static_cast<RandomAdaptor*>(random);
    if(begin==end) return; std::uint64_t index=1;
    for(auto* current=begin+1;current!=end;++current) {
        const auto count=index+1; std::uint64_t value,range;
        do {
            value=0; range=0;
            if(index) {
                auto bits=adaptor->Bits;
                do {
                    // Native shift precedes generation; retry keeps that shifted value.
                    value=(value<<((bits+255)&63))*2;
                    std::uint64_t sample; do { sample=Next_Random(adaptor->Engine); } while(sample>adaptor->Maximum);
                    value|=sample; bits=adaptor->Bits; range=(range<<((bits+255)&63))*2; range|=adaptor->Maximum;
                } while(range<index);
            }
        } while(value/count>=range/count && range%count!=index);
        const auto selected=value%count;
        if(selected!=index) {
            // Read all 32 bytes of current before touching the selected record.
            const ShuffleRecord saved=*current; current->Values[0]=begin[selected].Values[0]; current->Values[1]=begin[selected].Values[1]; current->Values[2]=begin[selected].Values[2]; current->Values[3]=begin[selected].Values[3]; begin[selected]=saved;
        }
        index=count;
    }
}
REIMPL_REPLACE(0x1404e5240,leaf::Shuffle_Records32_QL);
void Remove_Region_References_QL(void* self,void* region) {
    if(!region) return; auto* owner=static_cast<RegionOwner*>(self); auto* r=static_cast<Region*>(region); auto* h=&owner->Regions;
    // First map orders its dword key unsigned, unlike the reverse-reference map.
    auto& bucket=h->Buckets[Hash_Key(r->Id)&h->Mask]; Links* n=bucket.Last;
    if(n!=h->Head) {
        bool candidate=true;
        while(r->Id<static_cast<std::uint32_t>(reinterpret_cast<IntNode*>(n)->Key)) { if(n==bucket.First) { candidate=false; break; } n=n->Prev; }
        if(candidate && r->Id<=static_cast<std::uint32_t>(reinterpret_cast<IntNode*>(n)->Key)) {
            if(!n) n=h->Head;
            if(n!=h->Head) {
                auto& b=h->Buckets[Hash_Key(static_cast<std::uint32_t>(reinterpret_cast<IntNode*>(n)->Key))&h->Mask];
                if(b.Last==n) { if(b.First==n) b.First=b.Last=h->Head; else b.Last=n->Prev; }
                else if(b.First==n) b.First=n->Next;
                --h->Size; n->Prev->Next=n->Next; n->Next->Prev=n->Prev; game_stl::Game_Delete(n,0x20);
            }
        }
    }
    std::uint32_t index=0;
    if(r->Objects.Last!=r->Objects.First) do {
        auto* object=r->Objects.First[index];
        if(object) {
            auto* map=&owner->Objects; const auto b=map->Buckets[Hash_Key(static_cast<std::uint32_t>(object->Id))&map->Mask]; auto* item=b.Last; bool found=item!=map->Head;
            if(found) {
                while(object->Id<reinterpret_cast<IntNode*>(item)->Key) { if(item==b.First) { found=false; break; } item=item->Prev; }
                if(found && reinterpret_cast<IntNode*>(item)->Key>=object->Id) {
                    if(!item) item=map->Head;
                    if(item!=map->Head) {
                        auto& values=reinterpret_cast<VectorNode*>(item)->Values;
                        for(auto* p=values.First;p!=values.Last;++p) if(static_cast<std::uint32_t>(*p)==r->Id) { std::memmove(p,p+1,static_cast<std::size_t>(values.Last-(p+1))*4); --values.Last; break; }
                    }
                }
            }
        }
        ++index;
    } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(r->Objects.Last-r->Objects.First));
}
REIMPL_REPLACE(0x14050a2c0,leaf::Remove_Region_References_QL);
void Build_Region_Neighbours_QL(void* self,const std::int32_t* cells,void* regions) {
    auto* grid=static_cast<Grid*>(self); auto* s=static_cast<Regions*>(regions); auto* arena=reinterpret_cast<Arena*>(&engine::modes::Grid_Pools().Graph); std::uint64_t remaining=s->Count;
    std::uint32_t used=arena->Used; std::uint8_t busy=arena->Busy;
    for(std::uint64_t index=0;remaining;--remaining,++index) {
        if(busy || used>=arena->Capacity)throw std::length_error("Terrain adjacency arena exhausted");
        arena->Busy=1;
        auto* out=arena->Data+used;
        *out=0; const Rectangle r=s->Rectangles[index]; std::int32_t previous=-1; std::uint32_t width=grid->Width;
        auto append=[&](std::int32_t value,bool exclude_invalid) { if(value!=previous && (!exclude_invalid || value!=-1)) {
            if(static_cast<std::uint32_t>(*out)+1>=arena->Capacity-used)
                throw std::length_error("Terrain adjacency list overflow");
            out[++*out]=value;
            previous=value;
        } };
        if(r.Width+r.X+1<width && r.Height) {
            auto* p=cells+static_cast<std::uint64_t>(width*r.Y)+static_cast<std::uint32_t>(r.Width+r.X);
            for(std::uint64_t j=r.Height;j;--j) { append(*p,false); width=grid->Width; p+=width; }
        }
        if(r.X) {
            auto* p=cells+(static_cast<std::uint64_t>(width*r.Y)-1)+r.X;
            for(std::uint32_t j=0;j<r.Height;++j) { append(*p,false); width=grid->Width; p+=width; }
        }
        if(r.Height+r.Y+1<grid->Height) {
            auto* p=cells+static_cast<std::uint64_t>(width*static_cast<std::uint32_t>(r.Height+r.Y))+r.X;
            for(std::uint32_t j=0;j<r.Width;++j) append(*p++,true);
        }
        if(r.Y) {
            auto* p=cells+static_cast<std::uint64_t>((r.Y-1)*grid->Width)+r.X;
            for(std::uint32_t j=0;j<r.Width;++j) append(*p++,true);
        }
        s->Neighbours[index]=out;
        if(arena->Busy) {
            if(arena->Capacity-arena->Used<static_cast<std::uint32_t>(*out)+1) arena->Used=arena->Capacity;
            else { arena->Used+=static_cast<std::uint32_t>(*out)+1; arena->Busy=0; }
        }
        used=arena->Used; busy=arena->Busy;
    }
}
REIMPL_REPLACE(0x14050cd20,leaf::Build_Region_Neighbours_QL);
} // namespace leaf

namespace engine::modes {
Collision_Grid_Storage::~Collision_Grid_Storage() {
    leaf::Destroy_Collision_Arrays_QL(this);
}
}
