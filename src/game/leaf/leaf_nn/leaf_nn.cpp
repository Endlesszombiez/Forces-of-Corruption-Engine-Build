#include "game/modes/collision_grid.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include <cmath>
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Ready group nn. Original names unknown; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_nn.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <bit>
#include <emmintrin.h>

namespace {
struct Links { Links* Next; Links* Prev; };
struct Bucket { Links* First; Links* Last; };
struct Table {
    float Load0; float Load4; Links* Head; std::uint64_t Size;
    game_stl::Vector<Bucket> Buckets; std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(offsetof(Links,Next)==0 && offsetof(Links,Prev)==8);
static_assert(offsetof(Bucket,First)==0 && offsetof(Bucket,Last)==8);
static_assert(offsetof(Table,Load0)==0 && offsetof(Table,Load4)==4);
static_assert(offsetof(Table,Head)==8 && offsetof(Table,Size)==0x10);
static_assert(offsetof(Table,Buckets)==0x18 && offsetof(Table,Mask)==0x30 && offsetof(Table,BucketCount)==0x38);
struct IntQuad { std::int32_t Key; std::uint32_t A,B,C; };
struct IntVector { std::int32_t Key; std::uint32_t Padding; game_stl::Vector<void*> Values; };
struct IntState { std::int32_t Key; std::uint32_t Padding; std::uint64_t A,B; std::int32_t Index; std::uint32_t Pad; std::uint64_t C; };
struct IntList { std::uint32_t Key,Padding; game_stl::List Values; };
struct IdDword { std::uint64_t Key; std::uint32_t Value,Padding; };
struct IdByte { std::uint64_t Key; std::uint8_t Value; std::uint8_t Padding[7]; };
struct IntPair { std::int32_t Key; std::uint32_t Value; };
struct ObjectId { std::uint8_t Padding[0xd8]; std::uint32_t Id; };
struct ObjectDword { ObjectId* Key; std::uint32_t Value,Padding; };
template<class V> struct Node : Links { V Value; };
static_assert(sizeof(Node<IntQuad>)==0x20 && offsetof(IntQuad,Key)==0 && offsetof(IntQuad,A)==4 && offsetof(IntQuad,B)==8 && offsetof(IntQuad,C)==12);
static_assert(sizeof(Node<IntVector>)==0x30 && offsetof(IntVector,Key)==0 && offsetof(IntVector,Values)==8);
static_assert(sizeof(Node<IntState>)==0x38 && offsetof(IntState,Key)==0 && offsetof(IntState,A)==8 && offsetof(IntState,B)==0x10 && offsetof(IntState,Index)==0x18 && offsetof(IntState,C)==0x20);
static_assert(sizeof(Node<IntList>)==0x28 && offsetof(IntList,Key)==0 && offsetof(IntList,Values)==8);
static_assert(sizeof(Node<IdDword>)==0x20 && offsetof(IdDword,Key)==0 && offsetof(IdDword,Value)==8);
static_assert(sizeof(Node<IdByte>)==0x20 && offsetof(IdByte,Key)==0 && offsetof(IdByte,Value)==8);
static_assert(sizeof(Node<IntPair>)==0x18 && offsetof(IntPair,Key)==0 && offsetof(IntPair,Value)==4);
static_assert(sizeof(Node<ObjectDword>)==0x20 && offsetof(ObjectDword,Key)==0 && offsetof(ObjectDword,Value)==8);
static_assert(offsetof(ObjectId,Id)==0xd8);
static_assert(offsetof(Node<IntQuad>,Value)==0x10 && offsetof(Node<IntVector>,Value)==0x10 && offsetof(Node<IntState>,Value)==0x10);
static_assert(offsetof(Node<IntList>,Value)==0x10 && offsetof(Node<IdDword>,Value)==0x10 && offsetof(Node<IdByte>,Value)==0x10);
static_assert(offsetof(Node<IntPair>,Value)==0x10 && offsetof(Node<ObjectDword>,Value)==0x10);
struct Result { Links* Item; std::uint8_t Inserted; };
static_assert(offsetof(Result,Item)==0 && offsetof(Result,Inserted)==8 && sizeof(Result)==0x10);
struct Position { Links* Before; Links* Found; };
float Unsigned_Float(std::uint64_t n) {
    if(static_cast<std::int64_t>(n)>=0) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
std::uint64_t Hash(std::uint32_t key) {
    const auto x=(key^0xdeadbeefu)&0x7fffffffu;
    auto h=static_cast<std::int32_t>((x%127773u)*16807u-(x/127773u)*2836u);
    if(h<0) h+=0x7fffffff;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(h));
}
std::int32_t Key(const IntQuad& v) { return v.Key; }
std::int32_t Key(const IntVector& v) { return v.Key; }
std::int32_t Key(const IntState& v) { return v.Key; }
std::uint32_t Key(const IntList& v) { return v.Key; }
std::uint64_t Key(const IdDword& v) { return v.Key; }
std::uint64_t Key(const IdByte& v) { return v.Key; }
std::int32_t Key(const IntPair& v) { return v.Key; }
std::uint32_t Key(const ObjectDword& v) { return v.Key->Id; }
template<class V,class K> Position Locate(Table* t,std::uint64_t hash,K key) {
    auto& b=t->Buckets.First[hash&t->Mask]; auto* n=b.Last; Position p{t->Head,nullptr};
    if(n!=t->Head) {
        while(key<Key(static_cast<Node<V>*>(n)->Value)) {
            if(n==b.First) { p.Before=n; return p; } n=n->Prev;
        }
        p.Before=n->Next;
        if(key<=Key(static_cast<Node<V>*>(n)->Value)) p.Found=n;
    }
    return p;
}
std::uint64_t Growth(Table* t,float load) {
    float n=std::ceil(Unsigned_Float(t->Size+1)/load);
    // 0x140800808: 2^63. Preserve CVTTSS2SI's indefinite result.
    constexpr float boundary=9223372036854775808.0f;
    std::uint64_t high=0;
    if(n>=boundary) { n-=boundary; if(n<boundary) high=0x8000000000000000ull; }
    auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(n)))+high;
    if(needed<8) needed=8;
    auto buckets=t->BucketCount;
    if(buckets<needed) { if(buckets<512) buckets*=8; if(t->BucketCount>=512 || buckets<needed) buckets=needed; }
    return buckets;
}
[[noreturn]] void Too_Long() { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
void Link(Table* t,Links* before,Links* n,std::uint64_t hash) {
    auto* prev=before->Prev; ++t->Size;
    n->Next=before; n->Prev=prev; prev->Next=n; before->Prev=n;
    auto& b=t->Buckets.First[hash&t->Mask];
    if(b.First==t->Head) { b.First=n; b.Last=n; }
    else if(b.First==before) b.First=n;
    else if(b.Last==prev) b.Last=n;
}
void* Set_Result(void* output,Links* n,bool inserted) {
    auto* result=static_cast<Result*>(output); result->Item=n; result->Inserted=inserted?1:0; return output;
}
void Copy(IntQuad& d,const IntQuad& s) { d.Key=s.Key; d.A=s.A; d.B=s.B; d.C=s.C; }
void Copy(IntVector& d,const IntVector& s) { d.Key=s.Key; leaf::Copy_Construct_Pointer_Vector_JL(&d.Values,&s.Values); }
void Copy(IntState& d,const IntState& s) { d.Key=s.Key; d.A=0; d.B=0; d.Index=-1; d.C=0; }
void Copy(IdDword& d,const IdDword& s) { d.Key=s.Key; d.Value=s.Value; }
void Copy(IdByte& d,const IdByte& s) { d.Key=s.Key; d.Value=0; }
void Copy(IntPair& d,const IntPair& s) { const auto bits=std::bit_cast<std::uint64_t>(s); d=std::bit_cast<IntPair>(bits); }
void Copy(ObjectDword& d,const ObjectDword& s) { d.Key=s.Key; d.Value=s.Value; }
void Move_List(IntList& d,IntList& s) {
    d.Key=s.Key; d.Values.Head=nullptr; d.Values.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18)); head->Next=head; head->Prev=head;
    d.Values.Head=head; d.Values.Head=s.Values.Head; s.Values.Head=head;
    const auto old=d.Values.Size; d.Values.Size=s.Values.Size; s.Values.Size=old;
}
template<class V,int Mode> void* Insert(void* self,void* output,const void* value) {
    auto* t=static_cast<Table*>(self); const auto* input=static_cast<const V*>(value);
    const auto key=Key(*input);
    const std::uint64_t hash=Mode==6 ? (static_cast<std::uint64_t>(key)^0xdeadbeefull) : Hash(static_cast<std::uint32_t>(key));
    auto p=Locate<V>(t,hash,key); if(p.Found) return Set_Result(output,p.Found,false);
    constexpr auto limit=(~std::uint64_t{0})/sizeof(Node<V>);
    if(t->Size==limit) Too_Long();
    auto* n=static_cast<Node<V>*>(game_stl::Game_New(sizeof(Node<V>)));
    if constexpr(Mode==2) Move_List(n->Value,*const_cast<V*>(input)); else Copy(n->Value,*input);
    const float load=Mode==6?t->Load0:t->Load4;
    if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>load) {
        if constexpr(Mode==0) leaf::Grow_Integer_Table_NB(t);
        if constexpr(Mode==1) reimpl::original<void(*)(foundation::IdentityMap*,std::uint64_t)>(0x14051ed80)(static_cast<foundation::IdentityMap*>(self),Growth(t,load));
        if constexpr(Mode==2) leaf::Grow_Dword_Table_NB(t);
        if constexpr(Mode==3) foundation::rebuild_identity_buckets(static_cast<foundation::IdentityMap*>(self),Growth(t,load));
        if constexpr(Mode==4) leaf::Rehash_Integer_Table_KU(t,Growth(t,load));
        if constexpr(Mode==6) leaf::Rehash_Object_Id_Map_LB(t,Growth(t,load));
        p=Locate<V>(t,hash,Key(n->Value));
    }
    Link(t,p.Before,n,hash); return Set_Result(output,n,true);
}
template<class V> void Insert_Range(void* self,void* first,void* last) {
    auto* t=static_cast<Table*>(self); auto* n=static_cast<Node<V>*>(first);
    while(n!=last) {
        const auto hash=Hash(static_cast<std::uint32_t>(Key(n->Value))); auto p=Locate<V>(t,hash,Key(n->Value));
        if(!p.Found) {
            if(t->Size==(~std::uint64_t{0})/sizeof(Node<V>)) Too_Long();
            auto* copy=static_cast<Node<V>*>(game_stl::Game_New(sizeof(Node<V>))); Copy(copy->Value,n->Value);
            if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->Load4) {
                const auto count=leaf::Bucket_Count_For_Size_JL(t,t->Size+1);
                leaf::Rehash_Integer_Table_KU(t,count); p=Locate<V>(t,hash,Key(copy->Value));
            }
            Link(t,p.Before,copy,hash);
        }
        n=static_cast<Node<V>*>(n->Next);
    }
}
// Non-polymorphic sixteen-record manager: initialization at 140227740.
#pragma pack(push,4)
struct Record64 {
    std::uint64_t Handle; std::uint16_t Flags; std::uint8_t Active,Pad0b;
    std::uint64_t Values[4]; std::uint8_t Enabled,Pad2d[3]; std::uint32_t Count; std::uint8_t Pad34[4]; std::uint64_t Tail;
};
struct Block16 {
    std::uint64_t Handle; std::uint8_t Active,Pad09[3]; std::uint64_t State,InvalidA,InvalidB; std::uint8_t Pad24[4]; Record64 Records[16];
};
#pragma pack(pop)
static_assert(offsetof(Record64,Handle)==0 && offsetof(Record64,Flags)==8 && offsetof(Record64,Active)==0xa);
static_assert(offsetof(Record64,Values)==0xc && offsetof(Record64,Enabled)==0x2c && offsetof(Record64,Count)==0x30 && offsetof(Record64,Tail)==0x38 && sizeof(Record64)==0x40);
static_assert(offsetof(Block16,Handle)==0 && offsetof(Block16,Active)==8 && offsetof(Block16,State)==0xc);
static_assert(offsetof(Block16,InvalidA)==0x14 && offsetof(Block16,InvalidB)==0x1c && offsetof(Block16,Records)==0x28);
// Save-data vectors at +30/+48/+60, observed in 140494cb0.
struct SaveData { std::uint8_t Pad[0x30]; DynamicVectorClass<void*> First,Second; DynamicVectorClass<std::uint32_t> Ids; };
static_assert(offsetof(SaveData,First)==0x30 && offsetof(SaveData,Second)==0x48 && offsetof(SaveData,Ids)==0x60);
// Object reference counter owner and the object's member vector (+2d0).
struct CountOwner { std::uint8_t Pad[0x18]; Table Counts; };
struct MemberOwner { std::uint8_t Pad[0x2d0]; DynamicVectorClass<void*>* Members; };
static_assert(offsetof(CountOwner,Counts)==0x18 && offsetof(MemberOwner,Members)==0x2d0);
void Count_Key(Table* t,std::uint64_t key,std::uint32_t initial) {
    auto p=Locate<IdDword>(t,Hash(static_cast<std::uint32_t>(key)),key);
    if(p.Found && p.Found!=t->Head) { ++static_cast<Node<IdDword>*>(p.Found)->Value.Value; return; }
    Result result; auto* out=static_cast<Result*>(leaf::Insert_Id_Dword_LH(t,&result,&key));
    static_cast<Node<IdDword>*>(out->Item)->Value.Value=initial;
}
// Tree at +90 in credit distributor; player fields +4c (index) and +7c (accumulated).
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[2]; std::int32_t Id; };
struct Tree { TreeNode* Head; std::uint64_t Size; };
struct CreditOwner { std::uint8_t Pad0[0xc]; std::int32_t Primary; std::uint8_t Pad10[0x78]; float Ratio; std::uint8_t Pad8c[4]; Tree Players; std::uint8_t Pada0[0x20]; float* Credits; };
struct Player { std::uint8_t Pad0[0x4c]; std::int32_t Index; std::uint8_t Pad50[0x2c]; float Accumulated; };
static_assert(offsetof(TreeNode,Left)==0 && offsetof(TreeNode,Parent)==8 && offsetof(TreeNode,Right)==0x10 && offsetof(TreeNode,Nil)==0x19 && offsetof(TreeNode,Id)==0x1c && sizeof(TreeNode)==0x20);
static_assert(offsetof(Tree,Head)==0 && offsetof(Tree,Size)==8);
static_assert(offsetof(CreditOwner,Primary)==0xc && offsetof(CreditOwner,Ratio)==0x88 && offsetof(CreditOwner,Players)==0x90 && offsetof(CreditOwner,Credits)==0xc0);
static_assert(offsetof(Player,Index)==0x4c && offsetof(Player,Accumulated)==0x7c);
TreeNode* Successor(TreeNode* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; return n; }
    auto* parent=n->Parent; while(!parent->Nil && n==parent->Right) { n=parent; parent=parent->Parent; } return parent;
}
struct Point { float X,Y,Z; };
// Scratch spans come from the stack-frame boundaries in 140627930 and 14059fef0.
struct EulerScratch { float X,Y,Z,Padding; };
struct EulerOutput { Point Value; std::uint8_t Padding[0x34]; };
static_assert(offsetof(EulerScratch,X)==0 && offsetof(EulerScratch,Y)==4 && offsetof(EulerScratch,Z)==8 && sizeof(EulerScratch)==0x10);
static_assert(offsetof(EulerOutput,Value)==0 && sizeof(EulerOutput)==0x40);
struct SteeringRecord { std::uint8_t Pad0[0xc]; Point Direction; std::uint8_t Pad18[0x18]; float Time; };
struct SteeringOwner { std::uint8_t Pad0[0x18]; game_stl::Vector<SteeringRecord> Records; };
static_assert(offsetof(Point,X)==0 && offsetof(Point,Y)==4 && offsetof(Point,Z)==8 && sizeof(Point)==12);
static_assert(offsetof(SteeringRecord,Direction)==0xc && offsetof(SteeringRecord,Time)==0x30 && sizeof(SteeringRecord)==0x34);
static_assert(offsetof(SteeringOwner,Records)==0x18);
} // namespace

namespace leaf {
void* Construct_Sixteen_Record_Block_NN(void* self) {
    auto* b=static_cast<Block16*>(self); b->InvalidA=~std::uint64_t{0}; b->Handle=0; b->Active=0; b->State=0; b->InvalidB=~std::uint64_t{0};
    for(auto& r:b->Records) { r.Handle=0; r.Flags=0; r.Active=0; for(auto& v:r.Values) v=0; r.Enabled=0; r.Count=0; r.Tail=0; }
    Reset_Sixteen_Record_Block_LQ(self); return self;
}
REIMPL_REPLACE(0x140227740,leaf::Construct_Sixteen_Record_Block_NN);
void Insert_Integer_Vector_Range_NN(void* self,void* first,void* last) { Insert_Range<IntVector>(self,first,last); }
REIMPL_REPLACE(0x14040c7b0,leaf::Insert_Integer_Vector_Range_NN);
void Insert_Integer_Quad_Range_NN(void* self,void* first,void* last) { Insert_Range<IntQuad>(self,first,last); }
REIMPL_REPLACE(0x14040ca30,leaf::Insert_Integer_Quad_Range_NN);
void* Insert_Integer_State_NN(void* self,void* output,const void* key) { return Insert<IntState,0>(self,output,key); }
REIMPL_REPLACE(0x1404d1770,leaf::Insert_Integer_State_NN);
void* Insert_Identity_Dword_NN(void* self,void* output,const void* value) { return Insert<IdDword,1>(self,output,value); }
REIMPL_REPLACE(0x140515aa0,leaf::Insert_Identity_Dword_NN);
void* Insert_Dword_List_Move_NN(void* self,void* output,void* value) { return Insert<IntList,2>(self,output,value); }
REIMPL_REPLACE(0x14055d290,leaf::Insert_Dword_List_Move_NN);
void* Insert_Integer_Quad_NN(void* self,void* output,const void* value) { return Insert<IntQuad,0>(self,output,value); }
REIMPL_REPLACE(0x1405cf130,leaf::Insert_Integer_Quad_NN);
void* Insert_Identity_Byte_NN(void* self,void* output,const void* key) { return Insert<IdByte,3>(self,output,key); }
REIMPL_REPLACE(0x1406706a0,leaf::Insert_Identity_Byte_NN);
void* Insert_Integer_Pair_NN(void* self,void* output,const void* value) { return Insert<IntPair,4>(self,output,value); }
REIMPL_REPLACE(0x14069bac0,leaf::Insert_Integer_Pair_NN);
void* Insert_Object_Id_Dword_NN(void* self,void* output,const void* value) { return Insert<ObjectDword,6>(self,output,value); }
REIMPL_REPLACE(0x1406ba900,leaf::Insert_Object_Id_Dword_NN);
std::uint32_t Load_Data_Vectors_NN(void* self,void* reader) {
    if(!reader) return 0;
    auto* data=static_cast<SaveData*>(self); auto* in=static_cast<ChunkReaderClass*>(reader); std::uint8_t ok=1;
    while(in->Open_Chunk()) {
        const auto id=in->Cur_Chunk_Id();
        if(id==0) {
            std::uint8_t inner=1;
            while(in->Open_Chunk()) {
                const auto sub=in->Cur_Chunk_Id();
                if(sub==0x10 || sub==0x11) {
                    auto& v=sub==0x10?data->First:data->Second;
                    const auto loaded=static_cast<std::uint8_t>(Load_Game_Object_References(in,&v));
                    if(loaded) for(std::int32_t i=0;i<v.ActiveCount;++i) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&v.Vector[i]),reinterpret_cast<std::uint64_t>(v.Vector[i]),0,0);
                    inner&=loaded;
                } else if(sub==0x12) {
                    std::uint8_t loaded=1;
                    while(in->Open_Micro_Chunk()) {
                        if(in->Cur_Micro_Chunk_Id()==4) {
                            std::uint32_t value; loaded&=static_cast<std::uint8_t>(in->Read(&value,4,nullptr));
                            if(loaded) {
                                auto& v=data->Ids;
                                if(v.VectorMax<=v.ActiveCount) { auto grow=v.VectorMax/10; if(grow<10) grow=10; foundation::set_dword_vector_capacity(&v,static_cast<std::uint32_t>(v.VectorMax+grow),0,1); }
                                v.Vector[v.ActiveCount]=value; ++v.ActiveCount;
                            }
                        }
                        in->Close_Micro_Chunk();
                    }
                    inner&=loaded;
                }
                in->Close_Chunk();
            }
            ok&=inner;
        } else if(id==1) ok&=static_cast<std::uint8_t>(Load_Micro_Fields_MU(self,reader));
        in->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x140494cb0,leaf::Load_Data_Vectors_NN);
void Count_Object_References_NN(void* self,void* object) {
    auto* owner=static_cast<CountOwner*>(self); auto* o=static_cast<MemberOwner*>(object); std::uint32_t count=0;
    void* target=Find_Attached_Target_BQ(object,nullptr);
    if(target) { count=1; Count_Key(&owner->Counts,reinterpret_cast<std::uint64_t>(target),1); }
    if(o->Members) {
        const auto size=o->Members->ActiveCount;
        for(std::int32_t i=0;i<size;++i) {
            void* member=Vector_Element_Or_Null(object,i);
            void* selected=Select_Owner_Object_AK(member);
            if(selected) { ++count; Count_Key(&owner->Counts,reinterpret_cast<std::uint64_t>(selected),1); }
        }
    }
    Count_Key(&owner->Counts,reinterpret_cast<std::uint64_t>(object),count);
}
REIMPL_REPLACE(0x140520b40,leaf::Count_Object_References_NN);
void Distribute_Player_Credits_NN(void* self,float amount) {
    auto* owner=static_cast<CreditOwner*>(self); const float scaled=amount*owner->Ratio;
    // COMISS + MINSS preserves the second operand for unordered comparisons.
    const float primary=scaled<0.0f?0.0f:(amount<scaled?amount:scaled);
    const float shared=(amount-primary)/Unsigned_Float(owner->Players.Size);
    auto* node=owner->Players.Head->Left;
    while(node!=owner->Players.Head) {
        const auto id=node->Id;
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id));
        if(!player) {
            auto* next=Successor(node); void* removed=Extract_Tree_Node_LH(&owner->Players,node);
            reimpl::call<void>(0x140769c94,removed,std::uint64_t{0x20}); node=next;
        } else {
            const float delta=id==owner->Primary?primary:shared;
            if(delta>0.0f) { owner->Credits[player->Index]=delta+owner->Credits[player->Index]; player->Accumulated=delta+player->Accumulated; Player_Add_Credits_NF(player,delta,0); }
            node=Successor(node);
        }
    }
}
REIMPL_REPLACE(0x140694e90,leaf::Distribute_Player_Credits_NN);
bool Interpolate_Steering_NN(void* self,void* records,std::uint32_t time,const float* position,const float* direction,std::uintptr_t unused,float* out_position,float* out_direction,std::uint32_t* flags) {
    (void)unused;
    if(!records) return false;
    for(int i=0;i<3;++i) out_position[i]=position[i];
    for(int i=0;i<3;++i) out_direction[i]=direction[i]; *flags=0;
    auto* owner=static_cast<SteeringOwner*>(records);
    auto set_last=[&] { behaviors::Set_Locomotor_Path_To_Last(records); };
    if(static_cast<std::uint32_t>(owner->Records.Last-owner->Records.First)<2) { set_last(); return true; }
    using At=void*(*)(void*,std::uint32_t);
    auto* a=static_cast<SteeringRecord*>(reimpl::original<At>(0x14054fc40)(&owner->Records,0));
    auto* b=static_cast<SteeringRecord*>(reimpl::original<At>(0x14054fc40)(&owner->Records,1));
    EulerScratch zero{0,0,0,0}; EulerScratch first; EulerScratch second;
    Direction_To_Euler_BV(&first,&zero,&a->Direction); zero={0,0,0,0}; Direction_To_Euler_BV(&second,&zero,&b->Direction);
    const float span=b->Time-a->Time;
    if(span==0.0f) { out_direction[0]=second.X; out_direction[2]=second.Z; out_direction[1]=second.Y; set_last(); return true; }
    const float fraction=(static_cast<float>(time)-a->Time)/span;
    if(fraction>=1.0f) set_last();
    const float blend=fraction<0.0f?0.0f:(1.0f<fraction?1.0f:fraction);
    EulerScratch diff; Subtract_Euler_Once_CE(&second.X,&diff.X,&first.X);
    const float angle=::Wrap_Degrees_180(diff.Z);
    // rdata: pi at 1408007dc, 2 at 1408007d4, 360 at 1408007f4.
    const float radians=((3.1415927410125732f*2.0f)/360.0f)*(blend*angle);
    float cosine=1.0f,sine=radians;
    if((std::bit_cast<std::uint32_t>(radians)&0x7f800000u)>0x1d000000u) cosine=foundation::Cosine(radians);
    if((std::bit_cast<std::uint32_t>(radians)&0x7f800000u)>0x1d000000u) sine=foundation::Sine(radians);
    Point rotated; rotated.X=a->Direction.X; rotated.Y=a->Direction.Y; rotated.Z=a->Direction.Z;
    const float x=rotated.X*cosine-rotated.Y*sine;
    const float y=rotated.X*sine+rotated.Y*cosine;
    rotated.X=x; rotated.Y=y; zero={0,0,0,0};
    // Original frame reserves 0x40 bytes for the final out record.
    EulerOutput result;
    auto* out=static_cast<Point*>(Direction_To_Euler_BV(&result,&zero,&rotated));
    out_direction[0]=out->X; out_direction[1]=out->Y; out_direction[2]=out->Z;
    Update_Steering_KT(self,direction,out_direction); return true;
}
REIMPL_REPLACE(0x140627930,leaf::Interpolate_Steering_NN);

void Simplify_Clear_Path_NN(void* self,void* points) {
    auto* path=static_cast<game_stl::Vector<Point>*>(points);
    auto size=[&] { return static_cast<std::uint64_t>(path->Last-path->First); };
    if(size()<=1) return;
    std::uint32_t index=0;
    do {
        const std::uint32_t original=index;
        // Each original position scratch area occupies 16 bytes.
        EulerScratch start,end;
        start.X=path->First[index].X; start.Y=path->First[index].Y; start.Z=path->First[index].Z;
        std::uint32_t low=index, high=static_cast<std::uint32_t>(size())-1;
        std::uint32_t mid=(high+index)>>1;
        const std::uint32_t next=index+1;
        std::uint32_t best=next;
        if(next<=mid) {
            for(;;) {
                if(static_cast<std::uint64_t>(mid)>=size()) break;
                end.X=path->First[mid].X; end.Y=path->First[mid].Y; end.Z=path->First[mid].Z;
                const float dx=start.X-end.X,dy=start.Y-end.Y,dz=start.Z-end.Z;
                const float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
                float clear_distance=distance;
                bool accepted=false;
                if((std::bit_cast<std::uint32_t>(distance)&0x7f800000u)!=0x7f800000u) {
                    // AF forwards r9, but 14050e6c0 overwrites it before its cell lookup.
                    const auto start_region=Cell_Index_From_Position_AF(&engine::modes::Collision_Grid(),&start.X,0,0);
                    const auto end_region=Cell_Index_From_Position_AF(&engine::modes::Collision_Grid(),&end.X,0,0);
                    accepted=Check_Subdivided_Path_Segment_CJ(self,&start.X,start_region,&end.X,end_region,distance,&clear_distance);
                    if(accepted) accepted=Segment_Has_Path_Clearance_CM(self,&start.X,&end.X);
                }
                if(accepted) { best=mid; low=mid+1; }
                else { if(mid==0) break; high=mid-1; }
                if(high<low) break;
                mid=(high+low)>>1;
                if(mid<best) break;
            }
        }
        index=next;
        if(static_cast<std::uint64_t>(best)<size() && next<best) {
            auto* dest=path->First+static_cast<std::uint64_t>(original)+1;
            auto* source=path->First+best;
            if(dest!=source) {
                while(source!=path->Last) { dest->X=source->X; dest->Y=source->Y; dest->Z=source->Z; ++dest; ++source; }
                path->Last=dest;
            }
        }
    } while(static_cast<std::uint64_t>(index+1)<size());
}
REIMPL_REPLACE(0x14059fef0,leaf::Simplify_Clear_Path_NN);
} // namespace leaf
