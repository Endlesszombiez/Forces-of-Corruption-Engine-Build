#include "dispatcher_resources.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include <algorithm>
#include <bit>
#include <cstring>
#include <cmath>
#include <emmintrin.h>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::signals {
namespace {
using Node=Deferred_Node;using Map=Deferred_Map;using Bucket=Deferred_Bucket;
struct Free {void operator()(void* p) const noexcept{foundation::Deallocate(p);}};
template<class T> std::uint64_t Size(const game_stl::Vector<T>& v) noexcept{return v.First?static_cast<std::uint64_t>(v.Last-v.First):0;}
template<class T> std::uint64_t Capacity(const game_stl::Vector<T>& v) noexcept{return v.First?static_cast<std::uint64_t>(v.End-v.First):0;}
void Free_Pointers(Pointer_Vector& v) noexcept{if(v.First){foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(v.First),Capacity(v)*8);game_stl::Deallocate_Bytes(v.First,Capacity(v)*8);}v={};}
void Copy_Pointers(Pointer_Vector& out,const Pointer_Vector& source){
    const auto count=Size(source);if(count>0x1fffffffffffffffULL)throw std::length_error("Deferred listener vector exceeded");
    // Preserve inactive pending slots when a deferred vector is copied for growth.
    const auto capacity=foundation::reference_fixup_destinations_in_range(reinterpret_cast<std::uintptr_t>(source.First),Capacity(source)*8)?Capacity(source):count;
    auto* p=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));if(capacity)std::memcpy(p,source.First,capacity*8);
    out.First=p;out.Last=count?p+count:p;out.End=capacity?p+capacity:p;
}
std::uint64_t Hash(std::int32_t key) noexcept{return foundation::UInt32_Map_Hash(static_cast<std::uint32_t>(key));}
Node* Position(Map& map,std::int32_t key,Node*& found) noexcept{
    auto& b=map.Buckets[Hash(key)&map.Mask];auto* n=b.Last;found=nullptr;if(n==map.Head)return map.Head;
    while(key<n->Signal){if(n==b.First)return n;n=n->Previous;}
    if(n->Signal==key)found=n;return n->Next;
}
void Link(Map& map,Node* n,Node* before) noexcept{
    auto* previous=before->Previous;n->Next=before;n->Previous=previous;previous->Next=n;before->Previous=n;++map.Count;
    auto& b=map.Buckets[Hash(n->Signal)&map.Mask];if(b.First==map.Head)b={n,n};else if(b.First==before)b.First=n;else if(b.Last==previous)b.Last=n;
}
void Splice(Node* node,Node* next,Node* position) noexcept{
    auto* previous=node->Previous;previous->Next=next;auto* tail=next->Previous;tail->Next=position;
    auto* before=position->Previous;before->Next=node;position->Previous=tail;next->Previous=previous;node->Previous=before;
}
void Rehash(Map& map,std::uint64_t requested){
    if(requested>(std::uint64_t{1}<<59))throw std::length_error("Deferred map bucket count exceeded");
    const auto count=std::uint64_t{1}<<std::bit_width((requested-1)|1);auto* head=map.Head;
    const auto capacity=map.Buckets?static_cast<std::uint64_t>(map.BucketsCapacity-map.Buckets):0;
    auto* buckets=map.Buckets;
    if(count>capacity)buckets=static_cast<Bucket*>(game_stl::Allocate_Bytes(count*sizeof(Bucket)));
    for(std::uint64_t i=0;i<count;++i)buckets[i]={head,head};
    if(buckets!=map.Buckets){if(map.Buckets)game_stl::Deallocate_Bytes(map.Buckets,capacity*sizeof(Bucket));map.Buckets=buckets;map.BucketsCapacity=buckets+count;}
    map.BucketsEnd=buckets+count;map.BucketCount=count;map.Mask=count-1;
    // Same original ring splice/order as Rehash_Integer_Table_KU;payloads never move.
    for(auto* n=head->Next;n!=head;){auto* next=n->Next;auto& b=buckets[Hash(n->Signal)&map.Mask];
        if(b.First==head)b={n,n};else {auto* pos=b.Last;
            if(n->Signal>=pos->Signal){pos=pos->Next;if(pos!=n)Splice(n,next,pos);b.Last=n;}
            else {while(b.First!=pos){pos=pos->Previous;if(n->Signal>=pos->Signal)break;}
                if(n->Signal<pos->Signal){Splice(n,next,pos);b.First=n;}else Splice(n,next,pos->Next);}}
        n=next;
    }
}
float Unsigned_Float(std::uint64_t n) noexcept{if(!(n>>63))return static_cast<float>(static_cast<std::int64_t>(n));auto half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1)));return half+half;}
void Ensure_Growth(Map& map){
    if(!(Unsigned_Float(map.Count+1)/Unsigned_Float(map.BucketCount)>map.MaximumLoad))return;
    // Valid maps have a finite positive load policy,as established by construction.
    if(!(map.MaximumLoad>0))throw std::length_error("Invalid deferred map load policy");
    float needed=std::ceil(Unsigned_Float(map.Count+1)/map.MaximumLoad);
    std::uint64_t high=0;if(needed>=0x1p+63f){needed-=0x1p+63f;if(needed<0x1p+63f)high=0x8000000000000000ULL;}
    const auto minimum=(std::max)(std::uint64_t{8},static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(needed)))+high);
    auto count=map.BucketCount;if(count<minimum){count=count<512?count*8:minimum;if(count<minimum)count=minimum;}Rehash(map,count);
}
struct Node_Owner {Node* Value;~Node_Owner(){if(Value){Free_Pointers(Value->Listeners);foundation::Deallocate(Value);}}};
void* Insert(void* self,void* output,const void* value,bool move){
    auto& map=*static_cast<Map*>(self);std::int32_t key;std::memcpy(&key,value,4);Node* found;auto* position=Position(map,key,found);
    struct Result {Node* Value;std::uint8_t Inserted;};auto* result=static_cast<Result*>(output);
    if(found){result->Value=found;result->Inserted=0;return output;}
    if(map.Count==0x555555555555555ULL)throw std::length_error("Deferred map size exceeded");
    Node_Owner owner{static_cast<Node*>(foundation::Allocate(sizeof(Node)))};auto* node=owner.Value;node->Signal=key;node->Listeners={};
    auto* source=reinterpret_cast<Pointer_Vector*>(const_cast<unsigned char*>(static_cast<const unsigned char*>(value))+8);
    if(!move)Copy_Pointers(node->Listeners,*source);
    // A move source remains untouched until all fallible node/growth allocations finish.
    Ensure_Growth(map);position=Position(map,key,found);
    if(move){node->Listeners=*source;*source={};}
    Link(map,node,position);owner.Value=nullptr;result->Value=node;result->Inserted=1;return output;
}
void Copy_Map(Map& dest,const Map& source){
    Map staged;Initialize_Deferred_Map(&staged);
    try{
        std::memcpy(&staged.Policy,&source.Policy,8);Rehash(staged,source.BucketCount);
        for(auto* n=source.Head->Next;n!=source.Head;n=n->Next){alignas(8) unsigned char result[16];Insert_Deferred_Copy(&staged,result,&n->Signal);}
    }catch(...){Destroy_Deferred_Map(&staged);throw;}
    std::memcpy(&dest,&staged,sizeof(Map));
}
const struct {void*(*Delete)(void*,std::uint32_t) noexcept;} dispatcher_table{Delete_Dispatcher};
}
void Initialize_Deferred_Map(void* self){
    auto& map=*static_cast<Map*>(self);std::unique_ptr<Node,Free> head(static_cast<Node*>(foundation::Allocate(sizeof(Node))));
    auto* buckets=static_cast<Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Bucket)));head->Next=head.get();head->Previous=head.get();
    for(unsigned i=0;i<8;++i)buckets[i]={head.get(),head.get()};
    *reinterpret_cast<std::uint8_t*>(&map.Policy)=0;map.MaximumLoad=1;map.Head=head.release();map.Count=0;
    map.Buckets=buckets;map.BucketsEnd=map.BucketsCapacity=buckets+8;map.Mask=7;map.BucketCount=8;
}
void Free_Deferred_Chain(void*,void* self) noexcept{
    struct Chain {Node* First;std::uint64_t* Count;};auto& chain=*static_cast<Chain*>(self);*chain.Count=0;
    for(auto* n=chain.First;n;){auto* next=n->Next;Free_Pointers(n->Listeners);foundation::Deallocate_Sized(n,sizeof(Node));n=next;}
}
void Destroy_Deferred_Map(void* self) noexcept{
    auto& map=*static_cast<Map*>(self);if(!map.Head)return;
    for(auto* n=map.Head->Next;n!=map.Head;){auto* next=n->Next;Free_Pointers(n->Listeners);foundation::Deallocate_Sized(n,sizeof(Node));n=next;}
    if(map.Buckets)game_stl::Deallocate_Bytes(map.Buckets,static_cast<std::uint64_t>(map.BucketsCapacity-map.Buckets)*sizeof(Bucket));
    foundation::Deallocate_Sized(map.Head,sizeof(Node));map.Head=nullptr;map.Count=0;map.Buckets=map.BucketsEnd=map.BucketsCapacity=nullptr;
}
void Destroy_Deferred_Range(void* first,void* last) noexcept{for(auto* p=static_cast<Map*>(first);p!=last;++p)Destroy_Deferred_Map(p);}
void Destroy_Deferred_Range_Entry(void*,void* first,void* last) noexcept{Destroy_Deferred_Range(first,last);}
void Destroy_Deferred_Vector(void* self) noexcept{auto& v=*static_cast<Deferred_Vector*>(self);Destroy_Deferred_Range(v.First,v.Last);if(v.First)game_stl::Deallocate_Bytes(v.First,Capacity(v)*sizeof(Map));v={};}
void* Construct_Deferred_Range(void*,void* first,std::uint64_t count){
    auto* start=static_cast<Map*>(first);auto* p=start;
    try{for(std::uint64_t i=0;i<count;++i,++p)Initialize_Deferred_Map(p);}catch(...){Destroy_Deferred_Range(start,p);throw;}
    return p;
}
void Copy_Deferred_Range(void*,const void* first,const void* last,void* output){
    const auto* src=static_cast<const Map*>(first);auto* start=static_cast<Map*>(output);auto* dest=start;
    try{for(;src!=last;++src,++dest)Copy_Map(*dest,*src);}catch(...){Destroy_Deferred_Range(start,dest);throw;}
}
void Resize_Deferred_Vector(void* self,std::uint64_t count){
    auto& v=*static_cast<Deferred_Vector*>(self);const auto size=Size(v),capacity=Capacity(v);constexpr auto max=0x3ffffffffffffffULL;
    if(count>max)throw std::length_error("Deferred map vector exceeded");
    if(count<=size){auto* last=count?v.First+count:v.First;Destroy_Deferred_Range(last,v.Last);v.Last=last;return;}
    if(count<=capacity){v.Last=static_cast<Map*>(Construct_Deferred_Range(nullptr,v.Last,count-size));return;}
    const auto next=(std::max)(count,capacity>max-capacity/2?max:capacity+capacity/2);
    auto* fresh=static_cast<Map*>(game_stl::Allocate_Bytes(next*sizeof(Map)));
    try{Construct_Deferred_Range(nullptr,fresh+size,count-size);try{Copy_Deferred_Range(nullptr,v.First,v.Last,fresh);}catch(...){Destroy_Deferred_Range(fresh+size,fresh+count);throw;}}
    catch(...){game_stl::Deallocate_Bytes(fresh,next*sizeof(Map));throw;}
    // All copying has succeeded. Move destinations atomically with publication;
    // a failed copy must leave the original pending destinations untouched.
    for(std::uint64_t i=0;i<size;++i)for(auto* node=v.First[i].Head->Next;node!=v.First[i].Head;node=node->Next){
        Node* found;Position(fresh[i],node->Signal,found);
        foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(node->Listeners.First),Capacity(node->Listeners)*8,reinterpret_cast<std::uintptr_t>(found->Listeners.First));
    }
    Destroy_Deferred_Vector(&v);v.First=fresh;v.Last=fresh+count;v.End=fresh+next;
}
void* Insert_Deferred_Copy(void* map,void* out,const void* value){return Insert(map,out,value,false);}
void* Insert_Deferred_Move(void* map,void* out,void* value){return Insert(map,out,value,true);}
void Restore_Deferred_Listeners(void* self,Restore_Listener restore){
    auto& object=*static_cast<Dispatcher_Layout*>(self);
    const auto count=Size(object.Sources);
    if(count>Size(object.Deferred))throw std::length_error("Missing deferred generator maps");
    for(std::uint64_t i=0;i<count;++i){
        if(!object.Sources.First[i])continue;
        auto& map=object.Deferred.First[i];
        for(auto* node=map.Head->Next;node!=map.Head;node=node->Next){
            for(std::uint64_t j=0;j<Size(node->Listeners);++j)
                restore(object.Sources.First[i],node->Signal,node->Listeners.First[j]);
        }
    }
    Destroy_Deferred_Range(object.Deferred.First,object.Deferred.Last);
    object.Deferred.Last=object.Deferred.First;object.Sources.Last=object.Sources.First;
}
void* Construct_Dispatcher(void* self){
    auto& object=*static_cast<Dispatcher_Layout*>(self);foundation::Initialize_Identity_Map(&object.Generators);
    object.VTable=const_cast<void*>(static_cast<const void*>(&dispatcher_table));object.Sources={};object.Deferred={};return self;
}
void Destroy_Dispatcher(void* self) noexcept{
    auto& object=*static_cast<Dispatcher_Layout*>(self);object.VTable=const_cast<void*>(static_cast<const void*>(&dispatcher_table));
    Destroy_Deferred_Vector(&object.Deferred);Free_Pointers(object.Sources);foundation::Destroy_Identity_Map(&object.Generators);
}
void* Delete_Dispatcher(void* self,std::uint32_t flags) noexcept{Destroy_Dispatcher(self);if(flags&1)foundation::Deallocate_Sized(self,0x78);return self;}
}
