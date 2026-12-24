#include "named_state.hpp"
#include "identity_pair_loading.hpp"
#include "memory.hpp"
#include "string_hash_lookup.hpp"
#include "string_container_cleanup.hpp"
#include "uint32_pointer_map.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace foundation {
namespace {
struct Free {void operator()(void* p)const noexcept{Deallocate(p);}};
struct Free_String_Node {void operator()(Named_String_Node* p)const noexcept{game_stl::Tidy(&p->Key);Deallocate_Sized(p,56);}};
template<class N>void Initialize(Named_Map<N>& map){
    std::unique_ptr<N,Free> head(static_cast<N*>(Allocate(sizeof(N))));head->Next=head.get();head->Previous=head.get();
    auto* buckets=static_cast<Named_Bucket<N>*>(game_stl::Allocate_Bytes(8*16));
    for(unsigned i=0;i<8;++i)buckets[i]={head.get(),head.get()};
    *reinterpret_cast<std::uint8_t*>(&map.Policy)=0;map.MaximumLoad=1;map.Head=head.release();map.Count=0;map.Buckets={buckets,buckets+8,buckets+8};map.Mask=7;map.BucketCount=8;
}
void Destroy(Named_Byte_Map& map) noexcept{if(!map.Head)return;Clear_Named_Byte_Map(map);game_stl::Free_Storage(&map.Buckets);Deallocate_Sized(map.Head,24);map={};}
void Destroy(Named_String_Map& map) noexcept{if(!map.Head)return;Free_String_List38(nullptr,map.Head);game_stl::Free_Storage(&map.Buckets);Deallocate_Sized(map.Head,56);map={};}
template<class N>void Link(Named_Map<N>& map,N* node,N* before,std::uint64_t hash){
    auto* previous=before->Previous;++map.Count;node->Next=before;node->Previous=previous;previous->Next=node;before->Previous=node;
    auto& bucket=map.Buckets.First[hash&map.Mask];
    if(bucket.First==map.Head)bucket={node,node};else if(bucket.First==before)bucket.First=node;else if(bucket.Last==previous)bucket.Last=node;
}
Named_Byte_Node* Locate(Named_Byte_Map& map,std::uint32_t key,std::uint64_t hash,Named_Byte_Node*& found){
    auto& bucket=map.Buckets.First[hash&map.Mask];auto* node=bucket.Last;found=nullptr;
    if(node==map.Head)return map.Head;
    while(key<node->Key){if(node==bucket.First)return node;node=node->Previous;}
    if(key==node->Key)found=node;return node->Next;
}
float Unsigned_Float(std::uint64_t n){if(!(n>>63))return static_cast<float>(static_cast<std::int64_t>(n));const auto f=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1)));return f+f;}
std::uint64_t String_Hash(const game_stl::String& key){return static_cast<std::uint64_t>(Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&key)));}
int Compare(const game_stl::String& a,const game_stl::String& b){const auto n=(std::min)(a.Size,b.Size);const auto c=std::memcmp(a.c_str(),b.c_str(),n);return c?c:a.Size<b.Size?-1:a.Size>b.Size?1:0;}
void Splice(Named_String_Node* node,Named_String_Node* next,Named_String_Node* before){auto* previous=node->Previous;previous->Next=next;auto* last=next->Previous;last->Next=before;auto* tail=before->Previous;before->Previous=last;next->Previous=previous;node->Previous=tail;tail->Next=node;}
void Grow(Named_String_Map& map){
    float q=std::ceil(Unsigned_Float(map.Count+1)/map.MaximumLoad);std::uint64_t high=0;
    if(q>=0x1p+63f){q-=0x1p+63f;if(q<0x1p+63f)high=std::uint64_t{1}<<63;}
    auto target=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(q)))+high;if(target<8)target=8;
    auto count=map.BucketCount;if(count<target){if(count<512 && count*8>=target)count*=8;else count=target;}
    Rehash_Named_Strings(&map,count);
}
}
void Initialize_Named_State_Storage(Named_State& state){
    game_stl::Construct_Empty(&state.Name);state.FirstBytes={};state.SecondBytes={};state.Names={};state.Identities={};
    try{Initialize(state.FirstBytes);Initialize(state.SecondBytes);Initialize(state.Names);Initialize_Identity_Map(&state.Identities);}
    catch(...){Destroy_Named_State_Storage(state);throw;}
}
void Destroy_Named_State_Storage(Named_State& state) noexcept{
    cancel_identity_pairs_for_map(&state.Identities);
    if(state.Identities.sentinel){Destroy_Identity_Map(&state.Identities);state.Identities={};}
    Destroy(state.Names);Destroy(state.SecondBytes);Destroy(state.FirstBytes);game_stl::Tidy(&state.Name);
}
void Clear_Named_Byte_Map(Named_Byte_Map& map){leaf::Clear_Identity_Map_Node18(&map);}
void* Insert_Named_Byte(void* self,void* output,const void* input){
    auto& map=*static_cast<Named_Byte_Map*>(self);auto& out=*static_cast<Named_Insert_Result*>(output);const auto key=*static_cast<const std::uint32_t*>(input);const auto hash=UInt32_Map_Hash(key);
    Named_Byte_Node* found;auto* before=Locate(map,key,hash,found);if(found){out.Node=found;out.Inserted=0;return output;}
    if(map.Count==0xaaaaaaaaaaaaaaaULL)throw std::length_error("Byte map size exceeded");
    std::unique_ptr<Named_Byte_Node,Free> node(static_cast<Named_Byte_Node*>(Allocate(24)));node->Key=key;node->Value=0;
    if(Unsigned_Float(map.Count+1)/Unsigned_Float(map.BucketCount)>map.MaximumLoad){leaf::Grow_Dword_Table_NB(&map);before=Locate(map,key,hash,found);}
    Link(map,node.get(),before,hash);out.Node=node.release();out.Inserted=1;return output;
}
void* Insert_Named_String(void* self,void* output,void* source){
    auto& map=*static_cast<Named_String_Map*>(self);auto& out=*static_cast<Named_Insert_Result*>(output);auto& value=*static_cast<Named_String_Value*>(source);const auto hash=String_Hash(value.Key);
    String_Hash_Position position;leaf::Find_String_Hash_Position_KO(self,&position,&value.Key,hash);
    if(position.Found){out.Node=position.Found;out.Inserted=0;return output;}
    if(map.Count==0x492492492492492ULL)throw std::length_error("String map size exceeded");
    std::unique_ptr<Named_String_Node,Free_String_Node> node(static_cast<Named_String_Node*>(Allocate(56)));
    node->Key=value.Key;game_stl::Construct_Empty(&value.Key);node->Value=value.Value;
    if(Unsigned_Float(map.Count+1)/Unsigned_Float(map.BucketCount)>map.MaximumLoad){Grow(map);leaf::Find_String_Hash_Position_KO(self,&position,&node->Key,hash);}
    Link(map,node.get(),reinterpret_cast<Named_String_Node*>(position.Next),hash);out.Node=node.release();out.Inserted=1;return output;
}
void Rehash_Named_Strings(void* object,std::uint64_t requested){
    auto& map=*static_cast<Named_String_Map*>(object);if(requested>(std::uint64_t{1}<<59))throw std::length_error("String map bucket count exceeded");
    const auto count=std::uint64_t{1}<<(std::bit_width((requested-1)|1)&63);auto* head=map.Head;const auto old=map.Buckets.First?map.Buckets.size():0;
    if(count>old){auto* fresh=static_cast<Named_Bucket<Named_String_Node>*>(game_stl::Allocate_Bytes(count*16));for(std::uint64_t i=0;i<count;++i)fresh[i]={head,head};if(map.Buckets.First)game_stl::Free_Storage(&map.Buckets);map.Buckets={fresh,fresh+count,fresh+count};}
    else for(auto* b=map.Buckets.First;b!=map.Buckets.Last;++b)*b={head,head};
    map.Mask=count-1;map.BucketCount=count;
    for(auto* node=head->Next;node!=head;){auto* next=node->Next;auto& bucket=map.Buckets.First[String_Hash(node->Key)&map.Mask];
        if(bucket.First==head)bucket={node,node};else{auto* position=bucket.Last;
            if(Compare(node->Key,position->Key)>=0){auto* target=position->Next;if(target!=node)Splice(node,next,target);bucket.Last=node;}
            else{bool inserted=false;while(bucket.First!=position){position=position->Previous;if(Compare(node->Key,position->Key)>=0){Splice(node,next,position->Next);inserted=true;break;}}if(!inserted){Splice(node,next,position);bucket.First=node;}}
        }node=next;
    }
}
}
