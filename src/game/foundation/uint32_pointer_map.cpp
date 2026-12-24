#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <emmintrin.h>

namespace {
using Map=foundation::UInt32PointerMap;
using Node=foundation::UInt32PointerNode;
using Bucket=foundation::UInt32PointerBucket;
struct Free { void operator()(void* p) const noexcept { foundation::Deallocate(p); } };
float Unsigned_Float(std::uint64_t value) {
    if (!(value>>63)) return static_cast<float>(static_cast<std::int64_t>(value));
    const auto half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
void Grow(Map* map,bool signed_keys);
void Rehash(Map* map,std::uint64_t requested,bool signed_keys);
bool Less(std::uint32_t a,std::uint32_t b,bool signed_keys) noexcept {
    return signed_keys?static_cast<std::int32_t>(a)<static_cast<std::int32_t>(b):a<b;
}
Node* Position(Map* map,std::uint32_t key,std::uint64_t hash,Node** found,bool signed_keys=false) noexcept {
    const auto& bucket=map->Buckets[hash&map->Mask];
    auto* node=bucket.Last;*found=nullptr;
    if(node==map->Head)return map->Head;
    while(Less(key,node->Key,signed_keys)){if(node==bucket.First)return node;node=node->Prev;}
    if(node->Key==key)*found=node;
    return node->Next;
}
void Splice_Before(Node* node,Node* next,Node* position) noexcept {
    Node* previous=node->Prev;previous->Next=next;
    Node* tail=next->Prev;tail->Next=position;
    Node* before=position->Prev;before->Next=node;
    position->Prev=tail;next->Prev=previous;node->Prev=before;
}
void* Insert(void* self,void* result,const void* source,bool copy_value,bool signed_keys=false) {
    auto* map=static_cast<Map*>(self);
    std::uint32_t key;std::memcpy(&key,source,4);
    const auto hash=foundation::UInt32_Map_Hash(key);
    Node* found;auto* before=Position(map,key,hash,&found,signed_keys);
    auto* out=static_cast<foundation::UInt32PointerResult*>(result);
    if(found){out->Node=found;out->Inserted=0;return result;}
    if(map->Count==std::numeric_limits<std::uint64_t>::max()/sizeof(Node))
        throw std::length_error("Unsigned map size exceeded");
    std::unique_ptr<Node,Free> owned(static_cast<Node*>(foundation::Allocate(sizeof(Node))));
    auto* node=owned.get();node->Key=key;node->Value=0;
    if(copy_value)std::memcpy(&node->Value,static_cast<const unsigned char*>(source)+8,8);
    if(Unsigned_Float(map->Count+1)/Unsigned_Float(map->BucketCount)>map->MaximumLoad){
        Grow(map,signed_keys);
        before=Position(map,key,hash,&found,signed_keys);
    }
    auto* previous=before->Prev;
    ++map->Count;node->Next=before;node->Prev=previous;previous->Next=node;before->Prev=node;
    auto& bucket=map->Buckets[hash&map->Mask];
    if(bucket.First==map->Head){bucket.First=node;bucket.Last=node;}
    else if(bucket.First==before)bucket.First=node;
    else if(bucket.Last==previous)bucket.Last=node;
    out->Node=owned.release();out->Inserted=1;return result;
}
}
namespace foundation {
std::uint64_t UInt32_Map_Hash(std::uint32_t key) noexcept {
    const auto n=(key^0xdeadbeefu)&0x7fffffffu;
    const auto reduced=static_cast<std::int32_t>((n%127773)*16807-(n/127773)*2836);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0?reduced+0x7fffffff:reduced));
}
void Initialize_UInt32_Pointer_Map(void* self) {
    auto* map=static_cast<Map*>(self);
    std::unique_ptr<Node,Free> head(static_cast<Node*>(Allocate(sizeof(Node))));
    std::unique_ptr<Bucket,Free> buckets(static_cast<Bucket*>(Allocate(8*sizeof(Bucket))));
    head->Next=head.get();head->Prev=head.get();
    for(int i=0;i<8;++i)buckets.get()[i]={head.get(),head.get()};
    *reinterpret_cast<std::uint8_t*>(&map->Policy)=0;map->MaximumLoad=1.0f;
    map->Head=head.release();map->Count=0;
    map->Buckets=buckets.release();map->BucketsEnd=map->Buckets+8;map->BucketsCapacity=map->BucketsEnd;
    map->Mask=7;map->BucketCount=8;
}
void Clear_UInt32_Pointer_Map(void* self) noexcept {
    auto* map=static_cast<Map*>(self);if(!map->Head)return;
    auto* node=map->Head->Next;
    while(node!=map->Head){auto* next=node->Next;Deallocate(node);node=next;}
    map->Head->Next=map->Head;map->Head->Prev=map->Head;map->Count=0;
    for(auto* b=map->Buckets;b!=map->BucketsEnd;++b)*b={map->Head,map->Head};
}
void Destroy_UInt32_Pointer_Map(void* self) noexcept {
    auto* map=static_cast<Map*>(self);Clear_UInt32_Pointer_Map(map);
    game_stl::Deallocate_Bytes(map->Buckets,static_cast<std::uint64_t>(map->BucketsEnd-map->Buckets)*sizeof(Bucket));Deallocate(map->Head);
    map->Head=nullptr;map->Buckets=map->BucketsEnd=map->BucketsCapacity=nullptr;map->Count=0;
}
UInt32PointerNode* Find_UInt32_Pointer_Map(UInt32PointerMap* map,std::uint32_t key) noexcept {
    if(!map->Count)return nullptr;
    Node* found;Position(map,key,UInt32_Map_Hash(key),&found);return found;
}
}
void* leaf::Insert_Unsigned_Default_Qword_NG(void* self,void* result,const void* key){return Insert(self,result,key,false);}
REIMPL_REPLACE(0x1402d3740,leaf::Insert_Unsigned_Default_Qword_NG);
void* leaf::Insert_Unsigned_Qword_NG(void* self,void* result,const void* value){return Insert(self,result,value,true);}
REIMPL_REPLACE(0x1402d39a0,leaf::Insert_Unsigned_Qword_NG);

namespace {
void Grow(Map* map,bool signed_keys) {
    if(!(map->MaximumLoad>0))throw std::length_error("Invalid unsigned map load factor");
    float value=std::ceil(Unsigned_Float(map->Count+1)/map->MaximumLoad);
    const float boundary=0x1p+63f;std::uint64_t high=0;
    if(value>=boundary){value-=boundary;if(!(value>=boundary))high=0x8000000000000000ull;}
    const auto converted=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value)))+high;
    const auto minimum=(std::max)(converted,std::uint64_t{8});auto count=map->BucketCount;
    if(count<minimum){count=count<0x200?count*8:minimum;if(count<minimum)count=minimum;}
    Rehash(map,count,signed_keys);
}
void Rehash(Map* map,std::uint64_t requested,bool signed_keys) {
    if(requested>(std::uint64_t{1}<<59))throw std::length_error("Unsigned map bucket count exceeded");
    const auto width=std::bit_width((requested-1)|1);
    const auto count=std::uint64_t{1}<<(width&63);
    auto* head=map->Head;
    const auto old_count=map->Buckets?static_cast<std::uint64_t>(map->BucketsEnd-map->Buckets):0;
    // Shared callers use the recovered aligned-vector storage convention.
    if(count>old_count){
        auto* fresh=static_cast<Bucket*>(game_stl::Allocate_Bytes(count*sizeof(Bucket)));
        for(std::uint64_t i=0;i<count;++i)fresh[i]={head,head};
        game_stl::Deallocate_Bytes(map->Buckets,old_count*sizeof(Bucket));map->Buckets=fresh;map->BucketsEnd=fresh+count;map->BucketsCapacity=map->BucketsEnd;
    }else for(auto* b=map->Buckets;b!=map->BucketsEnd;++b)*b={head,head};
    map->Mask=count-1;map->BucketCount=count;
    for(Node* node=head->Next;node!=head;){
        Node* next=node->Next;auto& bucket=map->Buckets[foundation::UInt32_Map_Hash(node->Key)&map->Mask];
        if(bucket.First==head){bucket.First=node;bucket.Last=node;}
        else{
            Node* pos=bucket.Last;
            if(!Less(node->Key,pos->Key,signed_keys)){pos=pos->Next;if(pos!=node)Splice_Before(node,next,pos);bucket.Last=node;}
            else{
                while(bucket.First!=pos){pos=pos->Prev;if(!Less(node->Key,pos->Key,signed_keys))break;}
                if(Less(node->Key,pos->Key,signed_keys)){Splice_Before(node,next,pos);bucket.First=node;}
                else Splice_Before(node,next,pos->Next);
            }
        }
        node=next;
    }
}
}
void leaf::Grow_Dword_Table_NB(void* self){Grow(static_cast<Map*>(self),false);}
REIMPL_REPLACE(0x1402d8c40,leaf::Grow_Dword_Table_NB);
void leaf::Rehash_Dword_Map_KY(void* self,std::uint64_t requested){Rehash(static_cast<Map*>(self),requested,false);}
REIMPL_REPLACE(0x1402d3220,leaf::Rehash_Dword_Map_KY);
namespace foundation {
UInt32PointerNode* Find_Int32_Pointer_Map(UInt32PointerMap* map,std::int32_t key) noexcept {
    if(!map->Count)return nullptr;
    Node* found;Position(map,static_cast<std::uint32_t>(key),UInt32_Map_Hash(static_cast<std::uint32_t>(key)),&found,true);return found;
}
void Insert_Int32_Pointer_Map(UInt32PointerMap* map,UInt32PointerResult* out,std::int32_t key){Insert(map,out,&key,false,true);}
}

