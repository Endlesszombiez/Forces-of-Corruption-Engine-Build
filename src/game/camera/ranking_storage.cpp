#include "ranking_storage.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::camera {
namespace {
enum class Phase:unsigned char {Cold,Constructing,Ready};
constinit Ranking_State state{};
constinit Phase phase{};
void Free_Map(foundation::IdentityMap& map) noexcept {
 // Recovered 07b260: bucket storage precedes nonowning nodes and sentinel.
 game_stl::Deallocate_Bytes(map.buckets,static_cast<std::uint64_t>(map.buckets_end-map.buckets)*sizeof(foundation::IdentityBucket));
 map.buckets=map.buckets_end=map.buckets_capacity=nullptr;
 auto* head=map.sentinel;head->previous->next=nullptr;
 auto* node=head->next;
 while(node){auto* next=node->next;game_stl::Game_Delete(node,sizeof(foundation::IdentityNode));node=next;}
 game_stl::Game_Delete(head,sizeof(foundation::IdentityNode));map={};
}
Ranking_State& Acquire(bool explicit_initializer){
 if(phase==Phase::Constructing)throw std::logic_error("Recursive camera ranking initialization");
 if(phase==Phase::Ready){
  if(explicit_initializer&&std::atexit(Shutdown_Camera_Ranking))throw std::runtime_error("Camera ranking exit registration failed");
  return state;
 }
 phase=Phase::Constructing;foundation::IdentityMap pending{};
 try{
  foundation::Initialize_Identity_Map(&pending);
  if(std::atexit(Shutdown_Camera_Ranking))throw std::runtime_error("Camera ranking exit registration failed");
  state.References=pending;phase=Phase::Ready;
 }catch(...){if(pending.sentinel)Free_Map(pending);phase=Phase::Cold;throw;}
 return state;
}
}
Ranking_State& Camera_Ranking(){return Acquire(false);}
const Ranking_State* Peek_Camera_Ranking() noexcept{return phase==Phase::Ready?&state:nullptr;}
int Initialize_Camera_Ranking(){Acquire(true);return 0;}
void Shutdown_Camera_Ranking() noexcept {
 if(phase!=Phase::Ready)return;
 phase=Phase::Constructing;
 state.Output.Last=state.Output.First;
 Free_Map(state.References);
 if(state.Output.First)game_stl::Free_Storage(&state.Output);
 state={};phase=Phase::Cold;
}
}
