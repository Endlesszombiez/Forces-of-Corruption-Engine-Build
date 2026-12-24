#include "game/foundation/byte_compare.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/story/queued_events.hpp"
#include <cmath>
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/application/runtime.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Required leaf_nz recoveries; original names unknown. Layouts follow the x64 disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_nz.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/file_class.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <emmintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
using game_stl::String;
#define NZ_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// MSVC unordered tables: list sentinel, bucket vector, mask and bucket count.
struct Links { Links* Next; Links* Prev; };
struct Bucket { Links* First; Links* Last; };
struct Table {
    float Load0, Load4; Links* Head; std::uint64_t Size;
    game_stl::Vector<Bucket> Buckets; std::uint64_t Mask, BucketCount;
};
NZ_FIELD(Links,Next,0); NZ_FIELD(Links,Prev,8);
NZ_FIELD(Bucket,First,0); NZ_FIELD(Bucket,Last,8);
NZ_FIELD(Table,Load0,0); NZ_FIELD(Table,Load4,4); NZ_FIELD(Table,Head,8);
NZ_FIELD(Table,Size,0x10); NZ_FIELD(Table,Buckets,0x18); NZ_FIELD(Table,Mask,0x30); NZ_FIELD(Table,BucketCount,0x38);
struct Result { Links* Item; std::uint8_t Inserted; };
struct Position { Links* Before; Links* Found; };
NZ_FIELD(Result,Item,0); NZ_FIELD(Result,Inserted,8); static_assert(sizeof(Result)==0x10);
NZ_FIELD(Position,Before,0); NZ_FIELD(Position,Found,8); static_assert(sizeof(Position)==0x10);
// Rectangles are copied by 14020cfe0 at four-byte alignment, including +0x14 in nodes.
struct Rect { std::uint32_t Words[8]; };
struct IntRect { std::int32_t Key; Rect Value; };
struct IntRects { std::int32_t Key; Rect First, Second; };
struct IdString { std::uint64_t Key; String Value; };
struct UIntZero { std::uint32_t Key, Padding; std::uint64_t Value; };
struct IdByte { std::uint64_t Key; std::uint8_t Value; std::uint8_t Padding[7]; };
struct IdPair { std::uint64_t Key, Value; };
struct NameFile { String Key; FileClass File; };
struct NameMap { String Key; Table Value; };
struct LuaValue { String Key; void* Value; };
template<class V> struct Node { Links Link; V Value; };
NZ_FIELD(Rect,Words,0); NZ_FIELD(IntRect,Key,0); NZ_FIELD(IntRect,Value,4);
NZ_FIELD(IntRects,Key,0); NZ_FIELD(IntRects,First,4); NZ_FIELD(IntRects,Second,0x24);
NZ_FIELD(IdString,Key,0); NZ_FIELD(IdString,Value,8);
NZ_FIELD(UIntZero,Key,0); NZ_FIELD(UIntZero,Value,8);
NZ_FIELD(IdByte,Key,0); NZ_FIELD(IdByte,Value,8);
NZ_FIELD(IdPair,Key,0); NZ_FIELD(IdPair,Value,8);
NZ_FIELD(NameFile,Key,0); NZ_FIELD(NameFile,File,0x20);
NZ_FIELD(NameMap,Key,0); NZ_FIELD(NameMap,Value,0x20);
NZ_FIELD(LuaValue,Key,0); NZ_FIELD(LuaValue,Value,0x20);
#define NZ_NODE(V,S) static_assert(sizeof(Node<V>)==S); NZ_FIELD(Node<V>,Link,0); NZ_FIELD(Node<V>,Value,0x10)
NZ_NODE(IntRect,0x38); NZ_NODE(IntRects,0x58); NZ_NODE(IdString,0x38);
NZ_NODE(UIntZero,0x20); NZ_NODE(IdByte,0x20); NZ_NODE(IdPair,0x20);
NZ_NODE(NameFile,0xb8); NZ_NODE(NameMap,0x70); NZ_NODE(LuaValue,0x38);
float Unsigned_Float(std::uint64_t n) {
    if(static_cast<std::int64_t>(n)>=0) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
std::uint64_t Hash_Integer(std::uint32_t key) {
    const auto x=(key^0xdeadbeefu)&0x7fffffffu;
    auto h=static_cast<std::int32_t>((x%127773u)*16807u-(x/127773u)*2836u);
    if(h<0) h+=0x7fffffff;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(h));
}
std::uint64_t Name_Hash(void* context,const String* key) {
    return static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(context),reinterpret_cast<const std::string*>(key)));
}
std::uint64_t Growth(Table* t,float load) {
    float n=std::ceil(Unsigned_Float(t->Size+1)/load);
    // 140800808 = 2^63; preserve CVTTSS2SI's indefinite result and unsigned wrap.
    constexpr float boundary=9223372036854775808.0f;
    std::uint64_t high=0;
    if(n>=boundary) { n-=boundary; if(n<boundary) high=0x8000000000000000ull; }
    auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(n)))+high;
    if(needed<8) needed=8;
    auto count=t->BucketCount;
    if(count<needed) { if(count<0x200) count*=8; if(count<needed || t->BucketCount>=0x200) count=needed; }
    return count;
}
void Link_Node(Table* t,Links* node,Links* before,std::uint64_t hash) {
    auto* previous=before->Prev;
    ++t->Size; node->Next=before; node->Prev=previous; previous->Next=node; before->Prev=node;
    auto& b=t->Buckets.First[hash&t->Mask];
    if(b.First==t->Head) { b.First=node; b.Last=node; }
    else if(b.First==before) b.First=node;
    else if(b.Last==previous) b.Last=node;
}
void* Return_Result(void* output,Links* item,std::uint8_t inserted) {
    auto* result=static_cast<Result*>(output); result->Item=item; result->Inserted=inserted; return output;
}
[[noreturn]] void Too_Long() { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
template<class V,class K> Position Locate(Table* t,std::uint64_t hash,K key) {
    const auto b=t->Buckets.First[hash&t->Mask]; auto* n=b.Last;
    if(n==t->Head) return {t->Head,nullptr};
    while(key<reinterpret_cast<Node<V>*>(n)->Value.Key) {
        if(n==b.First) return {n,nullptr}; n=n->Prev;
    }
    return {n->Next,key<=reinterpret_cast<Node<V>*>(n)->Value.Key?n:nullptr};
}
void Construct(IntRect* dst,const IntRect* src) { dst->Key=src->Key; leaf::Copy_Oriented_Rect_BV(&dst->Value,&src->Value); }
void Construct(IntRects* dst,const IntRects* src) {
    dst->Key=src->Key; leaf::Copy_Oriented_Rect_BV(&dst->First,&src->First); leaf::Copy_Oriented_Rect_BV(&dst->Second,&src->Second);
}
void Construct(IdString* dst,const IdString* src) { dst->Key=src->Key; leaf::Copy_String_Construct(&dst->Value,&src->Value); }
void Construct(UIntZero* dst,const UIntZero* src) { dst->Key=src->Key; dst->Value=0; }
void Construct(IdByte* dst,const IdByte* src) { dst->Key=src->Key; dst->Value=src->Value; }
void Construct(IdPair* dst,const IdPair* src) { dst->Key=src->Key; dst->Value=src->Value; }
template<class V,std::uint64_t Limit,class Rehash> void* Insert_Integer(void* self,void* output,const void* value,Rehash rehash) {
    auto* t=static_cast<Table*>(self); auto* src=static_cast<const V*>(value);
    const auto hash=Hash_Integer(static_cast<std::uint32_t>(src->Key));
    auto position=Locate<V>(t,hash,src->Key);
    if(position.Found) return Return_Result(output,position.Found,0);
    if(t->Size==Limit) Too_Long();
    auto* node=static_cast<Node<V>*>(game_stl::Game_New(sizeof(Node<V>)));
    Construct(&node->Value,src);
    if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->Load4) {
        rehash(t,Growth(t,t->Load4));
        position=Locate<V>(t,hash,node->Value.Key);
    }
    Link_Node(t,&node->Link,position.Before,hash);
    return Return_Result(output,&node->Link,1);
}
void Rehash_Identity(Table* table,std::uint64_t count) {
    foundation::rebuild_identity_buckets(reinterpret_cast<foundation::IdentityMap*>(table),count);
}
void Move_String(String* dst,String* src) {
    dst->Pointer=nullptr; dst->Size=0; dst->Capacity=0;
    std::memcpy(dst->Buffer,src->Buffer,16); std::memcpy(&dst->Size,&src->Size,16);
    src->Size=0; src->Capacity=15; src->Buffer[0]=0;
}
// Name table find helper is private in leaf_iq; the local out record is 16 bytes.
Position Find_Fnv(Table* table,const String* key,std::uint64_t hash) {
    Position p;
    reimpl::original<Position*(*)(Table*,Position*,const String*,std::uint64_t)>(0x1402152e0)(table,&p,key,hash);
    return p;
}
Position Find_Fnv_After_Rehash(Table* t,String* key,std::uint64_t hash) {
    const auto b=t->Buckets.First[t->Mask&hash]; auto* n=b.Last;
    if(n==t->Head) return {t->Head,nullptr};
    const auto size=key->Size;
    for(;;) {
        auto* k=&reinterpret_cast<Node<NameFile>*>(n)->Value.Key;
        // Load both data pointers before testing lengths, as in the original.
        const char* right=k->c_str(); const char* left=key->c_str();
        if(size==k->Size && foundation::Compare_Byte_Spans(left,right,size)==0) return {n->Next,n};
        if(n==b.First) return {n,nullptr}; n=n->Prev;
    }
}
Position Find_Name_After_Rehash(Table* t,String* key,std::uint64_t hash) {
    const auto b=t->Buckets.First[t->Mask&hash]; auto* n=b.Last;
    if(n==t->Head) return {t->Head,nullptr};
    while(static_cast<std::uint8_t>(leaf::String_Less_Skip_First_IY(t,key,&reinterpret_cast<Node<NameMap>*>(n)->Value.Key))) {
        if(n==b.First) return {n,nullptr}; n=n->Prev;
    }
    auto* before=n->Next;
    const auto less=leaf::String_Less_Skip_First_IY(t,&reinterpret_cast<Node<NameMap>*>(n)->Value.Key,key);
    return {before,static_cast<std::uint8_t>(less)?nullptr:n};
}
}
namespace leaf {
void* Insert_Integer_Rect_NZ(void* self,void* output,const void* value) { return Insert_Integer<IntRect,0x492492492492492ull>(self,output,value,Rehash_Integer_Table_KU); }
REIMPL_REPLACE(0x1404387d0,leaf::Insert_Integer_Rect_NZ);
void* Insert_Identity_String_NZ(void* self,void* output,const void* value) { return Insert_Integer<IdString,0x492492492492492ull>(self,output,value,Rehash_Identity); }
REIMPL_REPLACE(0x14046a810,leaf::Insert_Identity_String_NZ);
void* Insert_Unsigned_Zero_NZ(void* self,void* output,const void* value) { return Insert_Integer<UIntZero,0x7ffffffffffffffull>(self,output,value,Rehash_Dword_Map_KY); }
REIMPL_REPLACE(0x14048b010,leaf::Insert_Unsigned_Zero_NZ);
void* Insert_Integer_Two_Rects_NZ(void* self,void* output,const void* value) { return Insert_Integer<IntRects,0x2e8ba2e8ba2e8baull>(self,output,value,Rehash_Integer_Table_KU); }
REIMPL_REPLACE(0x140673720,leaf::Insert_Integer_Two_Rects_NZ);
void* Insert_Identity_Byte_NZ(void* self,void* output,const void* value) { return Insert_Integer<IdByte,0x7ffffffffffffffull>(self,output,value,Rehash_Identity); }
REIMPL_REPLACE(0x1406b78f0,leaf::Insert_Identity_Byte_NZ);
void* Insert_Identity_Pair_NZ(void* self,void* output,const void* value) { return Insert_Integer<IdPair,0x7ffffffffffffffull>(self,output,value,Rehash_Identity); }
REIMPL_REPLACE(0x140721060,leaf::Insert_Identity_Pair_NZ);
void* Insert_Name_File_NZ(void* self,void* output,void* value) {
    auto* t=static_cast<Table*>(self); auto* key=static_cast<String*>(value);
    const auto* data=reinterpret_cast<const unsigned char*>(key->c_str()); const auto length=key->Size;
    std::uint64_t hash=0xcbf29ce484222325ull;
    for(std::uint64_t i=0;i<length;++i) hash=(hash^data[i])*0x100000001b3ull;
    auto position=Find_Fnv(t,key,hash);
    if(position.Found) return Return_Result(output,position.Found,0);
    if(t->Size==0x1642c8590b21642ull) Too_Long();
    auto* node=static_cast<Node<NameFile>*>(game_stl::Game_New(0xb8));
    Move_String(&node->Value.Key,key); ::new(static_cast<void*>(&node->Value.File)) FileClass();
    if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->Load0) {
        Rehash_Fnv_String_Table_LQ(t,Growth(t,t->Load0)); position=Find_Fnv_After_Rehash(t,&node->Value.Key,hash);
    }
    Link_Node(t,&node->Link,position.Before,hash); return Return_Result(output,&node->Link,1);
}
REIMPL_REPLACE(0x1402153b0,leaf::Insert_Name_File_NZ);
void* Insert_Name_Map_Move_NZ(void* self,void* output,void* value) {
    auto* t=static_cast<Table*>(self); auto* src=static_cast<NameMap*>(value);
    const auto hash=Name_Hash(t,&src->Key); Position position;
    Find_String_Bucket_Range_KZ_Entry(t,&position,&src->Key,hash);
    if(position.Found) return Return_Result(output,position.Found,0);
    if(t->Size==0x249249249249249ull) Too_Long();
    auto* node=static_cast<Node<NameMap>*>(game_stl::Game_New(0x70));
    // Do all throwing work before moving the caller's key/map.
    try {
      if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->Load4) {
        Rehash_Name_Map_KZ(t,Growth(t,t->Load4)); position=Find_Name_After_Rehash(t,&src->Key,hash);
      }
      Move_Small_Hash_Map_KZ(&node->Value.Value,&src->Value);
    }catch(...){game_stl::Game_Delete(node,0x70);throw;}
    Move_String(&node->Value.Key,&src->Key);
    Link_Node(t,&node->Link,position.Before,hash); return Return_Result(output,&node->Link,1);
}
REIMPL_REPLACE(0x1404da9a0,leaf::Insert_Name_Map_Move_NZ);
// The sparse path clears bucket ranges as they are destroyed; the dense path
// first breaks the list and subsequently fills the entire bucket vector.
void Clear_Lua_Name_Table_NZ(void* self) {
    auto* t=static_cast<Table*>(self);
    if(!t->Size) return;
    auto destroy=[](Links* n) { Destroy_Lua_Map_Record_NM(&reinterpret_cast<Node<LuaValue>*>(n)->Value); game_stl::Game_Delete(n,0x38); };
    if(t->Size<(t->BucketCount>>3)) {
        auto* head=t->Head; auto* first=head->Next;
        if(first==head) return;
        auto* previous=first->Prev; auto* buckets=t->Buckets.First;
        auto* bucket=&buckets[Name_Hash(t,&reinterpret_cast<Node<LuaValue>*>(first)->Value.Key)&t->Mask];
        auto* oldFirst=bucket->First; auto* last=bucket->Last; auto* n=first;
        for(;;) {
            auto* removed=n; n=n->Next; destroy(removed); --t->Size;
            if(removed==last) {
                if(oldFirst==first) { bucket->First=head; bucket->Last=head; } else bucket->Last=previous;
                while(n!=head) {
                    bucket=&buckets[Name_Hash(t,&reinterpret_cast<Node<LuaValue>*>(n)->Value.Key)&t->Mask];
                    last=bucket->Last;
                    for(;;) {
                        removed=n; n=n->Next; destroy(removed); --t->Size;
                        if(removed==last) { bucket->First=head; bucket->Last=head; break; }
                        if(n==head) { bucket->First=n; goto finished; }
                    }
                }
                break;
            }
            if(n==head) { if(oldFirst==first) bucket->First=n; break; }
        }
finished:
        previous->Next=n; n->Prev=previous;
    } else {
        auto* head=t->Head; head->Prev->Next=nullptr;
        for(auto* n=head->Next;n;) { auto* next=n->Next; destroy(n); n=next; }
        t->Head->Next=t->Head; t->Head->Prev=t->Head; t->Size=0;
        auto** first=reinterpret_cast<Links**>(t->Buckets.First); auto** last=reinterpret_cast<Links**>(t->Buckets.Last);
        if(first<=last) {
            const auto count=(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first)+7)>>3;
            for(std::uint64_t i=0;i<count;++i) first[i]=t->Head;
        }
    }
}
REIMPL_REPLACE(0x140257500,leaf::Clear_Lua_Name_Table_NZ);
}

namespace {
// Chunk 8 supplies the key; chunk 9 contains 24-byte list nodes holding IDs.
struct DwordNode { DwordNode* Next; DwordNode* Prev; std::uint32_t Id, Padding; };
struct DwordList { DwordNode* Head; std::uint64_t Size; };
struct DwordListPair { std::uint32_t Key, Padding; DwordList Values; };
struct ListTableOwner { std::uint8_t Padding[0x48]; Table Entries; };
NZ_FIELD(DwordNode,Next,0); NZ_FIELD(DwordNode,Prev,8); NZ_FIELD(DwordNode,Id,0x10); static_assert(sizeof(DwordNode)==0x18);
NZ_FIELD(DwordList,Head,0); NZ_FIELD(DwordList,Size,8); NZ_FIELD(DwordListPair,Key,0); NZ_FIELD(DwordListPair,Values,8);
NZ_FIELD(ListTableOwner,Entries,0x48);
DwordNode* New_Dword_Head() {
    auto* head=static_cast<DwordNode*>(game_stl::Game_New(0x18)); head->Next=head; head->Prev=head; return head;
}
void Destroy_Dword_List(DwordNode* head) {
    head->Prev->Next=nullptr;
    for(auto* n=head->Next;n;) { auto* next=n->Next; game_stl::Game_Delete(n,0x18); n=next; }
    game_stl::Game_Delete(head,0x18);
}
// Tree node layout from the successor walks (+0x19 sentinel, +0x1c player ID).
struct PlayerNode {
    PlayerNode* Left; PlayerNode* Parent; PlayerNode* Right;
    std::uint8_t Color, Nil, Pad[2]; std::int32_t Id;
};
struct PlayerTree { PlayerNode* Head; std::uint64_t Size; };
struct CreditOwner {
    std::uint8_t Pad00[0x84]; std::int32_t Mode; std::uint8_t Pad88[8]; PlayerTree Players;
    std::uint8_t Pada0[0x20]; float* Credits;
};
struct Player {
    std::uint8_t Pad00[0x4c]; std::int32_t Index; std::uint8_t Pad50[0x2c]; float Accumulated;
};
NZ_FIELD(PlayerNode,Left,0); NZ_FIELD(PlayerNode,Parent,8); NZ_FIELD(PlayerNode,Right,0x10);
NZ_FIELD(PlayerNode,Nil,0x19); NZ_FIELD(PlayerNode,Id,0x1c); static_assert(sizeof(PlayerNode)==0x20);
NZ_FIELD(PlayerTree,Head,0); NZ_FIELD(PlayerTree,Size,8);
NZ_FIELD(CreditOwner,Mode,0x84); NZ_FIELD(CreditOwner,Players,0x90); NZ_FIELD(CreditOwner,Credits,0xc0);
NZ_FIELD(Player,Index,0x4c); NZ_FIELD(Player,Accumulated,0x7c);
PlayerNode* Successor(PlayerNode* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; return n; }
    auto* p=n->Parent;
    while(!p->Nil && n==p->Right) { n=p; p=p->Parent; }
    return p;
}
// Effect balances: 24-byte records and a filter mask on the object.
struct Balance { std::uint64_t Key; double Amount; std::uint8_t Kind,Pad[7]; };
struct BalanceObject { std::uint8_t Pad00[0x960]; std::int32_t Count; std::uint8_t Pad964[0xce4]; std::uint64_t Mask; };
NZ_FIELD(Balance,Key,0); NZ_FIELD(Balance,Amount,8); NZ_FIELD(Balance,Kind,0x10); static_assert(sizeof(Balance)==0x18);
NZ_FIELD(BalanceObject,Count,0x960); NZ_FIELD(BalanceObject,Mask,0x1648);
struct Point { float X,Y,Z; };
NZ_FIELD(Point,X,0); NZ_FIELD(Point,Y,4); NZ_FIELD(Point,Z,8);
// Original frame reserves 0x10 then 0x18 bytes for the two Euler outputs.
struct Euler16 { Point Angles; std::uint8_t Pad[4]; };
struct Euler24 { Point Angles; std::uint8_t Pad[12]; };
NZ_FIELD(Euler16,Angles,0); NZ_FIELD(Euler24,Angles,0);
struct TurningObject {
    std::uint8_t Pad00[0xc4]; float X,Y; std::uint8_t Padcc[0x24]; float TurnScale,TurnRate;
    std::uint8_t Padf8[0xa4]; float Radius;
};
NZ_FIELD(TurningObject,X,0xc4); NZ_FIELD(TurningObject,Y,0xc8);
NZ_FIELD(TurningObject,TurnScale,0xf0); NZ_FIELD(TurningObject,TurnRate,0xf4); NZ_FIELD(TurningObject,Radius,0x19c);
float Sqrt(float x) { return foundation::Square_Root(x); }
float Negate(float x) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x)^0x80000000u); }
float Absolute(float x) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x)&0x7fffffffu); }
// 1408007dc pi, 1408007d4 two, 1408007f4 360, all immutable .rdata.
constexpr float Radians=(3.1415927410125732f*2.0f)/360.0f;
struct MovementType { std::uint8_t Pad00[0x384]; float Acceleration; std::uint8_t Pad388[0x10]; float Damping; };
struct MovementObject { std::uint8_t Pad00[0x88]; float Pitch,Yaw; std::uint8_t Pad90[0x208]; MovementType* Type; };
struct Steering { std::uint8_t Pad00[0x14]; Point Velocity; std::uint8_t Pad20[0x34]; float Thrust,Correction; };
NZ_FIELD(MovementType,Acceleration,0x384); NZ_FIELD(MovementType,Damping,0x398);
NZ_FIELD(MovementObject,Pitch,0x88); NZ_FIELD(MovementObject,Yaw,0x8c); NZ_FIELD(MovementObject,Type,0x298);
NZ_FIELD(Steering,Velocity,0x14); NZ_FIELD(Steering,Thrust,0x54); NZ_FIELD(Steering,Correction,0x58);
float Correct_Component(float current,float target,float correction) {
    // MINSS/MAXSS select their second operand for unordered inputs.
    if(current>=0.0f && current>target) {
        const float difference=current-target; return current-(correction<difference?correction:difference);
    }
    if(current<0.0f && target>current) {
        const float difference=current-target; return current-(correction>difference?correction:difference);
    }
    return current;
}
}
namespace leaf {
std::uint32_t Load_Dword_List_Entry_NZ(void* self,void* stream) {
    auto* in=static_cast<ChunkReaderClass*>(stream); std::uint32_t key=0;
    DwordList list{New_Dword_Head(),0}; std::uint8_t ok=1; bool keySeen=false, listSeen=false;
    bool opened=in->Open_Chunk();
    if(opened) {
        do {
            const auto chunk=in->Cur_Chunk_Id();
            if(chunk==8) {
                while(in->Open_Micro_Chunk()) {
                    if(in->Cur_Micro_Chunk_Id()==0x23) in->Read(&key,4,nullptr); else ok=0;
                    in->Close_Micro_Chunk();
                }
                keySeen=true;
            } else if(chunk==9) {
                while(in->Open_Micro_Chunk()) {
                    std::uint32_t id=0x3fffff; ok&=static_cast<std::uint8_t>(in->Read(&id,4,nullptr));
                    if(list.Size==0xaaaaaaaaaaaaaaaull) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
                    auto* node=static_cast<DwordNode*>(game_stl::Game_New(0x18)); ++list.Size;
                    node->Id=id; auto* previous=list.Head->Prev;
                    node->Next=list.Head; node->Prev=previous; list.Head->Prev=node; previous->Next=node;
                    in->Close_Micro_Chunk();
                }
                listSeen=true;
            } else ok=0;
            in->Close_Chunk();
        } while(in->Open_Chunk());
        if(keySeen && listSeen) {
            if(ok) {
                // Build the copied chain before allocating its sentinel, preserving call order.
                DwordNode* first=nullptr; DwordNode* last=nullptr; std::uint64_t count=0;
                for(auto* n=list.Head->Next;n!=list.Head;n=n->Next) {
                    auto* copy=static_cast<DwordNode*>(game_stl::Game_New(0x18)); ++count; copy->Id=n->Id;
                    if(last) { last->Next=copy; copy->Prev=last; } else first=copy;
                    last=copy;
                }
                auto* head=static_cast<DwordNode*>(game_stl::Game_New(0x18));
                if(!count) { head->Next=head; head->Prev=head; }
                else { head->Next=first; head->Prev=last; first->Prev=head; last->Next=head; }
                DwordListPair pair; pair.Key=key; pair.Values={head,count};
                Result result; Insert_Dword_List_Move_NN(&static_cast<ListTableOwner*>(self)->Entries,&result,&pair);
                Destroy_Dword_List(pair.Values.Head);
            }
        } else ok=0;
    } else ok=0;
    Destroy_Dword_List(list.Head); return ok;
}
REIMPL_REPLACE(0x14055ee30,leaf::Load_Dword_List_Entry_NZ);
void Add_Player_Credits_By_Mode_NZ(void* self,float amount) {
    auto* owner=static_cast<CreditOwner*>(self);
    const auto mode=owner->Mode;
    if(mode==1) { Distribute_Player_Credits_NN(self,amount); return; }
    if(mode!=0 && mode!=2) return;
    if(mode==0) amount=amount/Unsigned_Float(owner->Players.Size);
    auto* node=owner->Players.Head->Left;
    while(node!=owner->Players.Head) {
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),node->Id));
        if(!player) {
            auto* next=Successor(node); void* removed=Extract_Tree_Node_LH(&owner->Players,node);
            game_stl::Game_Delete(removed,0x20); node=next;
        } else {
            owner->Credits[player->Index]=amount+owner->Credits[player->Index];
            player->Accumulated=amount+player->Accumulated; Player_Add_Credits_NF(player,amount,0);
            node=Successor(node);
        }
    }
}
REIMPL_REPLACE(0x140694ba0,leaf::Add_Player_Credits_By_Mode_NZ);
void Consume_Effect_Balance_NZ(void*,float* amount,void* object,void* balances,std::int32_t index,void* weights,std::int32_t type) {
    if(!object) return;
    auto* filter=static_cast<BalanceObject*>(object); auto* records=static_cast<game_stl::Vector<Balance>*>(balances);
    auto mask=filter->Mask; float original;
    if(mask) {
        auto bit=Popcount64_Swar((mask-1)^mask)-1; original=*amount; float maximum=0;
        if(bit>=0) {
            // First data pointer load is retained throughout this inlined bit walk.
            auto* data=*static_cast<float**>(weights);
            do {
                const float value=data[bit]; if(value>maximum) maximum=value+1.0f;
                mask&=~(std::uint64_t{1}<<(bit&63));
                if(!mask) break;
                bit=static_cast<std::int32_t>(std::popcount((mask-1)^mask))-1;
            } while(bit>=0);
            if(maximum!=0.0f) *amount=maximum*original;
        }
    } else original=*amount;
    if(index<=0) {
        const std::uint8_t kind=static_cast<std::uint8_t>(filter->Count>0 || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(object),0x5b,-1));
        auto* data=records->First; const auto count=static_cast<std::uint64_t>(records->Last-data);
        for(std::uint32_t i=0;i<count;++i) if(!data[i].Key && data[i].Kind==kind) { data[i].Amount-=static_cast<double>(*amount); break; }
        *amount=0.0f;
    } else {
        float factor=static_cast<float>(Average_Effect_Values_LA(object,nullptr,records->First[index].Key));
        auto* data=records->First;
        if(data[index].Kind && type!=-1) { factor=factor*static_cast<float>(Nested_Type_Weight_KT(object,type)); data=records->First; }
        factor=factor**amount; *amount=factor;
        const float available=static_cast<float>(data[index].Amount);
        const float used=available<factor?available:factor;
        *amount=(1.0f-used/factor)*original; data[index].Amount-=static_cast<double>(used);
        const auto count=static_cast<std::uint64_t>(records->Last-data);
        for(std::uint32_t i=0;i<count;++i) if(!data[i].Key && data[i].Kind==data[index].Kind) { data[i].Amount-=static_cast<double>(used+*amount); return; }
    }
}
REIMPL_REPLACE(0x14060ad90,leaf::Consume_Effect_Balance_NZ);
bool Compute_Turn_Tangent_NZ(void* self,const float* position,float heading,float* result,float* facing,float* duration) {
    auto* object=static_cast<TurningObject*>(self); const float x=object->X,y=object->Y;
    float dx=x-position[0],dy=y-position[1]; float length=Sqrt(dx*dx+dy*dy);
    if(length>0.0f) { const float inverse=1.0f/length; dx=dx*inverse; dy=inverse*dy; }
    const float radians=Radians*heading;
    const auto exponent=std::bit_cast<std::uint32_t>(radians)&0x7f800000u;
    const float sine=exponent>0x1d000000u?foundation::Sine(radians):radians;
    const float cosine=exponent>0x1d000000u?foundation::Cosine(radians):1.0f;
    const float radius=object->Radius;
    // SETA after COMISS(0,cross): unordered takes the additive path.
    const bool negative=0.0f>dy*cosine-dx*sine;
    const float offsetX=Negate(sine)*radius,offsetY=cosine*radius;
    float tx,ty;
    if(negative) { tx=position[0]-offsetX; ty=position[1]-offsetY; }
    else { ty=offsetY+position[1]; tx=position[0]+offsetX; }
    length=Sqrt((tx-x)*(tx-x)+(ty-y)*(ty-y));
    if(radius>=length) return false; // unordered follows the tangent path
    float angle=1.5707963705062866f-foundation::Arc_Cosine(radius/length);
    if(0.0f>angle) angle=0.0f; else angle=1.5707963705062866f<angle?1.5707963705062866f:angle;
    float direction[2]={tx-x,ty-y}; const float norm=Sqrt(direction[0]*direction[0]+direction[1]*direction[1]);
    if(norm>0.0f) { const float inverse=1.0f/norm; direction[0]=direction[0]*inverse; direction[1]=inverse*direction[1]; }
    if(negative) angle=Negate(angle);
    Rotate_Vec2_By_Angle_KS_Entry(direction,angle);
    Point reverse{Negate(direction[0]),Negate(direction[1]),0}; Point zero{0,0,0}; Euler16 euler;
    Direction_To_Euler_BV(&euler,&zero,&reverse); *facing=euler.Angles.Z;
    const float distance=Sqrt(length*length-radius*radius);
    result[2]=0.0f; result[1]=direction[1]*distance+y; result[0]=x+direction[0]*distance; result[2]=position[2];
    zero={0,0,heading}; Euler24 difference;
    Subtract_Euler_Once_CE(&euler.Angles.X,&difference.Angles.X,&zero.X);
    const float delta=::Wrap_Degrees_180(difference.Angles.Z);
    *duration=(Absolute(delta)*object->TurnScale)/object->TurnRate; return true;
}
REIMPL_REPLACE(0x1405997a0,leaf::Compute_Turn_Tangent_NZ);
void Apply_Thrust_And_Damping_NZ(void*,void* object,void* state) {
    auto* moving=static_cast<MovementObject*>(object); auto* type=moving->Type; if(!type) return;
    const float maximum=collision::Collision_Type_Speed(type,object); auto* steering=static_cast<Steering*>(state);
    if(steering->Thrust!=0.0f) {
        Point acceleration{type->Acceleration*steering->Thrust,0,0};
        const float yaw=moving->Yaw;
        Rotate_Float_Pair_By_Angle_Approx_MD_Entry(&acceleration.X,Radians*moving->Pitch);
        Rotate_Vec2_By_Angle_KS_Entry(&acceleration.X,Radians*yaw);
        float x=acceleration.X+steering->Velocity.X,y=acceleration.Y+steering->Velocity.Y,z=acceleration.Z+steering->Velocity.Z;
        steering->Velocity.Y=y; steering->Velocity.X=x; steering->Velocity.Z=z;
        const float speed=Sqrt(x*x+y*y+z*z);
        if(speed*speed>maximum*maximum) {
            const float ratio=(maximum*maximum)/(speed*speed);
            steering->Velocity.Y=y*ratio; steering->Velocity.Z=z*ratio; steering->Velocity.X=x*ratio;
        }
        if(steering->Correction>0.0f) {
            x=steering->Velocity.X; y=steering->Velocity.Y; z=steering->Velocity.Z;
            const float magnitude=Sqrt(x*x+y*y+z*z);
            if(magnitude!=0.0f) { x=x/magnitude; y=y/magnitude; z=z/magnitude; }
            float ax=acceleration.X,ay=acceleration.Y,az=acceleration.Z;
            const float norm=Sqrt(ay*ay+ax*ax+az*az);
            if(norm>0.0f) { const float inverse=1.0f/norm; ax=ax*inverse; ay=ay*inverse; az=az*inverse; }
            // 1408754bc = 1.0f, multiplied at run time before applying correction.
            const float strength=1.0f*steering->Correction;
            const float cx=(x-ax)*strength,cy=(y-ay)*strength,cz=(z-az)*strength;
            const float vx=steering->Velocity.X,vy=steering->Velocity.Y,vz=steering->Velocity.Z;
            const float targetZ=magnitude*az,targetY=magnitude*ay,targetX=magnitude*ax;
            const float nx=Correct_Component(vx,targetX,cx),ny=Correct_Component(vy,targetY,cy),nz=Correct_Component(vz,targetZ,cz);
            steering->Velocity.X=nx; steering->Velocity.Y=ny; steering->Velocity.Z=nz;
        }
    }
    const float damping=type->Damping;
    const float y=damping*steering->Velocity.Y,z=damping*steering->Velocity.Z,x=damping*steering->Velocity.X;
    steering->Velocity.Y=y; steering->Velocity.Z=z; steering->Velocity.X=x;
}
REIMPL_REPLACE(0x1406224b0,leaf::Apply_Thrust_And_Damping_NZ);
}

namespace {
// Story traversal uses a sentinel embedded at +8, next at +8 in each node.
struct UnitType { std::uint8_t Pad00[0xf8]; String Name; };
struct Unit { std::uint8_t Pad00[0x40]; std::int32_t Owner; std::uint8_t Pad44[0x23c]; UnitType* Type; };
struct UnitNode { UnitNode* Prev; UnitNode* Next; std::uint64_t Unknown10; Unit* Object; };
struct UnitList { std::uint64_t Unknown00; UnitNode Head; };
struct StoryReceiver { std::uint8_t Pad00[0x660]; std::uint8_t Active; };
struct StoryNode { StoryNode* Next; StoryNode* Prev; std::uint64_t Unknown10; StoryReceiver* Receiver; };
struct DelayedEvent { std::uint32_t Event,Pad04; void* Player; void* First; void* Second; String Text; };
struct StoryOwner {
    std::uint8_t Pad00[0x40]; void* Mode; std::uint8_t Pad48[0x20]; StoryNode* Receivers;
    std::uint8_t Pad70[0x30]; DynamicVectorClass<DelayedEvent*> Delayed;
};
NZ_FIELD(UnitType,Name,0xf8); NZ_FIELD(Unit,Owner,0x40); NZ_FIELD(Unit,Type,0x280);
NZ_FIELD(UnitNode,Next,8); NZ_FIELD(UnitNode,Object,0x18); NZ_FIELD(UnitList,Head,8);
NZ_FIELD(StoryReceiver,Active,0x660); NZ_FIELD(StoryNode,Next,0); NZ_FIELD(StoryNode,Receiver,0x18);
NZ_FIELD(DelayedEvent,Event,0); NZ_FIELD(DelayedEvent,Player,8); NZ_FIELD(DelayedEvent,First,0x10);
NZ_FIELD(DelayedEvent,Second,0x18); NZ_FIELD(DelayedEvent,Text,0x20); static_assert(sizeof(DelayedEvent)==0x40);
NZ_FIELD(StoryOwner,Mode,0x40); NZ_FIELD(StoryOwner,Receivers,0x68); NZ_FIELD(StoryOwner,Delayed,0xa0);
}
namespace leaf {
void Post_Unit_Moved_Events_NZ(void* self,void* units,const void* position) {
    auto* owner=static_cast<StoryOwner*>(self); auto* list=static_cast<UnitList*>(units);
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        auto* unit=node->Object;
        const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        // Original's null-object fallbacks are literal addresses, not image globals.
        auto* player=unit?&unit->Owner:reinterpret_cast<std::int32_t*>(0x58);
        if(*player!=current) continue;
        auto** type=unit?&unit->Type:reinterpret_cast<UnitType**>(0x298);
        auto& source=(*type)->Name; const char* data=source.c_str(); const auto size=source.Size;
        String name; name.Pointer=nullptr; name.Size=0; name.Capacity=0;
        if(size<16) { std::memcpy(name.Buffer,data,16); name.Capacity=15; }
        else {
            auto capacity=size|15ull; if(capacity>0x7fffffffffffffffull) capacity=0x7fffffffffffffffull;
            name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
            std::memmove(name.Pointer,data,size+1); name.Capacity=capacity;
        }
        name.Size=size;
        Log_Format_JL("TUTORIAL - Unit %s moved\015\012",name.c_str());
        Point point; std::memcpy(&point,position,12);
        engine::story::Post(owner,0x25,nullptr,&name,&point);
        // The original retains the delayed event's pointers to these stack locals.
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    }
}
REIMPL_REPLACE(0x14032ea20,leaf::Post_Unit_Moved_Events_NZ);
}
