#include "game/lua/script/instance_registry.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
#include <stdexcept>
namespace {
enum class Phase:unsigned char {Cold,Constructing,Ready};
constinit foundation::IdentityMap registry{};
constinit Phase phase{};
void Free_Map(foundation::IdentityMap& map) noexcept{
    // Recovered 14007b260 releases bucket storage before the nonowning nodes.
    game_stl::Deallocate_Bytes(map.buckets,static_cast<std::uint64_t>(map.buckets_end-map.buckets)*sizeof(foundation::IdentityBucket));
    map.buckets=map.buckets_end=map.buckets_capacity=nullptr;
    auto* head=map.sentinel;head->previous->next=nullptr;
    auto* node=head->next;
    while(node){auto* next=node->next;game_stl::Game_Delete(node,sizeof(foundation::IdentityNode));node=next;}
    game_stl::Game_Delete(head,sizeof(foundation::IdentityNode));map={};
}
foundation::IdentityMap& Acquire(bool explicit_initializer){
    if(phase==Phase::Constructing)throw std::logic_error("Recursive script instance registry initialization");
    if(phase==Phase::Ready){
        if(explicit_initializer && std::atexit(engine::lua::Destroy_Instance_Registry))throw std::runtime_error("Script registry exit registration failed");
        return registry;
    }
    phase=Phase::Constructing;foundation::IdentityMap pending{};
    try{
        foundation::Initialize_Identity_Map(&pending);
        if(std::atexit(engine::lua::Destroy_Instance_Registry))throw std::runtime_error("Script registry exit registration failed");
        registry=pending;phase=Phase::Ready;
    }catch(...){
        if(pending.sentinel)Free_Map(pending);
        phase=Phase::Cold;throw;
    }
    return registry;
}
}
foundation::IdentityMap& engine::lua::Instance_Registry(){return Acquire(false);}
const foundation::IdentityMap* engine::lua::Peek_Instance_Registry() noexcept{return phase==Phase::Ready?&registry:nullptr;}
int engine::lua::Initialize_Instance_Registry(){Acquire(true);return 0;}
void engine::lua::Destroy_Instance_Registry() noexcept{
    if(phase!=Phase::Ready)return;
    Free_Map(registry);phase=Phase::Cold;
}
