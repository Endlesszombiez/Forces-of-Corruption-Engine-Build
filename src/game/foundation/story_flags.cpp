#include "story_flags.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
#include <memory>
#include <stdexcept>
namespace story {
namespace {
enum class Phase:unsigned char {Cold,Constructing,Ready};
constinit Map owner{};
constinit Phase phase{};
thread_local Operation* active=nullptr;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
void Exit() {Shutdown();}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
bool fail_registration=false;
#endif
}
Operation::Operation(void* map):Map_(map),Previous_(active){
    for(auto* p=active;p;p=p->Previous_)if(p->Map_==map)throw std::logic_error("Recursive story-map operation");
    active=this;
}
Operation::~Operation(){active=Previous_;}
Map& Get(){
    if(phase==Phase::Constructing)throw std::logic_error("Recursive story-map initialization");
    if(phase==Phase::Ready)return owner;
    phase=Phase::Constructing;
    try {
        std::unique_ptr<Node,Free> head(static_cast<Node*>(foundation::Allocate(sizeof(Node))));
        std::unique_ptr<Bucket,Free> buckets(static_cast<Bucket*>(foundation::Allocate(8*sizeof(Bucket))));
        head->Next=head.get();head->Prev=head.get();
        for(unsigned i=0;i<8;++i)buckets.get()[i]={head.get(),head.get()};
        int registration=0;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
        if(fail_registration){fail_registration=false;registration=-1;}else
#endif
        registration=std::atexit(Exit);
        if(registration)throw std::runtime_error("Story-map exit registration failed");
        owner={0,1.0f,head.release(),0,buckets.get(),buckets.get()+8,buckets.get()+8,7,8};
        buckets.release();phase=Phase::Ready;
    }catch(...){phase=Phase::Cold;throw;}
    return owner;
}
void Initialize(){Get();}
void Shutdown(){
    if(phase==Phase::Constructing)throw std::logic_error("Story-map shutdown during initialization");
    if(phase!=Phase::Ready)return;
    Operation operation(&owner);
    // No callbacks or allocations occur while freeing trivial records.
    auto* node=owner.Head->Next;
    while(node!=owner.Head){auto* next=node->Next;foundation::Deallocate_Sized(node,sizeof(Node));node=next;}
    game_stl::Deallocate_Bytes(owner.Buckets,static_cast<std::uint64_t>(owner.BucketsEnd-owner.Buckets)*sizeof(Bucket));
    foundation::Deallocate_Sized(owner.Head,sizeof(Node));owner={};phase=Phase::Cold;
}
void Clear(){leaf::Clear_Story_Map_Node38(&Get());}
}

#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace story::testing {void Fail_Next_Exit_Registration() noexcept{fail_registration=true;}}
#endif
