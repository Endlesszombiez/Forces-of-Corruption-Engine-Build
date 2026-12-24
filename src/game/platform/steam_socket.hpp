#pragma once
#include "game/foundation/allocator.hpp"
#include "game/render/ref_count.hpp"
#include "game/platform/steam_context.hpp"
#include <map>
namespace engine::steam {
struct Socket_Runtime {
    Interfaces*(*Context)();
    void(*Acquire)();
    std::uintptr_t(*Release)();
    Callback_Service&(*Registration)();
    std::uint8_t&(*Logged_On)();
    void(*Notify_Peer_Failure)(std::uint64_t);
};
// Application services are supplied by steam_socket_runtime.cpp. Native tests
// link an interface fixture here and execute the same socket/table implementation.
const Socket_Runtime& Socket_Services();
bool Valid_Steam_Id(std::uint64_t) noexcept;
std::uintptr_t Accept_Steam_Peer(std::uint64_t);
class Socket_Callback_Owner;
using Peer_Map=std::map<std::uint64_t,std::uint32_t,std::less<std::uint64_t>,foundation::Allocator<std::pair<const std::uint64_t,std::uint32_t>>>;
static_assert(sizeof(Peer_Map)==0x10);
class Steam_Socket final : public RefCountClass {
public:
    Steam_Socket();
    ~Steam_Socket() override;
    virtual std::uint32_t Maximum_Datagram_Size();
    virtual std::int32_t Clear_Error();
    virtual bool Bytes_Available(std::uint64_t*);
    virtual bool Receive(const void*,std::uint32_t,std::uint64_t*,void*);
    virtual bool Send(void*,std::uint64_t,std::uint64_t*,const std::uint64_t*);
    virtual std::int32_t Last_Error();
    bool Initialize();
    void Ensure_Peer(std::uint64_t);
    void Close_Peer(std::uint64_t);
    void Prune_Peers();
    void Poll_Peers();
    std::uintptr_t Release_State();
    static void* operator new(std::size_t bytes){return foundation::Allocate(bytes);}
    static void operator delete(void* memory) noexcept{foundation::Deallocate(memory);}
    Peer_Map Peers;
    std::uint64_t Local_Id=0;
    std::int32_t Send_Channel=-1,Receive_Channel=-1;
    std::int32_t Error=0;
    Socket_Callback_Owner* Callbacks=nullptr;
    std::uint8_t Flag=0;
private:
    void Close_Sessions_And_Callbacks();
};
static_assert(sizeof(Steam_Socket)==0x48);
static_assert(offsetof(Steam_Socket,Peers)==0x10 && offsetof(Steam_Socket,Local_Id)==0x20);
static_assert(offsetof(Steam_Socket,Send_Channel)==0x28 && offsetof(Steam_Socket,Receive_Channel)==0x2c);
static_assert(offsetof(Steam_Socket,Error)==0x30 && offsetof(Steam_Socket,Callbacks)==0x38 && offsetof(Steam_Socket,Flag)==0x40);
void* Construct_Steam_Socket(void*);
void* Destroy_Steam_Socket(void*);
void* Delete_Steam_Socket(void*,std::uint32_t);
void* Delete_Socket_Callback_Owner(void*,std::uint32_t);
}
