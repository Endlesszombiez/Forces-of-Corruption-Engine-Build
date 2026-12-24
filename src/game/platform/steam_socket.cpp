#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <cstring>
#include <memory>
#include <mutex>
namespace engine::steam {
namespace {
template<class T>T Method(void* self,unsigned slot){return reinterpret_cast<T>((*static_cast<void***>(self))[slot]);}
void* Network(){return Socket_Services().Context()->Fields[8];}
using Callback_Function=void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
template<unsigned Bytes> class Callback_Base {
public:
    virtual std::uintptr_t Run(std::uintptr_t payload,std::uintptr_t r8,std::uintptr_t r9){return Run_Result(payload,r8,r9);}
    virtual std::uintptr_t Run_Result(std::uintptr_t,std::uintptr_t,std::uintptr_t)=0;
    virtual int Size(){return Bytes;}
    Callback_Base(void* owner,Callback_Function function):Owner(owner),Function(function){}
    ~Callback_Base(){if(Flags&1)Socket_Services().Registration().Unregister(this);}
    std::uint8_t Flags=0,Pad[3]{};
    std::int32_t Id=0;
    void* Owner;
    Callback_Function Function;
};
template<unsigned Bytes> class Socket_Callback final : public Callback_Base<Bytes> {
public:
    using Callback_Base<Bytes>::Callback_Base;
    std::uintptr_t Run_Result(std::uintptr_t payload,std::uintptr_t r8,std::uintptr_t r9) override{
        return reinterpret_cast<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(this->Function)(this->Owner,payload,r8,r9);
    }
};
static_assert(sizeof(Socket_Callback<8>)==0x20 && sizeof(Socket_Callback<9>)==0x20);
std::uintptr_t Request(void*,std::uintptr_t payload,std::uintptr_t,std::uintptr_t){return Accept_Steam_Peer(*reinterpret_cast<const std::uint64_t*>(payload));}
// The original failure callback is the empty _guard_check_icall target. It
// intentionally ignores the payload; preserving it is not a missing handler.
void Failure_Guard(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){}
}
class Socket_Callback_Owner final : public RefCountClass {
public:
    explicit Socket_Callback_Owner(Steam_Socket* socket):Request_Callback(this,reinterpret_cast<Callback_Function>(&Request)),Failure_Callback(this,Failure_Guard){
        auto& registration=Socket_Services().Registration();
        registration.Register(&Request_Callback,1202);registration.Register(&Failure_Callback,1203);Socket=socket;
    }
    ~Socket_Callback_Owner() override=default;
    static void* operator new(std::size_t bytes){return foundation::Allocate(bytes);}
    static void operator delete(void* memory) noexcept{foundation::Deallocate(memory);}
    Socket_Callback<8> Request_Callback;
    Socket_Callback<9> Failure_Callback;
    Steam_Socket* Socket;
};
static_assert(sizeof(Socket_Callback_Owner)==0x58);
static_assert(offsetof(Socket_Callback_Owner,Request_Callback)==0x10 && offsetof(Socket_Callback_Owner,Failure_Callback)==0x30 && offsetof(Socket_Callback_Owner,Socket)==0x50);
bool Valid_Steam_Id(std::uint64_t id) noexcept{
    const auto account=static_cast<std::uint32_t>(id),attributes=static_cast<std::uint32_t>(id>>32);
    const auto kind=attributes&0xf00000u,instance=attributes&0xfffffu;
    if(!kind || kind>=0xb00000u || (attributes>>24)-1u>3u)return false;
    if(kind==0x100000u && (!account || instance>4))return false;
    if(kind==0x700000u && (!account || instance))return false;
    if(kind==0x300000u && !account)return false;
    return true;
}
std::uintptr_t Accept_Steam_Peer(std::uint64_t peer){
    if(!static_cast<std::uint32_t>(peer) && !static_cast<std::uint16_t>(peer>>32))return 0;
    auto* network=Network();return Method<std::uintptr_t(*)(void*,std::uint64_t)>(network,3)(network,peer);
}
Steam_Socket::Steam_Socket()=default;
void Steam_Socket::Close_Sessions_And_Callbacks(){
    for(const auto& entry:Peers){auto* network=Network();Method<void(*)(void*,std::uint64_t)>(network,4)(network,entry.first);}
    if(Callbacks){Callbacks->Release();Callbacks=nullptr;}
}
Steam_Socket::~Steam_Socket(){
    {const std::lock_guard guard(Peer_Synchronization());Close_Sessions_And_Callbacks();}
    Socket_Services().Release();
    if(Callbacks)Callbacks->Release();
    // Peers owns every node and sentinel and is destroyed before the native base.
}
bool Steam_Socket::Initialize(){
    const auto& services=Socket_Services();services.Acquire();
    if(!services.Context()->Fields[6] || !services.Context()->Fields[1])return false;
    std::uint64_t id;auto* user=services.Context()->Fields[1];
    const auto* first=Method<const std::uint64_t*(*)(void*,std::uint64_t*)>(user,2)(user,&id);
    if(!Valid_Steam_Id(*first))return false;
    auto* apps=services.Context()->Fields[6];
    if(!Method<bool(*)(void*)>(apps,0)(apps))return false;
    user=services.Context()->Fields[1];Method<void(*)(void*,std::uint64_t*)>(user,2)(user,&id);
    Local_Id=id;Peers.try_emplace(id,0);
    std::unique_ptr<Socket_Callback_Owner> pending(new Socket_Callback_Owner(this));
    if(Callbacks)Callbacks->Release();Callbacks=pending.release();Callbacks->AddRef();
    Send_Channel=Receive_Channel=0;Error=0;return true;
}
std::uint32_t Steam_Socket::Maximum_Datagram_Size(){return 1200;}
std::int32_t Steam_Socket::Clear_Error(){Error=0;return 0;}
std::int32_t Steam_Socket::Last_Error(){return Error;}
bool Steam_Socket::Bytes_Available(std::uint64_t* output){
    std::uint32_t bytes=0;auto* network=Network();
    const auto available=Method<bool(*)(void*,std::uint32_t*,std::int32_t)>(network,1)(network,&bytes,Receive_Channel);
    if(available)*output=bytes;return available;
}
bool Steam_Socket::Receive(const void* data,std::uint32_t capacity,std::uint64_t* output,void* sender){
    Error=0x271e;if(!data)return false;std::uint32_t bytes=0;std::uint64_t peer=0;auto* network=Network();
    if(!Method<bool(*)(void*,const void*,std::uint32_t,std::uint32_t*,std::uint64_t*,std::int32_t)>(network,2)(network,data,capacity,&bytes,&peer,Receive_Channel)){Error=0x2733;return false;}
    std::memcpy(sender,&peer,8);*output=bytes;Error=0;return true;
}
bool Steam_Socket::Send(void* data,std::uint64_t length,std::uint64_t* sent,const std::uint64_t* address){
    const auto peer=Valid_Steam_Id(*address)?*address:0;auto* network=Network();
    if(!Method<bool(*)(void*,std::uint64_t,void*,std::uint32_t,std::uint32_t,std::int32_t)>(network,0)(network,peer,data,static_cast<std::uint32_t>(length),0,Send_Channel)){Error=0x2733;return false;}
    *sent=length;Error=0;return true;
}
void Steam_Socket::Ensure_Peer(std::uint64_t peer){
    Peers.try_emplace(peer,0);
    if(peer!=Local_Id){std::uint32_t payload=0;std::uint64_t sent;Send(&payload,4,&sent,&peer);}
}
void Steam_Socket::Close_Peer(std::uint64_t peer){
    const std::lock_guard guard(Peer_Synchronization());if(peer==Local_Id)return;
    const auto found=Peers.find(peer);if(found==Peers.end())return;Peers.erase(found);
    auto* network=Network();Method<bool(*)(void*,std::uint64_t)>(network,4)(network,peer);
}
void Steam_Socket::Prune_Peers(){
    const std::lock_guard guard(Peer_Synchronization());
    for(const auto& entry:Peers)if(entry.first!=Local_Id){
        std::uint8_t state[0x30];auto* network=Network();
        if(!Method<bool(*)(void*,std::uint64_t,void*)>(network,6)(network,entry.first,state)){
            const auto peer=entry.first;Socket_Services().Notify_Peer_Failure(peer);Close_Peer(peer);break;
        }
    }
}
void Steam_Socket::Poll_Peers(){
    const auto& services=Socket_Services();const std::lock_guard outer(Peer_Synchronization());bool logged=false;
    if(services.Context()->Fields[1]){auto* user=services.Context()->Fields[1];logged=Method<std::uint8_t(*)(void*)>(user,1)(user)!=0;}
    services.Logged_On()=logged;services.Registration().Run();
    const std::lock_guard inner(Peer_Synchronization());
    for(const auto& entry:Peers)if(entry.first!=Local_Id){
        const auto peer=entry.first;std::uint8_t state[0x20];auto* network=Network();
        if(!Method<bool(*)(void*,std::uint64_t,void*)>(network,6)(network,peer,state)){services.Notify_Peer_Failure(peer);Close_Peer(peer);break;}
    }
}
std::uintptr_t Steam_Socket::Release_State(){
    {const std::lock_guard guard(Peer_Synchronization());Close_Sessions_And_Callbacks();}
    return Socket_Services().Release();
}
void* Construct_Steam_Socket(void* memory){return ::new(memory) Steam_Socket;}
void* Destroy_Steam_Socket(void* self){static_cast<Steam_Socket*>(self)->~Steam_Socket();RefCountClass native_base;return *reinterpret_cast<void**>(&native_base);}
void* Delete_Steam_Socket(void* self,std::uint32_t flags){if(flags&1)delete static_cast<Steam_Socket*>(self);else static_cast<Steam_Socket*>(self)->~Steam_Socket();return self;}
void* Delete_Socket_Callback_Owner(void* self,std::uint32_t flags){if(flags&1)delete static_cast<Socket_Callback_Owner*>(self);else static_cast<Socket_Callback_Owner*>(self)->~Socket_Callback_Owner();return self;}
namespace {
void Clear_Error(void* self){static_cast<Steam_Socket*>(self)->Clear_Error();}
std::int32_t Get_Error(void* self){return static_cast<Steam_Socket*>(self)->Last_Error();}
std::uint32_t Capacity(){return 1200;}
std::uint32_t Request_Size(){return 8;}
std::uint32_t Failure_Size(){return 9;}
bool Validate_Id(const std::uint64_t* id){return Valid_Steam_Id(*id);}
}
REIMPL_REPLACE(0x14006beb0,Clear_Error);
REIMPL_REPLACE(0x14006c0b0,Get_Error);
REIMPL_REPLACE(0x14006c550,Capacity);
REIMPL_REPLACE(0x14006c530,Request_Size);
extern "C" void* Owned_Component_Method_14006c530() noexcept { return reinterpret_cast<void*>(&Request_Size); }
REIMPL_REPLACE(0x14006c540,Failure_Size);
REIMPL_REPLACE(0x14006c560,Validate_Id);
}
