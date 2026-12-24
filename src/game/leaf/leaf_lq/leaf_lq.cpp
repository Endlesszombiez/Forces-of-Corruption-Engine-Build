#include <memory>
#include <cmath>
#include "game/lua/script/named_pool.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/matrix2.hpp"
// Ready group lq. Original names unknown; names describe recovered operations.
#include "leaf_api_lq.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/anim/animation_math.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <emmintrin.h>
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string*);
namespace {
using game_stl::String;
using game_stl::List;
using game_stl::ListNode;
// MSVC unordered container, verified by all six insertion routines.
struct Links { Links* Next; Links* Prev; };
struct Bucket { Links* First; Links* Last; };
struct HashTable {
    std::uint8_t Comparator; std::uint8_t Pad01[3]; float MaxLoad;
    Links* Head; std::uint64_t Size; game_stl::Vector<Bucket> Buckets;
    std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(offsetof(Links,Next)==0 && offsetof(Links,Prev)==8);
static_assert(offsetof(Bucket,First)==0 && offsetof(Bucket,Last)==8);
static_assert(offsetof(HashTable,Comparator)==0 && offsetof(HashTable,MaxLoad)==4);
static_assert(offsetof(HashTable,Head)==8 && offsetof(HashTable,Size)==0x10);
static_assert(offsetof(HashTable,Buckets)==0x18 && offsetof(HashTable,Mask)==0x30);
static_assert(offsetof(HashTable,BucketCount)==0x38 && sizeof(HashTable)==0x40);
struct PairKey { std::uint32_t First, Second; };
struct PairNode : Links { PairKey Key; std::uint64_t Value; };
struct IntValue { std::int32_t Key; std::uint32_t Pad04; game_stl::Vector<void*> Values; };
struct IntNode : Links { IntValue Value; };
struct StringNode : Links { String Key; std::uint64_t Value; };
struct StringListValue { String Key; List Items; };
struct StringListNode : Links { StringListValue Value; };
struct TextNode : Links { String Key; std::uint8_t Remaining[0x58]; };
struct InsertResult { Links* Node; std::uint8_t Inserted; };
struct Position { Links* Before; Links* Found; };
static_assert(offsetof(PairKey,First)==0 && offsetof(PairKey,Second)==4);
static_assert(offsetof(PairNode,Key)==0x10 && offsetof(PairNode,Value)==0x18 && sizeof(PairNode)==0x20);
static_assert(offsetof(IntValue,Key)==0 && offsetof(IntValue,Values)==8);
static_assert(offsetof(IntNode,Value)==0x10 && sizeof(IntNode)==0x30);
static_assert(offsetof(StringNode,Key)==0x10 && offsetof(StringNode,Value)==0x30 && sizeof(StringNode)==0x38);
static_assert(offsetof(StringListValue,Key)==0 && offsetof(StringListValue,Items)==0x20);
static_assert(offsetof(StringListNode,Value)==0x10 && sizeof(StringListNode)==0x40);
static_assert(offsetof(TextNode,Key)==0x10 && sizeof(TextNode)==0x88);
static_assert(offsetof(InsertResult,Node)==0 && offsetof(InsertResult,Inserted)==8);
static_assert(offsetof(Position,Before)==0 && offsetof(Position,Found)==8);
float Unsigned_Float(std::uint64_t value) {
    if(static_cast<std::int64_t>(value)>=0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
std::uint64_t Growth(HashTable* table) {
    float count=std::ceil(Unsigned_Float(table->Size+1)/table->MaxLoad);
    // .rdata 0x140800808 = 2^63; retain CVTTSS2SI's indefinite result.
    const float boundary=9223372036854775808.0f;
    std::uint64_t high=0;
    if(count>=boundary) { count=count-boundary; if(count<boundary) high=0x8000000000000000ull; }
    auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(count)))+high;
    if(needed<8) needed=8;
    auto buckets=table->BucketCount;
    if(buckets<needed) { if(buckets<512) buckets*=8; if(buckets<needed || table->BucketCount>=512) buckets=needed; }
    return buckets;
}
bool Needs_Growth(HashTable* t) { return Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->MaxLoad; }
[[noreturn]] void Too_Long() { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
void Link(HashTable* t, Links* before, Links* node, std::uint64_t hash) {
    auto* previous=before->Prev;
    ++t->Size;
    node->Next=before; node->Prev=previous; previous->Next=node; before->Prev=node;
    auto& b=t->Buckets.First[hash&t->Mask];
    if(b.First==t->Head) { b.First=node; b.Last=node; }
    else if(b.First==before) b.First=node;
    else if(b.Last==previous) b.Last=node;
}
void* Result(void* output, Links* node, bool inserted) {
    auto* out=static_cast<InsertResult*>(output); out->Node=node; out->Inserted=inserted?1:0; return output;
}
std::uint64_t Integer_Hash(std::int32_t key) {
    const std::uint32_t x=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;
    auto result=static_cast<std::int32_t>((x%127773)*16807)-static_cast<std::int32_t>((x/127773)*2836);
    if(result<0) result+=0x7fffffff;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(result));
}
Position Locate_Integer(HashTable* t,std::uint64_t hash,std::int32_t key) {
    const auto b=t->Buckets.First[hash&t->Mask]; auto* candidate=b.Last; Position p{t->Head,nullptr};
    if(candidate!=t->Head) {
        while(key<static_cast<IntNode*>(candidate)->Value.Key) {
            if(candidate==b.First) { p.Before=candidate; return p; }
            candidate=candidate->Prev;
        }
        p.Before=candidate->Next;
        if(key<=static_cast<IntNode*>(candidate)->Value.Key) p.Found=candidate;
    }
    return p;
}
bool Pair_Less(PairKey a,PairKey b) { return a.First<b.First || (a.First==b.First && a.Second<b.Second); }
Position Locate_Pair(HashTable* t,std::uint64_t hash,PairKey key) {
    const auto b=t->Buckets.First[hash&t->Mask]; auto* n=b.Last; Position p{t->Head,nullptr};
    if(n!=t->Head) {
        while(Pair_Less(key,static_cast<PairNode*>(n)->Key)) {
            if(n==b.First) { p.Before=n; return p; } n=n->Prev;
        }
        p.Before=n->Next;
        if(!Pair_Less(static_cast<PairNode*>(n)->Key,key)) p.Found=n;
    }
    return p;
}
std::uint64_t String_Hash(void* table,const void* key) {
    return static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(table),static_cast<const std::string*>(key)));
}
void Splice(Links* node,Links* next,Links* before) {
    auto* oldPrevious=node->Prev; oldPrevious->Next=next;
    auto* last=next->Prev; last->Next=before;
    auto* previous=before->Prev; previous->Next=node;
    before->Prev=last; next->Prev=oldPrevious; node->Prev=previous;
}
// Fixed records in non-polymorphic managers. Padding is not initialized.
#pragma pack(push, 4)
struct Record64 {
    std::uint64_t Handle; std::uint16_t Flags; std::uint8_t Active, Pad0b;
    std::uint64_t Values[4]; std::uint8_t Enabled; std::uint8_t Pad2d[3];
    std::uint32_t Count; std::uint8_t Pad34[4]; std::uint64_t Tail;
};
struct Record80 {
    std::uint64_t Handle; std::uint16_t Flags; std::uint8_t Active, Pad0b;
    std::uint64_t Values[6]; std::uint8_t Enabled; std::uint8_t Pad3d[3];
    std::uint32_t Count; std::uint8_t Pad44[4]; std::uint64_t Tail;
};
struct Block16 {
    std::uint64_t Handle; std::uint8_t Active; std::uint8_t Pad09[3];
    std::uint64_t State; std::uint64_t InvalidA,InvalidB; std::uint8_t Pad24[4];
    Record64 Records[16];
};
struct BlockManager {
    std::uint64_t Handle; std::uint8_t Active; std::uint8_t Pad09[3];
    std::uint64_t State; std::uint32_t Count; std::uint64_t Invalid;
    Record80 Records[32]; std::uint64_t Limit;
    HashTable TextTable,PairTable; std::uint32_t FinalCount;
};
#pragma pack(pop)
static_assert(offsetof(Record64,Handle)==0 && offsetof(Record64,Flags)==8 && offsetof(Record64,Active)==0xa);
static_assert(offsetof(Record64,Values)==0xc && offsetof(Record64,Enabled)==0x2c);
static_assert(offsetof(Record64,Count)==0x30 && offsetof(Record64,Tail)==0x38 && sizeof(Record64)==0x40);
static_assert(offsetof(Record80,Handle)==0 && offsetof(Record80,Flags)==8 && offsetof(Record80,Active)==0xa);
static_assert(offsetof(Record80,Values)==0xc && offsetof(Record80,Enabled)==0x3c);
static_assert(offsetof(Record80,Count)==0x40 && offsetof(Record80,Tail)==0x48 && sizeof(Record80)==0x50);
static_assert(offsetof(Block16,Handle)==0 && offsetof(Block16,Active)==8 && offsetof(Block16,State)==0xc);
static_assert(offsetof(Block16,InvalidA)==0x14 && offsetof(Block16,InvalidB)==0x1c && offsetof(Block16,Records)==0x28);
static_assert(offsetof(BlockManager,Handle)==0 && offsetof(BlockManager,Active)==8 && offsetof(BlockManager,State)==0xc);
static_assert(offsetof(BlockManager,Count)==0x14 && offsetof(BlockManager,Invalid)==0x18 && offsetof(BlockManager,Records)==0x20);
static_assert(offsetof(BlockManager,Limit)==0xa20 && offsetof(BlockManager,TextTable)==0xa28);
static_assert(offsetof(BlockManager,PairTable)==0xa68 && offsetof(BlockManager,FinalCount)==0xaa8);
template<class R> void Reset_Record(R& r) {
    r.Handle=0; r.Flags=0; r.Active=0;
    for(auto& value:r.Values) value=0;
    r.Enabled=0; r.Count=0; r.Tail=0;
}
void Construct_Table(HashTable& t,std::uint64_t nodeSize) {
    t.MaxLoad=0; t.Comparator=0; t.Head=nullptr; t.Size=0;
    auto* head=static_cast<Links*>(game_stl::Game_New(nodeSize)); head->Next=head; head->Prev=head; t.Head=head;
    t.Buckets.First=nullptr; t.Buckets.Last=nullptr; t.Buckets.End=nullptr;
    t.Mask=7; t.BucketCount=8; t.MaxLoad=1.0f;
    leaf::Assign_Qword_Storage_KO(&t.Buckets,16,reinterpret_cast<std::uint64_t>(t.Head));
}
struct FloatObject { std::uint8_t Pad00[0x28]; float Key; };
static_assert(offsetof(FloatObject,Key)==0x28);
struct PointerPartition { FloatObject** First; FloatObject** Last; };
static_assert(offsetof(PointerPartition,First)==0 && offsetof(PointerPartition,Last)==8);
struct Frustum {
    float Transform[3][4]; float Planes[6][4]; float Corners[8][3]; float Center[3]; float Extent[3];
};
static_assert(offsetof(Frustum,Transform)==0 && offsetof(Frustum,Planes)==0x30);
static_assert(offsetof(Frustum,Corners)==0x90 && offsetof(Frustum,Center)==0xf0 && offsetof(Frustum,Extent)==0xfc);
float Sse_Min(float a,float b) { return a<b?a:b; }
float Sse_Max(float a,float b) { return a>b?a:b; }
} // namespace
namespace leaf {
void* Insert_Pair_Pointer_LQ(void* self,void* output,const void* key) {
    auto* t=static_cast<HashTable*>(self); const auto k=*static_cast<const PairKey*>(key);
    const auto hash=(std::uint64_t(k.First)^0xdeadbeef)+(std::uint64_t(k.Second)^0xdeadbeef);
    auto p=Locate_Pair(t,hash,k); if(p.Found) return Result(output,p.Found,false);
    if(t->Size==0x7ffffffffffffffull) Too_Long();
    auto* node=static_cast<PairNode*>(game_stl::Game_New(0x20)); node->Key=*static_cast<const PairKey*>(key); node->Value=0;
    if(Needs_Growth(t)) { Rehash_Pair_Table_LH(self,Growth(t)); p=Locate_Pair(t,hash,node->Key); }
    Link(t,p.Before,node,hash); return Result(output,node,true);
}
REIMPL_REPLACE(0x14007a0e0,leaf::Insert_Pair_Pointer_LQ);
void Clear_Text_Record_Table_LQ(void* self) {
    auto* t=static_cast<HashTable*>(self); if(!t->Size) return;
    if(t->Size<(t->BucketCount>>3)) {
        auto* head=t->Head; auto* first=head->Next; if(first==head) return;
        auto* previous=first->Prev; auto* buckets=t->Buckets.First;
        auto& firstBucket=buckets[String_Hash(self,&static_cast<TextNode*>(first)->Key)&t->Mask];
        auto* oldFirst=firstBucket.First; auto* last=firstBucket.Last; auto* n=first;
        while(true) {
            auto* dead=n; n=dead->Next;
            Destroy_Text_Record_LL(&t->Head,&static_cast<TextNode*>(dead)->Key); game_stl::Game_Delete(dead,0x88); --t->Size;
            if(dead==last) {
                if(oldFirst==first) { firstBucket.First=head; firstBucket.Last=head; }
                else firstBucket.Last=previous;
                break;
            }
            if(n==head) { if(oldFirst==first) firstBucket.First=head; previous->Next=n; n->Prev=previous; return; }
        }
        while(n!=head) {
            auto& bucket=buckets[String_Hash(self,&static_cast<TextNode*>(n)->Key)&t->Mask]; auto* end=bucket.Last;
            while(true) {
                auto* dead=n; n=dead->Next;
                Destroy_Text_Record_LL(&t->Head,&static_cast<TextNode*>(dead)->Key); game_stl::Game_Delete(dead,0x88); --t->Size;
                if(dead==end) { bucket.First=head; bucket.Last=head; break; }
                if(n==head) { bucket.First=head; previous->Next=n; n->Prev=previous; return; }
            }
        }
        previous->Next=n; n->Prev=previous;
    } else {
        t->Head->Prev->Next=nullptr; auto* n=t->Head->Next;
        while(n) { auto* next=n->Next; Destroy_Text_Record_LL(&t->Head,&static_cast<TextNode*>(n)->Key); game_stl::Game_Delete(n,0x88); n=next; }
        t->Head->Next=t->Head; t->Head->Prev=t->Head; t->Size=0;
        auto* first=reinterpret_cast<Links**>(t->Buckets.First); auto* last=reinterpret_cast<Links**>(t->Buckets.Last);
        auto count=(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first)+7)>>3;
        if(last<first) count=0;
        auto* head=t->Head; while(count--) *first++=head;
    }
}
REIMPL_REPLACE(0x1401c9760,leaf::Clear_Text_Record_Table_LQ);
void* Partition_Float_Pointers_LQ(void* output,void* first,void* last) {
    auto* begin=static_cast<FloatObject**>(first); auto* end=static_cast<FloatObject**>(last);
    auto* pivot=begin+(end-begin)/2; Choose_Float_Pivot_KW(begin,pivot,end-1);
    auto* equalEnd=pivot+1;
    while(begin<pivot) { if((*pivot)->Key>(*(pivot-1))->Key || (*(pivot-1))->Key>(*pivot)->Key) break; --pivot; }
    while(equalEnd<end) { if((*pivot)->Key>(*equalEnd)->Key || (*equalEnd)->Key>(*pivot)->Key) break; ++equalEnd; }
    auto* left=pivot; auto* right=equalEnd;
    for(;;) {
        // Unordered comparisons act like equality here, as in COMISS/JA.
        while(right<end) {
            if(!((*right)->Key>(*pivot)->Key)) {
                if((*pivot)->Key>(*right)->Key) break;
                if(equalEnd!=right) { auto* value=*equalEnd; *equalEnd=*right; *right=value; }
                ++equalEnd;
            }
            ++right;
        }
        while(begin<left) {
            auto* candidate=left-1;
            if(!((*pivot)->Key>(*candidate)->Key)) {
                if((*candidate)->Key>(*pivot)->Key) break;
                --pivot;
                if(pivot!=candidate) { auto* value=*pivot; *pivot=*candidate; *candidate=value; }
            }
            --left;
        }
        if(left==begin) {
            if(right==end) { auto* out=static_cast<PointerPartition*>(output); out->First=pivot; out->Last=equalEnd; return output; }
            if(equalEnd!=right) { auto* value=*pivot; *pivot=*equalEnd; *equalEnd=value; }
            ++equalEnd; auto* value=*pivot; *pivot=*right; ++pivot; *right=value; ++right;
        } else {
            --left;
            if(right==end) {
                --pivot;
                if(left==pivot) { --equalEnd; auto* value=*pivot; *pivot=*equalEnd; *equalEnd=value; }
                else { --equalEnd; auto* value=*left; *left=*pivot; *pivot=value; *pivot=*equalEnd; *equalEnd=value; }
            } else { auto* value=*right; *right=*left; *left=value; ++right; }
        }
    }
}
REIMPL_REPLACE(0x140210f60,leaf::Partition_Float_Pointers_LQ);
void Rehash_Fnv_String_Table_LQ(void* self,std::uint64_t requested) {
    if(requested>(std::uint64_t{1}<<59)) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800788)); __assume(0); }
    auto* t=static_cast<HashTable*>(self); auto* head=t->Head;
    const auto count=std::uint64_t{1}<<(std::bit_width((requested-1)|std::uint64_t{1})&63);
    Assign_Qword_Storage_KO(&t->Buckets,count*2,reinterpret_cast<std::uint64_t>(head)); t->Mask=count-1; t->BucketCount=count;
    auto* n=t->Head->Next;
    while(n!=head) {
        auto* node=static_cast<StringNode*>(n); auto* next=n->Next; const auto size=node->Key.Size;
        std::uint64_t hash=0xcbf29ce484222325ull;
        const auto* chars=reinterpret_cast<const std::uint8_t*>(node->Key.c_str());
        for(std::uint64_t i=0;i<size;++i) hash=(hash^chars[i])*0x100000001b3ull;
        auto& b=t->Buckets.First[hash&t->Mask];
        if(b.First==head) b.First=b.Last=n;
        else {
            auto* position=b.Last;
            auto equal=[&] { const auto& key=static_cast<StringNode*>(position)->Key; return size==key.Size && std::memcmp(node->Key.c_str(),key.c_str(),size)==0; };
            if(equal()) { position=position->Next; if(position!=n) Splice(n,next,position); b.Last=n; }
            else {
                bool found=false;
                while(position!=b.First) { position=position->Prev; if(equal()) { found=true; break; } }
                if(found) Splice(n,next,position->Next);
                else { Splice(n,next,position); b.First=n; }
            }
        }
        n=next;
    }
}
REIMPL_REPLACE(0x1402157b0,leaf::Rehash_Fnv_String_Table_LQ);
void* Insert_Integer_Vector_Copy_LQ(void* self,void* output,const void* value) {
    return engine::signals::Insert_Deferred_Copy(self,output,value);
}
REIMPL_REPLACE(0x140221d20,leaf::Insert_Integer_Vector_Copy_LQ);
std::uint64_t Reset_Sixteen_Record_Block_LQ(void* self) {
    auto* b=static_cast<Block16*>(self); b->InvalidA=~std::uint64_t{0}; b->Handle=0; b->Active=0; b->State=0; b->InvalidB=~std::uint64_t{0};
    for(auto& r:b->Records) Reset_Record(r);
    return 0;
}
REIMPL_REPLACE(0x140228d40,leaf::Reset_Sixteen_Record_Block_LQ);

void* Insert_String_Zero_LQ(void* self,void* output,const void* key) {
    auto* t=static_cast<HashTable*>(self); const auto hash=String_Hash(self,key); Position p;
    Find_String_Hash_Position_KO(self,&p,key,hash); if(p.Found) return Result(output,p.Found,false);
    if(t->Size==0x492492492492492ull) Too_Long();
    auto* node=static_cast<StringNode*>(game_stl::Game_New(0x38));game_stl::Construct_Empty(&node->Key);
    std::unique_ptr<StringNode,void(*)(StringNode*)> pending(node,[](StringNode* n){game_stl::Tidy(&n->Key);game_stl::Game_Delete(n,0x38);});
    Copy_String_Construct(&node->Key,key); node->Value=0;
    if(Needs_Growth(t)) { Rehash_String_Nodes_KV(self,Growth(t)); p=*static_cast<Position*>(Find_String_Hash_Position_KO(self,&p,&node->Key,hash)); }
    Link(t,p.Before,node,hash);pending.release(); return Result(output,node,true);
}
REIMPL_REPLACE(0x14022b1c0,leaf::Insert_String_Zero_LQ);
void* Insert_Integer_Vector_Move_LQ(void* self,void* output,void* value) {
    return engine::signals::Insert_Deferred_Move(self,output,value);
}
REIMPL_REPLACE(0x140241260,leaf::Insert_Integer_Vector_Move_LQ);
void* Insert_String_List_Move_LQ(void* self,void* output,void* value) {
    return engine::lua::Insert_Script_Pool_Group_Move(self,output,value);
}
REIMPL_REPLACE(0x1402420f0,leaf::Insert_String_List_Move_LQ);
std::uint32_t Build_Vector_Rotation_LQ(float* output,const float* from,const float* to) {
    const float x=to[2]*from[1]-from[2]*to[1];
    const float y=-(from[0]*to[2]-from[2]*to[0]);
    const float z=from[0]*to[1]-to[0]*from[1];
    const float dot=(from[0]*to[0]+from[1]*to[1])+from[2]*to[2];
    const float scale=(1.0f-dot)/((y*y+x*x)+z*z);
    // Constants at 0x140815de4 (epsilon) and 0x1408007dc (pi).
    if(0.0001f>std::fabs(dot-1.0f)) {
        output[0]=1; output[1]=0; output[2]=0; output[3]=0; output[4]=0;
        output[7]=0; output[8]=0; output[9]=0; output[5]=1; output[6]=0; output[10]=1; output[11]=0;
    } else if(0.0001f>std::fabs(dot+1.0f)) {
        const float a=from[2], b=from[0], c=from[1];
        const float ax=a*c-b*a, az=b*b-c*c, ay=-(a*b-c*from[2]);
        float axis[3]={ax,ay,az};
        const float length=foundation::Square_Root((ay*ay+ax*ax)+az*az);
        if(length>0) { const float inverse=1.0f/length; axis[0]=ax*inverse; axis[1]=ay*inverse; axis[2]=az*inverse; }
        return Build_Axis_Angle_Matrix_KW(output,axis,3.1415927410125732421875f);
    } else {
        output[3]=0; output[7]=0; output[11]=0;
        output[0]=(x*scale)*x+dot;
        output[1]=(x*scale)*y-z;
        output[2]=(x*scale)*z+y;
        output[5]=(y*scale)*y+dot;
        output[4]=(x*scale)*y+z;
        output[8]=(x*scale)*z-y;
        output[6]=(y*scale)*z-x;
        output[9]=(y*scale)*z+x;
        output[10]=(z*scale)*z+dot;
    }
    return 0;
}
REIMPL_REPLACE(0x14022dfb0,leaf::Build_Vector_Rotation_LQ);
float Compute_Discarded_Frustum_LQ(void*,const void* transform,const float* matrix) {
    float copied[16]; auto* m=static_cast<float*>(Copy_Record_Reset_Tail_Entry(copied,transform));
    float combined[4][4];
    // The source rows become columns of the product. Nothing is stored in rcx.
    for(int i=0;i<4;++i) {
        const float a=matrix[i*4],b=matrix[i*4+1],c=matrix[i*4+2],d=matrix[i*4+3];
        combined[i][0]=((m[4]*b+m[0]*a)+m[8]*c)+m[12]*d;
        combined[i][1]=((m[1]*a+m[5]*b)+m[9]*c)+m[13]*d;
        combined[i][2]=((m[6]*b+m[2]*a)+m[10]*c)+m[14]*d;
        combined[i][3]=((b*m[7]+a*m[3])+c*m[11])+d*m[15];
    }
    float planes[6][4];
    // The original normalizes six stack planes, discards them, and leaves the
    // last normalization's length in xmm0. Preserve those calls and that value.
    const int rows[6]={2,2,0,0,1,1};
    for(int i=0;i<6;++i) {
        const auto* r=combined[rows[i]]; const auto* w=combined[3];
        for(int j=0;j<3;++j) planes[i][j]=(i&1)?w[j]-r[j]:r[j]+w[j];
        planes[i][3]=-((i&1)?w[3]-r[3]:r[3]+w[3]);
        const float length=normalize_constraint_vector(planes[i]);
        if(i==5) return length;
        planes[i][3]=planes[i][3]/length;
    }
    __assume(0);
}
REIMPL_REPLACE(0x1402332d0,leaf::Compute_Discarded_Frustum_LQ);


float Associated_Legendre_LQ(std::uint32_t degree,std::uint32_t order,float x) {
    float previous=1.0f;
    if(static_cast<std::int32_t>(order)>0) {
        const float root=foundation::Square_Root((1.0f-x)*(x+1.0f));
        float odd=1.0f;
        // The assembly groups each (-odd * root) before multiplying the
        // accumulator, including its eightfold unrolled path.
        for(std::uint32_t i=0;i<order;++i) { const float factor=-odd*root; previous=previous*factor; odd=odd+2.0f; }
    }
    if(degree==order) return previous;
    float current=((static_cast<float>(static_cast<std::int32_t>(order))*2.0f+1.0f)*x)*previous;
    if(degree==order+1) return current;
    const auto start=order+2;
    float result=0;
    if(static_cast<std::int32_t>(start)<=static_cast<std::int32_t>(degree)) {
        auto i=start;
        do {
            const auto difference=i-order;
            const float a=(static_cast<float>(static_cast<std::int32_t>(i))*2.0f-1.0f)*x*current;
            const float b=(static_cast<float>(static_cast<std::int32_t>(difference+order*2))-1.0f)*previous;
            result=(a-b)/static_cast<float>(static_cast<std::int32_t>(difference));
            previous=current; current=result; ++i;
        } while(static_cast<std::int32_t>(i)<=static_cast<std::int32_t>(degree));
    }
    return result;
}
REIMPL_REPLACE(0x140235b80,leaf::Associated_Legendre_LQ);
void Invert_Matrix2_LQ(const float* input,float* output) {foundation::Invert_Matrix2(input,output);}
} // namespace leaf
