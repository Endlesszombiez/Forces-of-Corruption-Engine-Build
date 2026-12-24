#include "signal_wrapper_cache.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::lua {
namespace {
Object_Wrapper_Cache* cache=nullptr;bool constructing=false,registered=false;
void Free(Object_Wrapper_Cache* p) noexcept {
 if(!p)return;
 if(p->Buckets)game_stl::Deallocate_Bytes(p->Buckets,static_cast<std::uint64_t>(p->Capacity-p->Buckets)*sizeof(Object_Wrapper_Bucket));
 if(p->Head){auto* n=p->Head->Next;while(n!=p->Head){auto* next=n->Next;game_stl::Game_Delete(n,0x28);n=next;}game_stl::Game_Delete(p->Head,0x28);}game_stl::Game_Delete(p,0x40);
}
std::uint64_t Hash(std::uint64_t a,std::uint64_t b){return (a^0xdeadbeefULL)+(b^0xdeadbeefULL);}
}
Object_Wrapper_Cache& Signal_Wrapper_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive signal wrapper cache initialization");constructing=true;Object_Wrapper_Cache* p=nullptr;
 try{
  p=static_cast<Object_Wrapper_Cache*>(game_stl::Game_New(0x40));*p={};p->MaximumLoad=1;p->Mask=7;p->BucketCount=8;
  p->Head=static_cast<Object_Wrapper_Node*>(game_stl::Game_New(0x28));p->Head->Next=p->Head->Prev=p->Head;
  p->Buckets=static_cast<Object_Wrapper_Bucket*>(game_stl::Allocate_Bytes(0x80));p->End=p->Capacity=p->Buckets+8;for(unsigned i=0;i<8;++i)p->Buckets[i]={p->Head,p->Head};
  if(!registered){if(std::atexit(Destroy_Signal_Wrapper_Cache))throw std::runtime_error("Signal wrapper exit registration failed");registered=true;}
  cache=p;constructing=false;return *cache;
 }catch(...){Free(p);constructing=false;throw;}
}
Object_Wrapper_Cache* Peek_Signal_Wrapper_Cache() noexcept{return cache;}
void Destroy_Signal_Wrapper_Cache() noexcept{auto* p=cache;cache=nullptr;Free(p);}
void Remove_Signal_Wrapper_Token(void* self) noexcept {
 auto* words=reinterpret_cast<std::uint64_t*>(static_cast<unsigned char*>(self)+0x40);auto& first=words[0];auto& second=words[1];if(!second || !cache)return;
 auto& b=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=b.Last;if(n==cache->Head)return;
 for(;;){if(n->Object_Key<=first){if(n->Object_Key!=first)return;if(n->Script_Key<=second){if(n->Script_Key!=second)return;break;}}if(n==b.First)return;n=n->Prev;}
 if(n->Value!=self)return;if(b.Last==n){if(b.First==n)b.First=b.Last=cache->Head;else b.Last=n->Prev;}else if(b.First==n)b.First=n->Next;
 --cache->Count;n->Prev->Next=n->Next;n->Next->Prev=n->Prev;game_stl::Game_Delete(n,0x28);second=0;
}
}
