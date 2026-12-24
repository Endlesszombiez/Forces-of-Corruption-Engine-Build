#include "broadcaster.hpp"
#include "internet_player.hpp"
#include "packet_sender.hpp"
#include "primary_network.hpp"
#include "game/net/packet_pool.hpp"
#include "game/config/multiplayer.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include <cstdlib>
#include <cstring>
namespace engine::net {
namespace {
template<class T>T& At(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(p)+offset);}
using Vector=DynamicVectorClass<void*>;
using Delete=void*(*)(void*,std::uint32_t);
void Destroy_Trivial(void* p);
void Destroy_Players(void* p);
void* Delete_Trivial(void* p,std::uint32_t flags){Destroy_Trivial(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* Delete_Players(void* p,std::uint32_t flags){Destroy_Players(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
const Delete trivial_table[]={Delete_Trivial},player_table[]={Delete_Players};
void Destroy_Trivial(void* p){auto* v=static_cast<Vector*>(p);v->VTable=const_cast<Delete*>(trivial_table);foundation::Free_Dynamic_Vector_Storage(v,nullptr);}
void Destroy_Players(void* p){auto* v=static_cast<Vector*>(p);v->VTable=const_cast<Delete*>(player_table);foundation::Free_Dynamic_Vector_Storage(v,[](void* first){Delete_Internet_Player(first,3);});}
void Empty_Vector(void* p,const Delete* table){std::memset(p,0,sizeof(Vector));static_cast<Vector*>(p)->VTable=const_cast<Delete*>(table);}
HANDLE Create_Mutex(){return CreateMutexW(nullptr,FALSE,nullptr);}
void Destroy_Resources(void* p){
    Destroy_Player_Value_Vector(&At<Vector>(p,0x230));Destroy_Trivial(&At<Vector>(p,0x200));Destroy_Trivial(&At<Vector>(p,0x158));
    leaf::Close_Handle_Pair(&At<::net::MutexPair>(p,0x140));leaf::Close_Handle_Pair(&At<::net::MutexPair>(p,0x130));
    for(auto offset:{0x110,0xf8,0xe0,0xc8})Destroy_Players(&At<Vector>(p,offset));
    for(auto offset:{0x98,0x78,0x58,0x38,0})game_stl::Tidy(&At<game_stl::WString>(p,offset));
}
struct Global {
    alignas(16) std::byte Bytes[kBroadcasterSize]{};
    bool Ready=false,Busy=false,Registered=false;
};
Global& Storage(){static Global storage;return storage;}
struct Mutation {
    Global& Owner;
    explicit Mutation(Global& owner):Owner(owner){if(Owner.Busy)throw std::logic_error("Broadcaster lifetime reentry");Owner.Busy=true;}
    ~Mutation(){Owner.Busy=false;}
};
}
void* Construct_Broadcaster(void* p,Broadcaster_Mutex_Factory create){
    if(!p)throw std::invalid_argument("Missing broadcaster storage");
    for(auto offset:{0,0x38,0x58,0x78,0x98}){auto& text=At<game_stl::WString>(p,offset);text.Pointer=nullptr;text.Size=0;text.Capacity=7;}
    for(auto offset:{0xc8,0xe0,0xf8,0x110})Empty_Vector(&At<Vector>(p,offset),player_table);
    Empty_Vector(&At<Vector>(p,0x158),trivial_table);Empty_Vector(&At<Vector>(p,0x200),trivial_table);
    At<Vector>(p,0x200).IsAllocated=-1;
    At<Vector>(p,0x230)={};Destroy_Player_Value_Vector(&At<Vector>(p,0x230));
    At<std::uint64_t>(p,0x20)=0;At<std::uint64_t>(p,0x28)=~std::uint64_t{0};
    At<std::uint32_t>(p,0x30)=0;At<std::uint8_t>(p,0xc4)=0;At<std::uint32_t>(p,0x128)=0;
    At<::net::MutexPair>(p,0x130)={};At<::net::MutexPair>(p,0x140)={};
    At<std::uint16_t>(p,0x150)=0;At<std::uint8_t>(p,0x170)=0;
    for(auto offset:{0x1a0,0x1a8,0x1b0,0x1b8,0x1c0,0x1c8,0x1d0,0x1d8})At<std::uint64_t>(p,offset)=0;
    At<std::uint32_t>(p,0x218)=0;At<std::uint32_t>(p,0x220)=0;At<std::uint32_t>(p,0x224)=15000;
    At<std::uint16_t>(p,0x228)=0;At<std::uint64_t>(p,0x248)=0;
    try{
        config::Snapshot_Multiplayer_Options(static_cast<std::byte*>(p)+0x174);
        if(!create)create=Create_Mutex;
        for(auto offset:{0x130,0x140}){
            auto& pair=At<::net::MutexPair>(p,offset);pair.Handle=create();
            if(!pair.Handle)throw std::runtime_error("Broadcaster mutex creation failed");
        }
    }catch(...){Destroy_Resources(p);throw;}
    return p;
}
void Destroy_Broadcaster(void* p){leaf::Shutdown_Broadcaster_SV(p);Destroy_Resources(p);}
void* Broadcaster(){
    auto& owner=Storage();if(owner.Busy)throw std::logic_error("Broadcaster lifetime reentry");
    if(!owner.Ready){
        Mutation guard(owner);
        // These services must register their teardown before our at-exit cleanup.
        // Warming the primary owner does not start its network worker.
        ::net::Primary_Packet_Pool();::net::Primary_Handler();
        std::memset(owner.Bytes,0,sizeof(owner.Bytes));Construct_Broadcaster(owner.Bytes);
        if(!owner.Registered){
            if(std::atexit(Release_Broadcaster)!=0){Destroy_Broadcaster(owner.Bytes);throw std::runtime_error("Cannot register broadcaster cleanup");}
            owner.Registered=true;
        }
        owner.Ready=true;
    }
    return owner.Bytes;
}
void Release_Broadcaster(){auto& owner=Storage();Mutation guard(owner);if(owner.Ready){Destroy_Broadcaster(owner.Bytes);owner.Ready=false;}}
}
